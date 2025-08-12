#ifndef _LSM6DSOX_H_
#define _LSM6DSOX_H_

#define CHECK_BIT(x, bit) ((x) & (1UL << (bit))) != 0

#define LSM6DSOX_ADDR _u(0x6A)

#define LSM6DSOX_FUNC_CFG_ACCESS     _u(0x01)
#define LSM6DSOX_PIN_CTRL            _u(0x02)

#define LSM6DSOX_S4S_TPH_L           _u(0x04)
#define LSM6DSOX_S4S_TPH_H           _u(0x05)
#define LSM6DSOX_S4S_RR              _u(0x06)

#define LSM6DSOX_FIFO_CTRL1          _u(0x07)
#define LSM6DSOX_FIFO_CTRL2          _u(0x08)
#define LSM6DSOX_FIFO_CTRL3          _u(0x09)
#define LSM6DSOX_FIFO_CTRL4          _u(0x0A)

#define LSM6DSOX_COUNTER_BDR_REG1    _u(0x0B)
#define LSM6DSOX_COUNTER_BDR_REG2    _u(0x0C)

#define LSM6DSOX_INT1_CTRL           _u(0x0D)
#define LSM6DSOX_INT2_CTRL           _u(0x0E)

#define LSM6DSOX_WHO_AM_I            _u(0x0F)

#define LSM6DSOX_CTRL1_XL            _u(0x10)   // Accelerometer control register       (R/W)
#define LSM6DSOX_CTRL2_G             _u(0x11)   // Gyroscope control register           (R/W)
#define LSM6DSOX_CTRL3_C             _u(0x12)
#define LSM6DSOX_CTRL4_C             _u(0x13)
#define LSM6DSOX_CTRL5_C             _u(0x14)
#define LSM6DSOX_CTRL6_C             _u(0x15)   // Control register 6                   (R/W)
#define LSM6DSOX_CTRL7_G             _u(0x16)   // Control register 7                   (R/W)
#define LSM6DSOX_CTRL8_XL            _u(0x17)   // Control register 8                   (R/W)
#define LSM6DSOX_CTRL9_XL            _u(0x18)
#define LSM6DSOX_CTRL10_C            _u(0x19)

#define LSM6DSOX_ALL_INT_SRC         _u(0x1A)
#define LSM6DSOX_WAKE_UP_SRC         _u(0x1B)
#define LSM6DSOX_TAP_SRC             _u(0x1C)
#define LSM6DSOX_D6D_SRC             _u(0x1D)

#define LSM6DSOX_STATUS_REG          _u(0x1E)

#define LSM6DSOX_OUT_TEMP_L          _u(0x20)
#define LSM6DSOX_OUT_TEMP_H          _u(0x21)

#define LSM6DSOX_OUTX_L_G            _u(0x22)
#define LSM6DSOX_OUTX_H_G            _u(0x23)
#define LSM6DSOX_OUTY_L_G            _u(0x24)
#define LSM6DSOX_OUTY_H_G            _u(0x25)
#define LSM6DSOX_OUTZ_L_G            _u(0x26)
#define LSM6DSOX_OUTZ_H_G            _u(0x27)

#define LSM6DSOX_OUTX_L_A            _u(0x28)
#define LSM6DSOX_OUTX_H_A            _u(0x29)
#define LSM6DSOX_OUTY_L_A            _u(0x2A)
#define LSM6DSOX_OUTY_H_A            _u(0x2B)
#define LSM6DSOX_OUTZ_L_A            _u(0x2C)
#define LSM6DSOX_OUTZ_H_A            _u(0x2D)

#define LSM6DSOX_EMB_FUNC_STATUS_MAINPAGE _u(0x35)
#define LSM6DSOX_FSM_STATUS_A_MAINPAGE    _u(0x36)
#define LSM6DSOX_FSM_STATUS_B_MAINPAGE    _u(0x37)
#define LSM6DSOX_MLC_STATUS_MAINPAGE      _u(0x38)
#define LSM6DSOX_STATUS_MASTER_MAINPAGE   _u(0x39)

