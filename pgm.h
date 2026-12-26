#ifndef PGM_H
#define PGM_H

typedef struct {
    int width, height, maxval;
    unsigned char **px;
} Image;

unsigned char **grid_alloc(int width, int height);
void grid_free(unsigned char **px, int height);
void image_free(Image *img);

int rotate_cw(Image *img);
int rotate_ccw(Image *img);

#endif