#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    float panjang, tinggi, luas;
    float biaya_pasir, biaya_semen, biaya_batubata;
    float biaya_tukang, total_biaya;
    char repeat[5];
    char input[10];
    int valid;

    printf("========================================\n");
    printf("  PROGRAM HITUNG BIAYA MEMBANGUN TEMBOK  \n");
    printf("========================================\n");

do{
    do {
        valid = 0;
        while(!valid) {
            printf("Masukkan panjang tembok (meter): ");
            fgets(input, sizeof(input), stdin);
            if(sscanf(input, "%f", &panjang) == 1) {
                if (panjang > 0) {
                    valid = 1;
                } else {
                    printf("\033[1;31mERROR! Angka harus diatas nol\033[0m\n");
                }
            } else {
                printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
            }
        }
    } while(panjang <= 0);
    do{
        valid = 0;
        while(!valid) {
            printf("Masukkan tinggi tembok (meter): ");
            fgets(input, sizeof(input), stdin);
            if(sscanf(input, "%f", &tinggi) == 1) {
                if (tinggi > 0) {
                    valid = 1;
                } else {
                    printf("\033[1;31mERROR! Angka harus diatas nol\033[0m\n");
                }
            } else {
                printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
            }
        }
    } while(tinggi <= 0);
    luas = panjang * tinggi;

    do{
        valid = 0;
        while(!valid) {
            printf("Masukkan biaya pasir per m^2: Rp ");
            fgets(input, sizeof(input), stdin);
            if(sscanf(input, "%f", &biaya_pasir) == 1) {
                if (biaya_pasir >= 0) {
                    valid = 1;
                } else {
                    printf("\033[1;31mERROR! Angka tidak bisa minus\033[0m\n");
                }
            } else {
                printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
            }
        }
    } while(biaya_pasir < 0);

    do{
        valid = 0;
        while(!valid) {
            printf("Masukkan biaya semen per m^2: Rp ");
            fgets(input, sizeof(input), stdin);
            if(sscanf(input, "%f", &biaya_semen) == 1) {
                if (biaya_semen >= 0) {
                    valid = 1;
                } else {
                    printf("\033[1;31mERROR! Angka tidak bisa minus\033[0m\n");
                }
            } else {
                printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
            }
        }
    } while(biaya_semen < 0);

    do{
        valid = 0;
        while(!valid) {
            printf("Masukkan biaya batubata per m^2: Rp ");
            fgets(input, sizeof(input), stdin);
            if(sscanf(input, "%f", &biaya_batubata) == 1) {
                if (biaya_batubata >= 0) {
                    valid = 1;
                } else {
                    printf("\033[1;31mERROR! Angka tidak bisa minus\033[0m\n");
                }
            } else {
                printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
            }
        }
    } while(biaya_batubata < 0);

    do{
        valid = 0;
        while(!valid) {
            printf("Masukkan biaya tukang per m^2: Rp ");
            fgets(input, sizeof(input), stdin);
            if(sscanf(input, "%f", &biaya_tukang) == 1) {
                if (biaya_tukang >= 0) {
                    valid = 1;
                } else {
                    printf("\033[1;31mERROR! Angka tidak bisa minus\033[0m\n");
                }
            } else {
                printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
            }
        }
    } while(biaya_tukang < 0);
    total_biaya = luas * (biaya_pasir + biaya_semen + biaya_batubata + biaya_tukang);

    printf("\033[1;32m");
    printf("========= Rincian Biaya Membangun Tembok =========\n");
    printf("Luas tembok          : %.2f m^2\n", luas);
    printf("Total biaya         : Rp %.2f\n", total_biaya);
    printf("\033[0m");

    printf("\033[0;33mMau hitung lagi? \033[0m");
    fgets(repeat, sizeof(repeat), stdin);
    repeat[strcspn(repeat, "\n")] = 0;
    printf("\n");

    } while(strcmp(repeat, "y") == 0 || strcmp(repeat, "Y") == 0 || strcmp(repeat, "YES") == 0 || strcmp(repeat, "Yes") == 0
    || strcmp(repeat, "yes") == 0 || strcmp(repeat, "iya") == 0 || strcmp(repeat, "Iya") == 0 || strcmp(repeat, "IYA") == 0
    || strcmp(repeat, "Ya") == 0 || strcmp(repeat, "YA") == 0 || strcmp(repeat, "ya") == 0);
    printf("\033[1;31mOKE! PROGRAM SELESAI!\033[0m\n");

return 0;
}