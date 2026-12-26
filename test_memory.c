#include <stdio.h>
#include "pgm.h"

int main(void)
{
    Image img = {3, 2, 255, NULL};

    img.px = grid_alloc(img.width, img.height);
    if (img.px == NULL) {
        printf("Cap phat that bai\n");
        return 1;
    }

    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            img.px[y][x] = y * 10 + x;
            printf("%3d ", img.px[y][x]);
        }
        printf("\n");
    }

    image_free(&img);
    return 0;
}