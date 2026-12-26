#include <stdlib.h>
#include "pgm.h"

/* Xin bo nho cho anh */
unsigned char **grid_alloc(int width, int height)
{
    if (width <= 0 || height <= 0) {
        return NULL;
    }

    unsigned char **px = malloc(height * sizeof(unsigned char *));
    if (px == NULL) {
        return NULL;
    }

    for (int y = 0; y < height; y++) {
        px[y] = malloc(width);
        if (px[y] == NULL) {
            for (int i = 0; i < y; i++) {
                free(px[i]);
            }
            free(px);
            return NULL;
        }
    }

    return px;
}

/* Tra bo nho: tung hang truoc, mang con tro sau */
void grid_free(unsigned char **px, int height)
{
    if (px == NULL) {
        return;
    }
    for (int y = 0; y < height; y++) {
        free(px[y]);
    }
    free(px);
}
//Dọn ảnh
void image_free(Image *img)
{
    grid_free(img->px, img->height);
    img->px = NULL;
    img->width = 0;
    img->height = 0;
}