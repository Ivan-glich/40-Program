#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>

int main(){
    int secret, tebak, percobaan;
    char repeat[7];

    srand(time(0));

    printf("=========================\n");
    printf("  GAME TEBAK ANGKA 1-10\n");
    printf("=========================\n");

    do{
        percobaan = 0;
        secret = rand()%10+1;

        do{
        printf("Masukkan tebakan (1-10): ");
        if(scanf("%d", &tebak)!=1){
            printf("\033[1;31mERROR! Input harus berupa angka!\033[0m\n");
            while(getchar()!='\n');
            continue;
        }
        if(tebak < 1 || tebak > 10){
            printf("\033[1;31mAngka harus antara 1 - 10\033[0m\n");
            continue;
        }
        percobaan++;
        if(tebak < secret){
            printf("\033[38;5;178mTebakan terlalu kecil!\033[0m\n");
        } else if(tebak > secret){
            printf("\033[38;5;178mTebakan terlalu besar!\033[0m\n");
        } else{
            printf("\033[1;32mSelamat! tebakan anda benar dalam %d percobaan\033[0m\n", percobaan);
        }
    }while(tebak != secret);

        printf("\033[38;5;178mMain lagi? \033[0m");
        scanf("%s", repeat);
        for(int i = 0; repeat[i];i++){
            repeat[i] = tolower((unsigned char)repeat[i]);
        }
        printf("\n");

    } while(strcmp(repeat, "iya") == 0 || strcmp(repeat, "yes") == 0 || strcmp(repeat, "y") == 0 || strcmp(repeat, "ya") == 0);
    return 0;
}