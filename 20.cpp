#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main() {
    char input[100];
    char repeat[5];
    float harga, subtotal = 0, ppn, layanan, total;
    
    printf("==============================\n");
    printf(" PROGRAM HITUNG TOTAL TAGIHAN\n");
    printf("==============================\n");
    printf("Masukkan harga item satu per satu (ketik 0 untuk selesai)\n");
    printf("\n");

    do {
    int count = 1;
    subtotal = 0;
    while(1) {
        printf("Harga item (%d): Rp ", count);
        fgets(input, sizeof(input), stdin);

        if(sscanf(input, "%f", &harga) == 1) {
        if(harga == 0) {
            break;
        }   
        subtotal += harga;
        count++;
        } else {
            printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
        }
    }
    ppn = subtotal * 0.11;
    layanan = subtotal * 0.05;
    total = subtotal + ppn + layanan;
    printf("\n");
    printf("\033[1;32m");
    printf("========= Rincian Tagihan =========\n");
    printf("Subtotal           : Rp %.2f\n", subtotal);
    printf("PPN (11%%)          : Rp %.2f\n", ppn);
    printf("Biaya layanan (5%%) : Rp %.2f\n", layanan);
    printf("Total tagihan      : Rp %.2f\n", total);
    printf("\033[0m");
    printf("\033[0;33mMau hitung lagi? \033[0m");
    scanf(" %s", &repeat);
    while (getchar() != '\n');
    printf("\n");
    } while(strcmp(repeat, "y") == 0 || strcmp(repeat, "Y") == 0 || strcmp(repeat, "YES") == 0 || strcmp(repeat, "Yes") == 0
    || strcmp(repeat, "yes") == 0 || strcmp(repeat, "iya") == 0 || strcmp(repeat, "Iya") == 0 || strcmp(repeat, "IYA") == 0
    || strcmp(repeat, "Ya") == 0 || strcmp(repeat, "YA") == 0 || strcmp(repeat, "ya") == 0);
    printf("\033[1;31mYAUDAH! Terima kasih sudah menggunakan program ini :)!\033[0m\n");
    return 0;
}