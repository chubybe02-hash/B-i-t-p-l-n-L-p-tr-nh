#include <stdlib.h>
#include "pgm.h"
int rotate_cw(Image *img)      /* xoay cung chieu kim dong ho */
{
    int new_w = img->height;
    int new_h = img->width;
    unsigned char **out = grid_alloc(new_w, new_h);
    if (out == NULL) return 1;

    for (int y = 0; y < new_h; y++)
        for (int x = 0; x < new_w; x++)
            /* out[y][x] = px[H-1-x][y] */
            *(*(out + y) + x) = *(*(img->px + img->height - 1 - x) + y);

    grid_free(img->px, img->height);   /* tra mang cu */
    img->px = out;
    img->width = new_w;
    img->height = new_h;
    return 0;
}

int rotate_ccw(Image *img)     /* xoay nguoc chieu kim dong ho */
{
    int new_w = img->height;
    int new_h = img->width;
    unsigned char **out = grid_alloc(new_w, new_h);
    if (out == NULL) return 1;

    for (int y = 0; y < new_h; y++)
        for (int x = 0; x < new_w; x++)
            /* out[y][x] = px[x][W-1-y] */
            *(*(out + y) + x) = *(*(img->px + x) + img->width - 1 - y);

    grid_free(img->px, img->height);
    img->px = out;
    img->width = new_w;
    img->height = new_h;
    return 0;
}