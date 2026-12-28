#include <stdio.h>
#include <string.h>
#include "pgm.h"

int main(int argc, char *argv[])
{
    /* 1. Muon ghi dang P2 thi them --ascii o cuoi */
    int binary = 1;
    if (argc > 1 && strcmp(argv[argc - 1], "--ascii") == 0) {
        binary = 0;
        argc--;                        /* bo tu --ascii ra khoi danh sach */
    }

    /* 2. Kiem tra co du tham so khong */
    if (argc < 4) {
        printf("Cach dung: pgm anh_vao anh_ra lenh [so] [--ascii]\n");
        printf("Lenh: --invert --flip-h --flip-v --rotate-cw --rotate-ccw\n");
        printf("      --brightness so (-255 den 255)\n");
        printf("      --contrast so (0 den 10)\n");
        return 1;
    }
    char *cmd = argv[3];

    /* Chi --brightness va --contrast co them mot so */
    int can_so = strcmp(cmd, "--brightness") == 0 || strcmp(cmd, "--contrast") == 0;
    if (argc != (can_so ? 5 : 4)) {
        printf("Loi: thieu hoac thua tham so cho lenh %s\n", cmd);
        return 1;
    }

    /* 3. Doc anh */
    Image img;
    if (pgm_load(argv[1], &img) != 0) {
        printf("Loi: khong doc duoc anh %s\n", argv[1]);
        return 1;
    }

    /* 4. Lam theo lenh */
    int ok = 1;                        /* 1 = on, 0 = co loi */
    int so;
    double he_so;

    if (strcmp(cmd, "--invert") == 0) {
        invert(&img);
    } else if (strcmp(cmd, "--flip-h") == 0) {
        flip_horizontal(&img);
    } else if (strcmp(cmd, "--flip-v") == 0) {
        flip_vertical(&img);
    } else if (strcmp(cmd, "--rotate-cw") == 0) {
        ok = (rotate_cw(&img) == 0);
    } else if (strcmp(cmd, "--rotate-ccw") == 0) {
        ok = (rotate_ccw(&img) == 0);
    } else if (strcmp(cmd, "--brightness") == 0 &&
               sscanf(argv[4], "%d", &so) == 1 && so >= -255 && so <= 255) {
        adjust(&img, 1.0, so);
    } else if (strcmp(cmd, "--contrast") == 0 &&
               sscanf(argv[4], "%lf", &he_so) == 1 && he_so >= 0 && he_so <= 10) {
        adjust(&img, he_so, 0);
    } else {
        ok = 0;                        /* lenh la hoac so khong hop le */
    }

    /* 5. Luu anh */
    if (!ok) {
        printf("Loi: khong thuc hien duoc lenh %s\n", cmd);
    } else if (pgm_save(argv[2], &img, binary) != 0) {
        printf("Loi: khong luu duoc anh %s\n", argv[2]);
        ok = 0;
    } else {
        printf("Da luu: %s\n", argv[2]);
    }

    /* 6. Tra bo nho */
    image_free(&img);
    return ok ? 0 : 1;
}
