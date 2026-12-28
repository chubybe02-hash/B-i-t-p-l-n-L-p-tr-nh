#include <stdio.h>
#include <string.h>
#include "pgm.h"

/* Che do dong lenh: go het mot lan */
static int chay_lenh(int argc, char *argv[])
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
    } else if (strcmp(cmd, "--brightness") == 0 && argc == 5 &&
               sscanf(argv[4], "%d", &so) == 1 && so >= -255 && so <= 255) {
        adjust(&img, 1.0, so);
    } else if (strcmp(cmd, "--contrast") == 0 && argc == 5 &&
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

/* Doc mot dong tu ban phim, bo ky tu xuong dong */
static int doc_dong(const char *cau_hoi, char *s, int n)
{
    printf("%s", cau_hoi);
    fflush(stdout);
    if (fgets(s, n, stdin) == NULL) return 0;
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}

/* Che do menu: mo anh mot lan, chon so de xu ly */
static int chay_menu(void)
{
    char dong[260];
    Image img;

    /* 1. Mo anh, sai ten thi hoi lai */
    for (;;) {
        if (!doc_dong("Ten anh can mo (Enter de thoat): ", dong, sizeof dong) ||
            dong[0] == '\0') return 0;
        if (pgm_load(dong, &img) == 0) break;
        printf("Loi: khong doc duoc anh %s\n", dong);
    }

    /* 2. Lap lai menu den khi chon 0 */
    for (;;) {
        printf("\n===== MENU (anh %d x %d) =====\n", img.width, img.height);
        printf("1. Xoay cung chieu kim dong ho\n");
        printf("2. Xoay nguoc chieu kim dong ho\n");
        printf("3. Lat trai/phai\n");
        printf("4. Lat tren/duoi\n");
        printf("5. Dao mau\n");
        printf("6. Chinh do sang\n");
        printf("7. Chinh tuong phan\n");
        printf("8. Luu anh\n");
        printf("0. Thoat\n");

        int chon, so;
        double he_so;
        if (!doc_dong("Chon: ", dong, sizeof dong)) break;
        if (sscanf(dong, "%d", &chon) != 1) chon = -1;
        if (chon == 0) break;

        if (chon == 1) {
            if (rotate_cw(&img) == 0) printf("Da xoay.\n");
            else printf("Loi: khong du bo nho\n");
        } else if (chon == 2) {
            if (rotate_ccw(&img) == 0) printf("Da xoay.\n");
            else printf("Loi: khong du bo nho\n");
        } else if (chon == 3) {
            flip_horizontal(&img);
            printf("Da lat.\n");
        } else if (chon == 4) {
            flip_vertical(&img);
            printf("Da lat.\n");
        } else if (chon == 5) {
            invert(&img);
            printf("Da dao mau.\n");
        } else if (chon == 6) {
            if (doc_dong("Do sang (-255 den 255): ", dong, sizeof dong) &&
                sscanf(dong, "%d", &so) == 1 && so >= -255 && so <= 255) {
                adjust(&img, 1.0, so);
                printf("Da chinh do sang.\n");
            } else {
                printf("Loi: gia tri khong hop le\n");
            }
        } else if (chon == 7) {
            if (doc_dong("Tuong phan (0 den 10): ", dong, sizeof dong) &&
                sscanf(dong, "%lf", &he_so) == 1 && he_so >= 0 && he_so <= 10) {
                adjust(&img, he_so, 0);
                printf("Da chinh tuong phan.\n");
            } else {
                printf("Loi: gia tri khong hop le\n");
            }
        } else if (chon == 8) {
            char kieu[16];
            if (!doc_dong("Ten file ket qua: ", dong, sizeof dong) || dong[0] == '\0' ||
                !doc_dong("Dinh dang (1 = P5, 2 = P2): ", kieu, sizeof kieu) ||
                (strcmp(kieu, "1") != 0 && strcmp(kieu, "2") != 0)) {
                printf("Loi: chua luu, thong tin khong hop le\n");
            } else if (pgm_save(dong, &img, kieu[0] == '1') != 0) {
                printf("Loi: khong luu duoc anh %s\n", dong);
            } else {
                printf("Da luu: %s\n", dong);
            }
        } else {
            printf("Loi: hay chon so tu 0 den 8\n");
        }
    }

    /* 3. Tra bo nho */
    image_free(&img);
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc == 1) return chay_menu();   /* khong go gi them: mo menu */
    return chay_lenh(argc, argv);        /* co tham so: chay nhu cu */
}
