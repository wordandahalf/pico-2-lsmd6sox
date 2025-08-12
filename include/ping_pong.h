typedef struct {
    uint8_t *head;

    size_t length;
    _Atomic(size_t) offset;
} buffer_t;

// returns the remaining number of bytes available to be filled
size_t buffer_remaining_capacity(buffer_t *self) {
    const size_t offset = self->offset;
    // handle possible overflow of unsigned subtraction
    if (offset >= self->length) return 0;
    return self->length - offset;
}

// returns a pointer to the tail of the buffer
void *buffer_get_tail(buffer_t *self) {
    const size_t offset = self->offset;
    return self->head + offset;
}

// moves the tail to the head of the buffer, resetting it
void buffer_reset(buffer_t *self) {
    self->offset = 0;
}

typedef struct {
    buffer_t _0, _1;

    // true indicates _0 is the read buffer and _1 is the write buffer,
    // false indicates the converse
    _Atomic(bool) read_flag;
} ping_pong_buffer_t;

// creates a ping-pong buffer with the provided length and buffer pointers
void ping_pong_create(ping_pong_buffer_t *value, size_t length, uint8_t *_0, uint8_t *_1) {
    value->_0 = (buffer_t){ .head = _0, .length = length, .offset = 0 };
    value->_1 = (buffer_t){ .head = _1, .length = length, .offset = 0 };
    value->read_flag = true;
}

// returns a pointer to the read buffer
buffer_t *ping_pong_read_buffer(ping_pong_buffer_t *self) {
    return self->read_flag ? &self->_0 : &self->_1;
}

// returns a pointer to the write buffer
buffer_t *ping_pong_write_buffer(ping_pong_buffer_t *self) {
    return self->read_flag ? &self->_1 : &self->_0;
}

// swaps the read and write buffers
void ping_pong_swap_buffers(ping_pong_buffer_t *self) {
    self->read_flag = !self->read_flag;
}