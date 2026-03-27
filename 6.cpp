#include<stdio.h>
#include<windows.h>
#include<string.h>
#include<ctype.h>

int main(){
    int count;
    char repeat[7];

    printf("=====================\n");
    printf("   COUNTDOWN TIMER\n");
    printf("=====================\n");

    do{
        while(1){
            printf("Masukkan angka: ");
            if(scanf("%d", &count)!=1){
                printf("\033[1;31mERROR! Input harus berupa angka!\033[0m\n");
                while(getchar()!='\n');
            }else if(count<1){
                printf("\033[1;31mERROR! Input harus lebih besar dari 0!\033[0m\n");
                while(getchar()!='\n');
            }else{
                while(getchar()!='\n');
                break;
            }
        }
            for(int i= count; i>=1;i--){
                printf("%d\n", i);
                Sleep(1000);
            }
        printf("\033[1;31mWaktu habis!\033[0m\n");
        
        printf("\033[38;5;178mCountdown lagi? \033[0m");
        scanf("%s", repeat);
        for(int i = 0; repeat[i];i++){
            repeat[i] = tolower((unsigned char)repeat[i]);
        }
        printf("\n");

    } while(strcmp(repeat,"iya") == 0 || strcmp(repeat,"yes") == 0 || strcmp(repeat,"yeah") == 0 || strcmp(repeat,"y") == 0);
    return 0;
}