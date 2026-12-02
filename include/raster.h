#ifndef RASTER_H
#define RASTER_H

#include <stdint.h>
#include <stddef.h>

extern void asm_clear_buffer(uint32_t *buf, size_t pixel_count, uint32_t color);
extern void asm_put_pixel(uint32_t *buf, int width, int height, int x, int y, uint32_t color);
extern void asm_draw_line(uint32_t *buf, int width, int height, int x0, int y0, int x1, int y1, uint32_t color);

#endif
