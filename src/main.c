#include <stdio.h>
#include <string.h>
#include <stdatomic.h>

#include "hardware/i2c.h"
#include "hardware/gpio.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"

#include "include/lsm6dsox.h"
#include "include/ping_pong.h"

#define FIFO_INT2_GPIO 3
#define TRIGGER_OUT_GPIO 18

#define FIFO_INT2_THRESH 16

#define FIFO_BYTES_PER_WORD 7

// Controls the size of the ping-pong buffers, in FIFO words
#define FIFO_BUFFER_LENGTH (FIFO_BYTES_PER_WORD * 2048)

// The FSM will swap the buffers for streaming over serial when the write buffer has no more
// than this capacity left.
#define BUFFER_TRANSFER_THRESHOLD (FIFO_BUFFER_LENGTH * 0.2)

#define GYRO_RATE LSM6DSOX_GYRO_1_66_KHZ
#define GYRO_RANGE LSM6DSOX_GYRO_125_DPS

typedef enum {
    STATE_IDLE, STATE_MEASURE
} state_t;
volatile state_t state = STATE_IDLE;

uint8_t _0[FIFO_BUFFER_LENGTH];
uint8_t _1[FIFO_BUFFER_LENGTH];
ping_pong_buffer_t buffer;

bool init_fifo(bool enable) {
    return lsm6dsox_configure_fifo(
        FIFO_INT2_THRESH, false, false, false,
        LSM6DSOX_UNCOPTR_RATE_NONE, LSM6DSOX_TS_NOT_BATCHED, LSM6DSOX_TEMP_OFF,
        enable ? LSM6DSOX_CONTINUOUS : LSM6DSOX_FIFO_OFF
    );
}

bool init_imu() {
    if (!lsm6dsox_init()) return false;
    if (!lsm6dsox_configure_int2(LSM6DSOX_INT_FIFO_TH)) return false;
    if (!init_fifo(false)) return false;
    if (!lsm6dsox_set_fifo_bdr(LSM6DSOX_ACCEL_OFF, GYRO_RATE)) return false;

    return lsm6dsox_configure_gyro(GYRO_RATE, GYRO_RANGE);
}

_Atomic(bool) bytes_to_transfer = false;
void core1_sio_irq() {
    bytes_to_transfer = multicore_fifo_pop_blocking() != 0;
    multicore_fifo_clear_irq();
}

void fifo_read_watchdog() {
    multicore_fifo_clear_irq();
    irq_set_exclusive_handler(SIO_FIFO_IRQ_NUM(1), core1_sio_irq);
    irq_set_enabled(SIO_FIFO_IRQ_NUM(1), true);

    buffer_t *read_buffer;
    while (true) {
        if (bytes_to_transfer) {
            read_buffer = ping_pong_read_buffer(&buffer);

            // No need to do anything if we have an empty buffer.
            if (read_buffer->offset == 0) {
                bytes_to_transfer = false;
                continue;
            }

            // Prefix data with IMU config
            uint32_t value = (GYRO_RATE << 4) | (GYRO_RANGE & 0xf);
            stdio_put_string((const char *) &value, 4, false, false);

            value = read_buffer->offset;
            // Data is stream as length-prefixed
            stdio_put_string((const char *) &value, 4, false, false);
            stdio_put_string(read_buffer->head, value, false, false);
            stdio_flush();

            bytes_to_transfer = false;
            buffer_reset(read_buffer);
        }
        tight_loop_contents();
    }
}

_Atomic(bool) fifo_needs_reading = false;
void gpio_callback(uint gpio, uint32_t events) {
    if ((events & GPIO_IRQ_EDGE_RISE) == GPIO_IRQ_EDGE_RISE) fifo_needs_reading = true;
    else if ((events & GPIO_IRQ_EDGE_FALL) == GPIO_IRQ_EDGE_FALL) fifo_needs_reading = false;
}

void state_idle() {
    if (getchar_timeout_us(0) != PICO_ERROR_TIMEOUT) {
        // Reset both buffers
        memset(_0, 0, FIFO_BUFFER_LENGTH);
        memset(_1, 0, FIFO_BUFFER_LENGTH);
        buffer_reset(ping_pong_read_buffer(&buffer));
        buffer_reset(ping_pong_write_buffer(&buffer));

        // Transition to next state, re-enable FIFO and send synchronization signal.
        state = STATE_MEASURE;

        init_fifo(true);
        gpio_put(TRIGGER_OUT_GPIO, 0);
        sleep_ms(100);
        gpio_put(TRIGGER_OUT_GPIO, 1);
    }
}

