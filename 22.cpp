#include<stdio.h>
#include<string.h>

int main() {
    int jam_kerja[7];
    float upah_per_jam, upah_harian[7], total_mingguan = 0;
    const char *hari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};
    char repeat[5];
    char input[10];
    int valid;

    printf("========================================\n");
    printf("  PROGRAM HITUNG UPAH MINGGUAN PEGAWAI  \n");
    printf("========================================\n");
    printf("Note: Ketik 0 saja untuk hari libur\n");

    do{
        valid = 0;
        while(!valid) {
        printf("Masukkan gaji per jam: Rp ");
        fgets(input, sizeof(input), stdin);
        if(sscanf(input, "%f", &upah_per_jam) == 1) {
    if (upah_per_jam >= 0) {
        valid = 1;
    } else {
        printf("\033[1;31mERROR! Angka tidak bisa minus\033[0m\n");
    }
    } else {
    printf("\033[1;31mERROR 404! Input tidak valid\033[0m\n");
        }
    }

    total_mingguan = 0;
    for(int i = 0; i < 7; i++) {
        do {
    valid = 0;
    while(!valid) {
        printf("Masukkan jam kerja hari %s: ", hari[i]);
        fgets(input, sizeof(input), stdin);
        if(sscanf(input, "%d", &jam_kerja[i]) == 1) {
            if (jam_kerja[i] < 0) {
                printf("\033[1;31mERROR! Angka tidak bisa minus\033[0m\n");
            } else if (jam_kerja[i] >24) {
                printf("\033[1;31mERROR! Jam kerja tidak boleh lebih dari 24 jam\033[0m\n");
            } else if(jam_kerja[i] >= 0) {
                valid = 1;
            }
        } else {
            printf("\033[1;31mERROR 404! Input tidak valid\033[0m\n");
        }
    }
} while(jam_kerja[i] < 0);
        upah_harian[i] = jam_kerja[i] * upah_per_jam;
        total_mingguan += upah_harian[i];
    }
    printf("\033[1;32m");
    printf("========= Rincian Gaji Mingguan =========\n");
    for(int i = 0; i < 7; i++) {
    printf("Gaji hari %s : Rp %.2f\n", hari[i], upah_harian[i]);
    } printf("Total gaji mingguan : Rp %.2f\n", total_mingguan);

    printf("\033[0m");
    printf("\033[0;33mMau hitung lagi? \033[0m");
    fgets(repeat, sizeof(repeat), stdin);
    printf("\n");
    repeat[strcspn(repeat, "\n")] = 0;
    } while (strcmp(repeat, "y") == 0 || strcmp(repeat, "Y") == 0 || strcmp(repeat, "YES") == 0 || strcmp(repeat, "Yes") == 0
    || strcmp(repeat, "yes") == 0 || strcmp(repeat, "iya") == 0 || strcmp(repeat, "Iya") == 0 || strcmp(repeat, "IYA") == 0
    || strcmp(repeat, "Ya") == 0 || strcmp(repeat, "YA") == 0 || strcmp(repeat, "ya") == 0);
    printf("\033[1;31mOKE! PROGRAM SELESAI!\033[0m\n");

    return 0;
}