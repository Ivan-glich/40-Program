#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    float harga_beli, biaya_transport, pajak_pph, biaya_sewa, total_biaya, margin_keuntungan, harga_jual;
    char repeat[5];
    char input[50];
    int valid;

    printf("=====================================\n");
    printf(" PROGRAM HITUNG HARGA JUAL BARANG\n");
    printf("=====================================\n");

    do{
    valid = 0;
    while(!valid) {
        printf("Masukkan harga beli barang : Rp ");
        fgets(input, sizeof(input), stdin);
        if(sscanf(input, "%f", &harga_beli) == 1 ){
        if(harga_beli < 0) {
            printf("\033[1;31mERROR! Harap masukkan angka yang lebih besar dari 0\033[0m\n");
        } else {
            valid = 1;
        }
        } else {
            printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
        }
    }

    biaya_transport = 0.15 * harga_beli;
    pajak_pph = 0.10 * harga_beli;
    biaya_sewa = 0.20 * harga_beli;
    total_biaya = harga_beli + biaya_transport + pajak_pph + biaya_sewa;
    margin_keuntungan = 0.10 * total_biaya;
    harga_jual = total_biaya + margin_keuntungan;

    printf("Biaya transport (15%%)      : Rp %.2f\n", biaya_transport);
    printf("Pajak PPh (10%%)            : Rp %.2f\n", pajak_pph);
    printf("Biaya sewa toko (20%%)      : Rp %.2f\n", biaya_sewa);
    printf("Total biaya barang         : Rp %.2f\n", total_biaya);
    printf("Margin keuntungan (10%%)    : Rp %.2f\n", margin_keuntungan);
    printf("\033[0;32mHarga jual barang          : Rp %.2f\033[0m\n", harga_jual);

    printf("\033[0;33mMau hitung lagi? \033[0m");
    fgets(repeat, sizeof(repeat), stdin);
    repeat[strcspn(repeat, "\n")] = 0;
    printf("\n");

    } while(strcmp(repeat, "y") == 0 || strcmp(repeat, "Y") == 0 || strcmp(repeat, "YES") == 0 || strcmp(repeat, "Yes") == 0
    || strcmp(repeat, "yes") == 0 || strcmp(repeat, "iya") == 0 || strcmp(repeat, "Iya") == 0 || strcmp(repeat, "IYA") == 0
    || strcmp(repeat, "Ya") == 0 || strcmp(repeat, "YA") == 0 || strcmp(repeat, "ya") == 0);
    printf("\033[1;31mOKE KALAU GAKMAU! Terima kasih sudah menggunakan program ini :)!\033[0m\n");
    return 0;
}