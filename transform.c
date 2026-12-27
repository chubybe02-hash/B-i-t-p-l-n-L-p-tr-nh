#include "pgm.h"
#include <stdlib.h>
void invert(Image *img) {
    int hang, cot;
    int gia_tri_max;

    if (img == NULL || img->px == NULL || img->width <= 0 || img->height <= 0) {
        return;
    }

    gia_tri_max = img->maxval;
    for (hang = 0; hang < img->height; hang++) {
        unsigned char *dong = *(img->px + hang);
        for (cot = 0; cot < img->width; cot++) {
            *(dong + cot) = gia_tri_max - *(dong + cot);
        }
    }
}

void flip_horizontal(Image *img) {
    int hang, cot, cot_doi;

    if (img == NULL || img->px == NULL || img->width <= 0 || img->height <= 0) {
        return;
    }

    for (hang = 0; hang < img->height; hang++) {
        unsigned char *dong = *(img->px + hang);
        for (cot = 0; cot < img->width / 2; cot++) {
            unsigned char tam;
            cot_doi = img->width - 1 - cot;
            tam = *(dong + cot);
            *(dong + cot) = *(dong + cot_doi);
            *(dong + cot_doi) = tam;
        }
    }
}

void flip_vertical(Image *img) {
    int hang, hang_doi;

    if (img == NULL || img->px == NULL || img->width <= 0 || img->height <= 0) {
        return;
    }

    for (hang = 0; hang < img->height / 2; hang++) {
        unsigned char *dong_tam;
        hang_doi = img->height - 1 - hang;
        dong_tam = *(img->px + hang);
        *(img->px + hang) = *(img->px + hang_doi);
        *(img->px + hang_doi) = dong_tam;
    }
}

void adjust(Image *img, double contrast, int brightness) {
    int hang, cot;

    if (img == NULL || img->px == NULL || img->width <= 0 || img->height <= 0) {
        return;
    }

    for (hang = 0; hang < img->height; hang++) {
        unsigned char *dong = *(img->px + hang);
        for (cot = 0; cot < img->width; cot++) {
            double gia_tri_moi;
            gia_tri_moi = contrast * (*(dong + cot) - 128) + 128 + brightness;
            if (gia_tri_moi < 0) {
                gia_tri_moi = 0;
            }
            if (gia_tri_moi > img->maxval) {
                gia_tri_moi = img->maxval;
            }
            *(dong + cot) = gia_tri_moi;
        }
    }
}