#define LSM6DSOX_FIFO_STATUS1        _u(0x3A)
#define LSM6DSOX_FIFO_STATUS2        _u(0x3B)

#define LSM6DSOX_TIMESTAMP0          _u(0x40)
#define LSM6DSOX_TIMESTAMP1          _u(0x41)
#define LSM6DSOX_TIMESTAMP2          _u(0x42)
#define LSM6DSOX_TIMESTAMP3          _u(0x43)

#define LSM6DSOX_UI_STATUS_REG_OIS   _u(0x49)
#define LSM6DSOX_UI_OUTX_L_G_OIS     _u(0x4A)
#define LSM6DSOX_UI_OUTX_H_G_OIS     _u(0x4B)
#define LSM6DSOX_UI_OUTY_L_G_OIS     _u(0x4C)
#define LSM6DSOX_UI_OUTY_H_G_OIS     _u(0x4D)
#define LSM6DSOX_UI_OUTZ_L_G_OIS     _u(0x4E)
#define LSM6DSOX_UI_OUTZ_H_G_OIS     _u(0x4F)
#define LSM6DSOX_UI_OUTX_L_A_OIS     _u(0x50)
#define LSM6DSOX_UI_OUTX_H_A_OIS     _u(0x51)
#define LSM6DSOX_UI_OUTY_L_A_OIS     _u(0x52)
#define LSM6DSOX_UI_OUTY_H_A_OIS     _u(0x53)
#define LSM6DSOX_UI_OUTZ_L_A_OIS     _u(0x54)
#define LSM6DSOX_UI_OUTZ_H_A_OIS     _u(0x55)

#define LSM6DSOX_TAP_CFG0            _u(0x56)
#define LSM6DSOX_TAP_CFG1            _u(0x57)
#define LSM6DSOX_TAP_CFG2            _u(0x58)
#define LSM6DSOX_TAP_THS_6D          _u(0x59)

#define LSM6DSOX_INT_DUR2            _u(0x5A)

#define LSM6DSOX_WAKE_UP_THS         _u(0x5B)
#define LSM6DSOX_WAKE_UP_DUR         _u(0x5C)

#define LSM6DSOX_FREE_FALL           _u(0x5D)

#define LSM6DSOX_MD1_CFG             _u(0x5E)
#define LSM6DSOX_MD2_CFG             _u(0x5F)

#define LSM6DSOX_S4S_ST_CMD_CODE     _u(0x60)
#define LSM6DSOX_S4S_DT_REG          _u(0x61)

#define LSM6DSOX_I3C_BUS_AVB         _u(0x62)

#define LSM6DSOX_INTERNAL_FREQ_FINE  _u(0x63)

#define LSM6DSOX_UI_INT_OIS          _u(0x6F)
#define LSM6DSOX_UI_CTRL1_OIS        _u(0x70)
#define LSM6DSOX_UI_CTRL2_OIS        _u(0x71)
#define LSM6DSOX_UI_CTRL3_OIS        _u(0x72)

#define LSM6DSOX_X_OFS_USR           _u(0x73)
#define LSM6DSOX_Y_OFS_USR           _u(0x74)
#define LSM6DSOX_Z_OFS_USR           _u(0x75)

#define LSM6DSOX_FIFO_DATA_OUT_TAG   _u(0x78)
#define LSM6DSOX_FIFO_DATA_OUT_X_L   _u(0x79)
#define LSM6DSOX_FIFO_DATA_OUT_X_H   _u(0x7A)
#define LSM6DSOX_FIFO_DATA_OUT_Y_L   _u(0x7B)
#define LSM6DSOX_FIFO_DATA_OUT_Y_H   _u(0x7C)
#define LSM6DSOX_FIFO_DATA_OUT_Z_L   _u(0x7D)
#define LSM6DSOX_FIFO_DATA_OUT_Z_H   _u(0x7E)

#define WHO_AM_I_DEFAULT    _u(0x6C)

