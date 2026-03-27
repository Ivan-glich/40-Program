#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main() {
    int rahasia, tebak, kesempatan = 0;
    int valid;
    char repeat[7];

    srand(time(0));

    printf("=======================\n");
    printf("   Tebak angka 1-10\n");
    printf("=======================\n");
    do{
    rahasia = rand() % 10 + 1;
    kesempatan = 0;

    do{
        printf("Masukkan tebakan Anda (1-10): ");
        valid = scanf("%d", &tebak);
        while(getchar() != '\n');
        if (valid != 1) {
            printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
            continue;
        }
        kesempatan++;

        if(tebak < 1 || tebak > 100) {
            printf("\033[1;31mERROR 404! Harap masukkan angka antara 1-100\033[0m\n");
        } else if(tebak < rahasia) {
            printf("\033[1;33mTebakan Anda terlalu kecil!\033[0m\n");
        } else if(tebak > rahasia) {
            printf("\033[1;33mTebakan Anda terlalu besar!\033[0m\n");
        } else {
            printf("\033[1;32mSelamat! Tebakan Anda benar dalam %d kesempatan.\033[0m\n", kesempatan);
        }
    }while(tebak != rahasia);
    printf("\033[0;33mMau main lagi? \033[0m");
    scanf(" %s", repeat);
    while (getchar() != '\n');
    printf("\n");
    } while(strcmp(repeat, "y") == 0 || strcmp(repeat, "Y") == 0 || strcmp(repeat, "YES") == 0 || strcmp(repeat, "Yes") == 0
    || strcmp(repeat, "yes") == 0 || strcmp(repeat, "yess") == 0 || strcmp(repeat, "yeah") == 0 || strcmp(repeat, "iya") == 0
    || strcmp(repeat, "IYA") == 0 || strcmp(repeat, "Iya") == 0);
    printf("\033[1;31mYAUDAH! Terima kasih sudah bermain :)!\033[0m\n");
    return 0;
}