void read_imu(size_t available_words, buffer_t *write_buffer, bool swap_on_full) {
    size_t words_to_read = MIN(available_words, buffer_remaining_capacity(write_buffer) / FIFO_BYTES_PER_WORD);

    lsm6dsox_burst_read(buffer_get_tail(write_buffer), words_to_read);
    
    // we assume all reads are successful
    write_buffer->offset += words_to_read * FIFO_BYTES_PER_WORD;

    if (swap_on_full && (buffer_remaining_capacity(write_buffer) <= BUFFER_TRANSFER_THRESHOLD)) {
        ping_pong_swap_buffers(&buffer);
        multicore_fifo_push_blocking(true);
    }
}

void state_measure() {
    static lsm6dsox_fifo_status_t status;
    static buffer_t *write_buffer;

    if (fifo_needs_reading) {
        write_buffer = ping_pong_write_buffer(&buffer);
        lsm6dsox_fifo_status(&status);
        read_imu(status.available_words, write_buffer, true);
    }

    if (getchar_timeout_us(0) != PICO_ERROR_TIMEOUT) {
        state = STATE_IDLE;

        // Disable the IMU. I've found that the gyroscope requires some
        // time to settle after enabling, so we opt to disable the FIFO
        // instead. In this case, we need to turn off the IMU first
        // because we don't want to lose the samples currently in the FIFO. 
        lsm6dsox_configure_gyro(LSM6DSOX_GYRO_OFF, GYRO_RANGE);

        // Flush FIFO and ping-pong buffers.
        lsm6dsox_fifo_status(&status);
        do {
            write_buffer = ping_pong_write_buffer(&buffer);
            read_imu(status.available_words, write_buffer, false);

            // If we have reached capacity, then we need to swap.
            if (buffer_remaining_capacity(write_buffer) <= BUFFER_TRANSFER_THRESHOLD) {
                ping_pong_swap_buffers(&buffer);
                multicore_fifo_push_blocking(true);
            }

            // Update status for loop condition.
            lsm6dsox_fifo_status(&status);
        } while (status.available_words > 0);

        // Now we can safely disable FIFO and re-enable IMU.
        init_fifo(false); fifo_needs_reading = false;
        lsm6dsox_configure_gyro(GYRO_RATE, GYRO_RANGE);
        
        // We swap to completely empty write buffer, which is likely.
        ping_pong_swap_buffers(&buffer);
        multicore_fifo_push_blocking(true);

        gpio_put(TRIGGER_OUT_GPIO, 0);
        sleep_ms(100);
        gpio_put(TRIGGER_OUT_GPIO, 1);
    }
}

int main() {
    stdio_init_all();

    multicore_launch_core1(fifo_read_watchdog);

// failsafe warning in case we forget to define I2C pins
#if !defined(i2c_default) || !defined(PICO_DEFAULT_I2C_SDA_PIN) || !defined(PICO_DEFAULT_I2C_SCL_PIN)
    #warning requires a board with I2C pins
        puts("Default I2C pins were not defined");
    return 0;
#else
    i2c_init(i2c_default, 400 * 1000);
    gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
    gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);

    gpio_init(FIFO_INT2_GPIO); gpio_init(TRIGGER_OUT_GPIO);
    gpio_set_irq_enabled_with_callback(FIFO_INT2_GPIO, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true, &gpio_callback);
    gpio_set_dir(TRIGGER_OUT_GPIO, GPIO_OUT);
    gpio_put(TRIGGER_OUT_GPIO, 1);

    ping_pong_create(&buffer, FIFO_BUFFER_LENGTH, _0, _1);

    // the LSM6DSOX requires 35ms to initialize itself on startup.
    sleep_ms(35);

    if (!init_imu()) {
        printf("Could not initialize IMU!\n");
        for (;;);
    }

    while (true) {
        switch (state) {
            case STATE_IDLE: state_idle(); break;
            case STATE_MEASURE: state_measure(); break;
        }

        tight_loop_contents();
    }
#endif
}