typedef enum {
    LSM6DSOX_GYRO_OFF       = 0b0000,
    LSM6DSOX_GYRO_12_5_HZ   = 0b0001,
    LSM6DSOX_GYRO_26_HZ     = 0b0010,
    LSM6DSOX_GYRO_52_HZ     = 0b0011,
    LSM6DSOX_GYRO_104_HZ    = 0b0100,
    LSM6DSOX_GYRO_208_HZ    = 0b0101,
    LSM6DSOX_GYRO_416_HZ    = 0b0110,
    LSM6DSOX_GYRO_833_HZ    = 0b0111,
    LSM6DSOX_GYRO_1_66_KHZ  = 0b1000,
    LSM6DSOX_GYRO_3_33_KHZ  = 0b1001,
    LSM6DSOX_GYRO_6_66_KHZ  = 0b1010,

    // only for FIFO BDR
    LSM6DSOX_GYRO_6_5_HZ    = 0b1011,
} lsm6dsox_gyro_odr_t;

typedef enum {
    LSM6DSOX_ACCEL_OFF       = 0b0000,
    LSM6DSOX_ACCEL_12_5_HZ   = 0b0001,
    LSM6DSOX_ACCEL_26_HZ     = 0b0010,
    LSM6DSOX_ACCEL_52_HZ     = 0b0011,
    LSM6DSOX_ACCEL_104_HZ    = 0b0100,
    LSM6DSOX_ACCEL_208_HZ    = 0b0101,
    LSM6DSOX_ACCEL_416_HZ    = 0b0110,
    LSM6DSOX_ACCEL_833_HZ    = 0b0111,
    LSM6DSOX_ACCEL_1_66_KHZ  = 0b1000,
    LSM6DSOX_ACCEL_3_33_KHZ  = 0b1001,
    LSM6DSOX_ACCEL_6_66_KHZ  = 0b1010,
    LSM6DSOX_ACCEL_1_6_HZ    = 0b1011,
} lsm6dsox_accel_odr_t;

typedef enum {
    LSM6DSOX_GYRO_250_DPS  = 0b0000,
    LSM6DSOX_GYRO_500_DPS  = 0b0001,
    LSM6DSOX_GYRO_1000_DPS = 0b0010,
    LSM6DSOX_GYRO_2000_DPS = 0b0011,

    // special case, configured in a separate field
    LSM6DSOX_GYRO_125_DPS  = 0b1111
} lsm6dsox_gyro_range_t;

typedef enum {
    LSM6DSOX_INT_DRDY_XL   = 1 << 0,
    LSM6DSOX_INT_DRDY_G    = 1 << 1,
    LSM6DSOX_INT_BOOT      = 1 << 2,
    LSM6DSOX_INT_FIFO_TH   = 1 << 3,
    LSM6DSOX_INT_FIFO_OVR  = 1 << 4,
    LSM6DSOX_INT_FIFO_FULL = 1 << 5,
    LSM6DSOX_INT_CNT_BDR   = 1 << 6,

    // only for INT1
    LSM6DSOX_INT1_DEN_DRDY = 1 << 7
} lsm6dsox_int_source_t;

typedef enum {
    LSM6DSOX_UNCOPTR_RATE_NONE = 0,
    LSM6DSOX_UNCOPTR_RATE_8    = 1,
    LSM6DSOX_UNCOPTR_RATE_16   = 2,
    LSM6DSOX_UNCOPTR_RATE_32   = 3,
} lsm6dsox_uncompressed_rate_t;

typedef enum {
    LSM6DSOX_TS_NOT_BATCHED = 0,
    LSM6DSOX_TS_DECIMATE_1  = 1,
    LSM6DSOX_TS_DECIMATE_8  = 2,
    LSM6DSOX_TS_DECIMATE_32 = 3,
} lsm6dsox_timestamp_decimation_t;

typedef enum {
    LSM6DSOX_TEMP_OFF      = 0,
    LSM6DSOX_TEMP_1_6_HZ   = 1,
    LSM6DSOX_TEMP_12_5_HZ  = 2,
    LSM6DSOX_TEMP_52_HZ    = 3,
} lsm6dsox_temperature_bdr_t;

