#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
    float temperature;
    float humidity;
    uint32_t timestamp_ms;
} telemetry_data_t;

typedef struct {
    telemetry_data_t *buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} ring_buffer_t;

bool rb_init(ring_buffer_t *rb, telemetry_data_t *buf, size_t capacity);
bool rb_push(ring_buffer_t *rb, const telemetry_data_t *item);
bool rb_pop(ring_buffer_t *rb, telemetry_data_t *out_item);
bool rb_get_at(const ring_buffer_t *rb, size_t index, telemetry_data_t *out_item);
bool rb_is_empty(const ring_buffer_t *rb);
bool rb_is_full(const ring_buffer_t *rb);
size_t rb_count(const ring_buffer_t *rb);

#endif // RING_BUFFER_H