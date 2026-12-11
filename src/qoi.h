#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#ifndef QOI_H
#define QOI_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

extern uint8_t* qoi_load (const char* file_path, uint32_t* width, uint32_t* height, uint8_t* channels, uint8_t* colorspace);
extern void     qoi_write(const char* file_path, uint32_t  width, uint32_t  height, uint8_t  channels, uint8_t  colorspace);

#ifdef __cplusplus
}
#endif // __cplusplus

#ifdef QOI_IMPLEMENTATION
#undef QOI_IMPLEMENTATION

#define QOI_OP_RGB      0xFE
#define QOI_OP_RGBA     0xFF

#define QOI_OP_MASK     0xC0
#define QOI_OP_INV_MASK 0x3F
#define QOI_OP_INDEX    0x00
#define QOI_OP_DIFF     0x40
#define QOI_OP_LUMA     0x80
#define QOI_OP_RUN      0xC0
#define QOI_END_BYTE    0x01

typedef struct {                     
    char    magic [4];               
    uint8_t width [4];               
    uint8_t height[4];               
    uint8_t channels;                
    uint8_t colorspace;              
} qoi_header;                        

typedef struct {                     
    union {                          
        uint32_t color;              
        struct {uint8_t r, g, b, a;};
    };                               
} rgba;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

static inline uint32_t _qoi_color_hash(rgba col) {
    return ((uint32_t)col.r * 3 + (uint32_t)col.g * 5 + (uint32_t)col.b * 7 + (uint32_t)col.a * 11) % 64;
}

static inline uint8_t* get_file_source(const char* file_path, size_t* size) {
    if (!file_path) return NULL;

    FILE* f = fopen(file_path, "rb");

    if (!f) return NULL;

    fseek(f, 0, SEEK_END);
    *size = (size_t)ftell(f);
    fseek(f, 0, SEEK_SET);

    if (*size == (size_t)-1L) {
        fclose(f);
        return NULL;
    }
    
    uint8_t* buffer = (uint8_t*)malloc(*size);

    size_t read = fread(buffer, 1, *size, f);

    fclose(f);

    if (read != *size) {
        free(buffer);
        return NULL;
    }

    return buffer;
}

uint8_t* qoi_load(const char* file_path, uint32_t* width, uint32_t* height, uint8_t* channels, uint8_t* colorspace) {    
    size_t size = 0;
    uint8_t* file = get_file_source(file_path, &size);

    if (size < sizeof(qoi_header)) {
        free(file);
        return NULL;
    }
    
    qoi_header* header = (qoi_header*)file;

    if (strncmp(header->magic, "qoif", 4) != 0) {
        free(file);
        return NULL;
    }

    uint32_t img_width =  ((uint32_t)header->width[0] << 24) |
                          ((uint32_t)header->width[1] << 16) |
                          ((uint32_t)header->width[2] <<  8) |
                          ((uint32_t)header->width[3] <<  0);

    uint32_t img_height = ((uint32_t)header->height[0] << 24) |
                          ((uint32_t)header->height[1] << 16) |
                          ((uint32_t)header->height[2] <<  8) |
                          ((uint32_t)header->height[3] <<  0);

    if (width)      *width      = img_width;
    if (height)     *height     = img_height;
    if (channels)   *channels   = header->channels;
    if (colorspace) *colorspace = header->colorspace;

    rgba* image = (rgba*)calloc(img_width * img_height, sizeof(rgba));
    rgba pixel_array[64] = {0};

    size_t pos = sizeof(qoi_header);
    size_t img_index = 0;
    rgba prev_pixel = (rgba){.r = 0, .g = 0, .b = 0, .a = 255};

    while (pos < (size - 8)) { // 8-byte end marker
        uint8_t byte    = file[pos++];
        uint8_t op_code = byte & QOI_OP_MASK;
        uint8_t payload = byte & QOI_OP_INV_MASK;

        if (op_code == QOI_OP_INDEX) {
            image[img_index] = pixel_array[payload];
        } else if (op_code == QOI_OP_DIFF) {
            int8_t db = ((int8_t)(payload >> 0) & 0x3) - 2;
            int8_t dg = ((int8_t)(payload >> 2) & 0x3) - 2;
            int8_t dr = ((int8_t)(payload >> 4) & 0x3) - 2;
            image[img_index] = prev_pixel;
            image[img_index].r += dr;
            image[img_index].g += dg;
            image[img_index].b += db;
        } else if (op_code == QOI_OP_LUMA) {
            uint8_t dr = payload;
            uint8_t d0 = file[pos++];
            
        } else {
            if (byte == QOI_OP_RGB) {
                image[img_index] = (rgba){
                    .r = file[pos++],
                    .g = file[pos++],
                    .b = file[pos++],
                    .a = prev_pixel.a,
                };
            } else if (byte == QOI_OP_RGBA) {
                image[img_index] = (rgba){
                    .r = file[pos++],
                    .g = file[pos++],
                    .b = file[pos++],
                    .a = file[pos++],
                };
            } else { // QOI_OP_RUN
                for (uint8_t i = 0; i <= payload; ++i) {
                    image[img_index] = prev_pixel;
                    if (i != payload) img_index++;
                }
            }
        }

        uint32_t index = _qoi_color_hash(image[img_index]);
        pixel_array[index] = image[img_index];
        prev_pixel = image[img_index];
        img_index++;
    }

    free(file);
 
    return (uint8_t*)image;
}

void qoi_write(const char* file_path, uint32_t width, uint32_t height, uint8_t channels, uint8_t colorspace) {
    (void)file_path;
    (void)width;
    (void)height;
    (void)channels;
    (void)colorspace;
    
    return;
}


#ifdef __cplusplus
}
#endif // __cplusplus

#endif // QOI_IMPLEMENTATION

#endif // QOI_H