typedef enum {
    LSM6DSOX_FIFO_OFF      = 0,
    LSM6DSOX_FIFO_ON       = 1,
    LSM6DSOX_CONTU_TO_FIFO = 3,
    LSM6DSOX_BYP_TO_CONTU  = 4,
    LSM6DSOX_CONTINUOUS    = 6,
    LSM6DSOX_BYP_TO_FIFO   = 7,
} lsm6dsox_fifo_mode_t;

typedef struct {
    // indicates the number of words (1 byte TAG + 6 bytes) currently available in the FIFO
    uint16_t available_words;

    // indicates there are at least WTM (see FIFO_CTRL1,2) words currently in the FIFO
    bool reached_watermark;

    // indicates FIFO is completely filled
    bool has_overrun;

    // indicates FIFO will be completely filled next ODR
    bool will_be_full;

    // indicates the configured BDR threshold (see COUNTER_BDR_REG1,2) has been reached
    bool batched_threshold_reached;
} lsm6dsox_fifo_status_t;

typedef struct {
    float vel_x;
    float vel_y;
    float vel_z;
} lsm6dsox_gyro_event_t;

static bool error_or_timeout(uint32_t result) {
    return result == PICO_ERROR_GENERIC || result == PICO_ERROR_TIMEOUT;
}

static uint8_t read_byte_blocking(uint8_t reg) {
    i2c_write_blocking(i2c_default, LSM6DSOX_ADDR, &reg, 1, true);
    
    uint8_t buffer;
    i2c_read_blocking(i2c_default, LSM6DSOX_ADDR, &buffer, 1, false);

    return buffer;
}

static bool write_byte_blocking(uint8_t reg, uint8_t value) {
    uint8_t buffer[2];
    buffer[0] = reg; buffer[1] = value;

    uint32_t result = i2c_write_blocking(i2c_default, LSM6DSOX_ADDR, buffer, 2, false);
    return !error_or_timeout(result);
}

static bool lsm6dsox_init() {
    uint8_t buffer[32];
    uint32_t result;

    buffer[0] = LSM6DSOX_WHO_AM_I;
    result = i2c_write_blocking_until(i2c_default, LSM6DSOX_ADDR, buffer, 1, true, make_timeout_time_ms(1000));
    if (error_or_timeout(result)) return false;

    result = i2c_read_blocking_until(i2c_default, LSM6DSOX_ADDR, buffer, 1, false, make_timeout_time_ms(1000));
    if (error_or_timeout(result)) return false;

    if (buffer[0] != WHO_AM_I_DEFAULT) return false;

    return true;
}

static bool lsm6dsox_configure_gyro(lsm6dsox_gyro_odr_t odr, lsm6dsox_gyro_range_t range) {
    uint8_t value = ((odr & 0x0f) << 4);

    switch (range) {
        case LSM6DSOX_GYRO_125_DPS:
            value |= 1 << 1;
            break;
        default:
            value |= (range & 0x3) << 2;
            break;
    }

    return write_byte_blocking(LSM6DSOX_CTRL2_G, value);
}

static bool lsm6dsox_set_timestamps(bool enabled) {
    return write_byte_blocking(LSM6DSOX_CTRL10_C, 1 << 5);
}

static bool lsm6dsox_configure_int1(uint8_t int_mask) {
    return write_byte_blocking(LSM6DSOX_INT1_CTRL, int_mask);
}

static bool lsm6dsox_configure_int2(uint8_t int_mask) {
    return write_byte_blocking(LSM6DSOX_INT2_CTRL, int_mask & 0x7F);
}

static bool lsm6dsox_gyro_ready() {
    uint8_t result = read_byte_blocking(LSM6DSOX_STATUS_REG);
    return (result != -1) && ((result & 0x2) == 0x2);
}

