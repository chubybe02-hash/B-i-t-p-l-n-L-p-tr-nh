#include "pgm.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Quyet dinh thiet ke #1 - Quy uoc ma loi:
 * pgm.h chi ghi "return 0 on success". Minh dung ma am de phan biet nhanh
 * loai loi khi debug/ghi log o main.c (moi gia tri != 0 deu la that bai).
 */
enum {
    PGM_OK = 0,
    PGM_ERR_ARGS = -1,
    PGM_ERR_OPEN = -2,
    PGM_ERR_HEADER = -3,
    PGM_ERR_UNSUPPORTED = -4,
    PGM_ERR_ALLOC = -5,
    PGM_ERR_DATA = -6
};

static void reset_image(Image *img) {
    if (!img) {
        return;
    }
    img->width = 0;
    img->height = 0;
    img->maxval = 0;
    img->px = NULL;
}

/*
 * Quyet dinh thiet ke #2 - Bo qua khoang trang va comment '#' trong header:
 * De an toan cho ca header P2 va P5 khi co comment o giua cac token,
 * ham nay doc tung ky tu: gap '#' thi bo qua den het dong, gap isspace()
 * thi bo qua. Tra ve 0 neu gap EOF.
 */
static int skip_ws_and_comments(FILE *fp) {
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '#') {
            while ((ch = fgetc(fp)) != EOF && ch != '\n') {
                /* Bo qua phan con lai cua dong chu thich */
            }
            if (ch == EOF) {
                return 0;
            }
        } else if (!isspace((unsigned char)ch)) {
            ungetc(ch, fp);
            return 1;
        }
    }
    return 0;
}

static int read_header_int(FILE *fp, int *out) {
    if (!skip_ws_and_comments(fp)) {
        return 0;
    }
    return fscanf(fp, "%d", out) == 1;
}

int pgm_load(const char *path, Image *img) {
    if (!path || !img) {
        return PGM_ERR_ARGS;
    }
    reset_image(img);

    /*
     * Quyet dinh thiet ke #3 - Luon mo bang "rb":
     * P2 van doc duoc bang "rb" (fscanf bo qua \r\n), dong thoi tranh duoc
     * loi CRLF/EOF lam hong du lieu nhi phan P5 tren Windows.
     */
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        return PGM_ERR_OPEN;
    }

    char magic[3] = {0};
    if (!skip_ws_and_comments(fp) || fscanf(fp, "%2s", magic) != 1) {
        fclose(fp);
        return PGM_ERR_HEADER;
    }

    int is_binary = 0;
    if (strcmp(magic, "P2") == 0) {
        is_binary = 0;
    } else if (strcmp(magic, "P5") == 0) {
        is_binary = 1;
    } else {
        /* Tu choi P3, P1, P6 hoac magic la */
        fclose(fp);
        return PGM_ERR_UNSUPPORTED;
    }

    int width = 0, height = 0, maxval = 0;
    if (!read_header_int(fp, &width) || !read_header_int(fp, &height) ||
        !read_header_int(fp, &maxval)) {
        fclose(fp);
        return PGM_ERR_HEADER;
    }

    if (width <= 0 || height <= 0) {
        fclose(fp);
        return PGM_ERR_HEADER;
    }

    /* De quy dinh dung unsigned char nen tu choi maxval > 255 */
    if (maxval <= 0 || maxval > 255) {
        fclose(fp);
        return PGM_ERR_UNSUPPORTED;
    }

    unsigned char **px = grid_alloc(width, height);
    if (!px) {
        fclose(fp);
        return PGM_ERR_ALLOC;
    }

    if (is_binary) {
        /*
         * Quyet dinh thiet ke #4 - Dung 1 ky tu trang sau maxval cho P5:
         * Theo chuan PGM va luu y trong de, sau maxval phai co dung 1 ky tu
         * trang (thuong la '\n') truoc khi bat dau byte anh tho.
         */
        int sep = fgetc(fp);
        if (sep == EOF || !isspace((unsigned char)sep)) {
            grid_free(px, height);
            fclose(fp);
            return PGM_ERR_HEADER;
        }

        for (int y = 0; y < height; ++y) {
            size_t got = fread(px[y], 1, (size_t)width, fp);
            if (got != (size_t)width) {
                grid_free(px, height);
                fclose(fp);
                return PGM_ERR_DATA;
            }
            for (int x = 0; x < width; ++x) {
    if (px[y][x] > maxval) {
        grid_free(px, height);
        fclose(fp);
        return PGM_ERR_DATA;
    }
}
        }
    } else {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int val = 0;
                if (fscanf(fp, "%d", &val) != 1) {
                    grid_free(px, height);
                    fclose(fp);
                    return PGM_ERR_DATA;
                }
                /*
                 * Quyet dinh thiet ke #5 - Kiem tra gia tri pixel P2:
                 * Tu choi gia tri am; neu lon hon maxval thi bao loi thay vi
                 * ep ngam de tranh che giau file P2 bi hong du lieu.
                 */
                if (val < 0 || val > maxval) {
                    grid_free(px, height);
                    fclose(fp);
                    return PGM_ERR_DATA;
                }
                px[y][x] = (unsigned char)val;
            }
        }
    }

    fclose(fp);
    img->width = width;
    img->height = height;
    img->maxval = maxval;
    img->px = px;
    return PGM_OK;
}

int pgm_save(const char *path, const Image *img, int binary) {
    if (!path || !img || !img->px) {
        return PGM_ERR_ARGS;
    }
    if (img->width <= 0 || img->height <= 0 || img->maxval <= 0 || img->maxval > 255) {
        return PGM_ERR_HEADER;
    }

    for (int y = 0; y < img->height; ++y) {
        if (!img->px[y]) {
            return PGM_ERR_ARGS;
        }
    }

    /* Luon mo "wb" cho ca P2 va P5 de nhat quan xuong dong tren Windows */
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        return PGM_ERR_OPEN;
    }

    const char *magic = binary ? "P5" : "P2";
    if (fprintf(fp, "%s\n%d %d\n%d\n", magic, img->width, img->height, img->maxval) < 0) {
        fclose(fp);
        return PGM_ERR_DATA;
    }

    if (binary) {
        for (int y = 0; y < img->height; ++y) {
            size_t wrote = fwrite(img->px[y], 1, (size_t)img->width, fp);
            if (wrote != (size_t)img->width) {
                fclose(fp);
                return PGM_ERR_DATA;
            }
        }
    } else {
        /*
         * Quyet dinh thiet ke #6 - Dinh dang xuat P2:
         * Xuong dong theo tung hang (height) de de doc va de so sanh ma tran
         * 3x2, 1xN, Nx1 khi cham bai; khong gioi han cot cung de giu nguyen
         * cau truc hang khi doc lai.
         */
        for (int y = 0; y < img->height; ++y) {
            for (int x = 0; x < img->width; ++x) {
                int val = (int)img->px[y][x];
                if (val > img->maxval) {
                    val = img->maxval; /* Kep an toan neu transform tao gia tri vuot maxval */
                }
                const char *sep = (x + 1 < img->width) ? " " : "\n";
                if (fprintf(fp, "%d%s", val, sep) < 0) {
                    fclose(fp);
                    return PGM_ERR_DATA;
                }
            }
        }
    }

    if (fclose(fp) != 0) {
        return PGM_ERR_DATA;
    }
    return PGM_OK;
}
