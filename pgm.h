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

int pgm_load(const char *path, Image *img);
int pgm_save(const char *path, const Image *img, int binary);

void invert(Image *img);
void flip_horizontal(Image *img);
void flip_vertical(Image *img);
void adjust(Image *img, double contrast, int brightness);

#endif
