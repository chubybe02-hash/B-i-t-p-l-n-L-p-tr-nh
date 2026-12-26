#include <stdio.h>
#include "pgm.h"

void print_image(Image *img)
{
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++)
            printf("%3d ", img->px[y][x]);
        printf("\n");
    }
    printf("\n");
}

int main(void)
{
    Image img = {2, 3, 255, NULL};     /* rong 2, cao 3 */
    img.px = grid_alloc(img.width, img.height);
    if (img.px == NULL) return 1;

    for (int y = 0; y < img.height; y++)
        for (int x = 0; x < img.width; x++)
            img.px[y][x] = y * 2 + x + 1;

    print_image(&img);
    if (rotate_cw(&img) == 0) print_image(&img);
    if (rotate_ccw(&img) == 0) print_image(&img);

    image_free(&img);
    return 0;
}