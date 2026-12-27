# PGM Image Processor

Chuong trinh C doc anh xam PGM (P2, P5), bien doi va ghi ra file moi.

## Bien dich

    make                 (Windows + MinGW: mingw32-make)

Hoac:

    gcc -Wall -Wextra -std=c11 -g main.c memory.c rotate.c io.c transform.c -o pgm

## Chay

    ./pgm <anh_vao> <anh_ra> <lenh> [gia_tri] [--ascii]     (Windows: .\pgm.exe)

| Lenh | Y nghia |
|---|---|
| --invert | Dao mau |
| --flip-h, --flip-v | Lat trai/phai, tren/duoi |
| --rotate-cw, --rotate-ccw | Xoay 90 do |
| --brightness N | N tu -255 den 255 |
| --contrast C | C tu 0 den 10 |

Mac dinh ghi P5; them --ascii de ghi P2. Moi lan chay mot lenh.

## Cau truc

| File | Noi dung | Nguoi lam |
|---|---|---|
| pgm.h | Khai bao chung | Ca nhom |
| memory.c, rotate.c | Cap phat, giai phong, xoay | Duong Thuy Trang |
| transform.c | Dao mau, lat, do sang, tuong phan | Hua Uyen Phuong |
| io.c | Doc, ghi PGM | Tran Tuan Anh |
| main.c, Makefile, README.md | Dong lenh, xu ly loi | Doan Anh Duc |

## Kiem thu loi

| Thu | Mong doi |
|---|---|
| Thieu tham so | In cach dung |
| Lenh la | Bao lenh khong hop le |
| --brightness abc hoac 999 | Bao gia tri khong hop le |
| File khong ton tai hoac hong | Bao khong doc duoc |
| Thu muc ra khong ton tai | Bao khong luu duoc |

## Gioi han

- maxval toi da 255, moi chieu toi da 10000.
- Dao mau dung maxval - gia tri (bang 255 - gia tri khi maxval = 255).
- Tuong phan: moi = c * (cu - 128) + 128; do sang: cong them N. Ket qua ep ve 0..maxval.
