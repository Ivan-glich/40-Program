#include <stdio.h>

int main() {
    int arr[5];
    int i, max;
    FILE *fp;
    int fileMax;
    int scanResult;

    printf("Masukkan 5 bilangan integer:\n");

    for (i = 0; i < 5; i++) {
        printf("Bilangan ke-%d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    printf("\nAngka yang dimasukkan: ");
    for (i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }

    max = arr[0];
    for (i = 1; i < 5; i++) {
        if (arr[i] > max)
            max = arr[i];
    }

    printf("\nNilai maksimal: %d\n", max);

    fp = fopen("MaxValue.txt", "r");

    fileMax = -999999999;

    fp = fopen("MaxValue.txt", "r");
    if (fp == NULL) {
    printf("File MaxValue.txt tidak ditemukan. Akan membuat file baru.\n");
    } else {
        if (fscanf(fp, "%d", &fileMax) != 1) {
            printf("Isi file tidak valid. Menganggap nilai awal sangat kecil.\n");
            fileMax = -999999999; 
        }
        fclose(fp);
    }

    if (max > fileMax) {
        fp = fopen("MaxValue.txt", "w");
        if (fp == NULL) {
            printf("Gagal membuka file untuk menulis.\n");
            return 1;
        }

        fprintf(fp, "%d", max);
        fclose(fp);

        printf("Nilai file diperbarui menjadi: %d\n", max);
    } else {
        printf("Nilai file TIDAK diubah. (FileMax = %d)\n", fileMax);
    }
}