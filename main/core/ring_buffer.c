#include "ring_buffer.h"

bool rb_init(ring_buffer_t *rb, telemetry_data_t *buf, size_t capacity){
    if (rb == NULL || buf == NULL || capacity == 0){
        return false;
    }

    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
    rb->buffer = buf;

    return true;
}

bool rb_push(ring_buffer_t *rb, const telemetry_data_t *item){
    if (rb == NULL || item == NULL){
        return false;
    }

    rb->buffer[rb->head] = *item;
    rb->head = (rb->head + 1) % rb->capacity;
    if (rb->count < rb->capacity){
        rb->count++;
    }
    else {
        rb->tail = (rb->tail + 1) % rb->capacity;
    }

    return true;
}

bool rb_pop(ring_buffer_t *rb, telemetry_data_t *out_item){
    if (rb == NULL || out_item == NULL || rb->count == 0){
        return false;
    }

    *out_item = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % rb->capacity;

    rb->count--;

    return true;
}

bool rb_get_at(const ring_buffer_t *rb, size_t index, telemetry_data_t *out_item){
    if (rb == NULL || index < 0 || index >= rb->capacity || out_item == NULL){
        return false;
    }

    *out_item = rb->buffer[(rb->tail + index) % rb->capacity];
    return true;
}

bool rb_is_empty(const ring_buffer_t *rb){
    if (rb == NULL){
        return true;
    }

    return (rb->count == 0);
}

bool rb_is_full(const ring_buffer_t *rb){
    if (rb == NULL){
        return false;
    }

    return (rb->count == rb->capacity);
}

size_t rb_count(const ring_buffer_t *rb){
    if (rb == NULL){
        return 0;
    }

    return rb->count;
}