static bool lsm6dsox_read_gyro(lsm6dsox_gyro_event_t *event, lsm6dsox_gyro_range_t range) {
    float scale = 1 / 32768.0f;
    switch (range) {
        case LSM6DSOX_GYRO_125_DPS:  scale *= 125.0f; break;
        case LSM6DSOX_GYRO_250_DPS:  scale *= 250.0f; break;
        case LSM6DSOX_GYRO_500_DPS:  scale *= 500.0f; break;
        case LSM6DSOX_GYRO_1000_DPS: scale *= 1000.0f; break;
        case LSM6DSOX_GYRO_2000_DPS: scale *= 2000.0f; break;
    }

    // todo: very, VERY slow way of doing it. use the FIFO, stream with PIO.
    int16_t vel_x = (read_byte_blocking(LSM6DSOX_OUTX_H_G) << 8) | read_byte_blocking(LSM6DSOX_OUTX_L_G);
    int16_t vel_y = (read_byte_blocking(LSM6DSOX_OUTY_H_G) << 8) | read_byte_blocking(LSM6DSOX_OUTY_L_G);
    int16_t vel_z = (read_byte_blocking(LSM6DSOX_OUTZ_H_G) << 8) | read_byte_blocking(LSM6DSOX_OUTZ_L_G);

    event->vel_x = (float) vel_x * scale;
    event->vel_y = (float) vel_y * scale;
    event->vel_z = (float) vel_z * scale;

    return true;
}

static bool lsm6dsox_fifo_status(lsm6dsox_fifo_status_t *status) {
    uint8_t diff_fifo_7_0 = read_byte_blocking(LSM6DSOX_FIFO_STATUS1);
    uint8_t fifo_status2 = read_byte_blocking(LSM6DSOX_FIFO_STATUS2);

    status->available_words   = ((fifo_status2 & 0x3) << 8) | diff_fifo_7_0;
    status->reached_watermark = CHECK_BIT(fifo_status2, 7);
    status->has_overrun       = CHECK_BIT(fifo_status2, 6);
    status->will_be_full      = CHECK_BIT(fifo_status2, 5);
    status->batched_threshold_reached = CHECK_BIT(fifo_status2, 4);

    return true;
}

static bool lsm6dsox_configure_fifo(
    uint16_t watermark_threshold, bool fifo_length_is_threshold,
    bool enable_compression, bool batch_odr_change,
    lsm6dsox_uncompressed_rate_t forced_rate,
    lsm6dsox_timestamp_decimation_t timestep_decimation,
    lsm6dsox_temperature_bdr_t temp_bdr,
    lsm6dsox_fifo_mode_t mode
) {
    bool ok = write_byte_blocking(LSM6DSOX_FIFO_CTRL1, watermark_threshold & 0xFF);
    if (!ok) return false;

    uint8_t value = (watermark_threshold >> 8) & 0x1;
    value |= fifo_length_is_threshold << 7;
    value |= enable_compression << 6;
    value |= batch_odr_change << 4;
    value |= forced_rate << 1;

    ok = write_byte_blocking(LSM6DSOX_FIFO_CTRL2, value);
    if (!ok) return false;

    value = (timestep_decimation << 6);
    value |= (temp_bdr << 4);
    value |= mode;
    ok = write_byte_blocking(LSM6DSOX_FIFO_CTRL4, value);
    if (!ok) return false;

    // enable embedded functions
    if (!write_byte_blocking(LSM6DSOX_FUNC_CFG_ACCESS, 0x80)) return false;

    // set compression
    if (!write_byte_blocking(0x05, enable_compression ? 0x08 : 0x00)) return false;

    // disable embdedded functions
    return write_byte_blocking(LSM6DSOX_FUNC_CFG_ACCESS, 0x00);
}

static bool lsm6dsox_set_fifo_bdr(lsm6dsox_accel_odr_t accel, lsm6dsox_gyro_odr_t gyro) {
    return write_byte_blocking(LSM6DSOX_FIFO_CTRL3, ((uint8_t) gyro << 4) | accel);
}

static bool lsm6dsox_burst_read(uint8_t *buffer, size_t words) {
    uint8_t addr = LSM6DSOX_FIFO_DATA_OUT_TAG;
    i2c_write_blocking(i2c_default, LSM6DSOX_ADDR, &addr, 1, true);
    for (size_t i = 0; i < words; i++) {
        // todo: use i2c_read_burst_blocking
        i2c_read_burst_blocking(i2c_default, LSM6DSOX_ADDR, buffer, 7);
        buffer += 7;
    }

    return true;
}

#endif