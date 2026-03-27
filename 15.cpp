#include<stdio.h>

int main(){
    int valid, pin, setuju, kesempatan, input;

    printf("PENDAFTARAN PIN ATM\n");
    do{
        valid=0;
        printf("Masukkan pin (4 digit): ");
        if(scanf("%d", &pin)!=1){
            while(getchar()!='\n');
            printf("\033[31mInput harus berupa angka!\n\033[0m");
            continue;
        }else if(pin<1000 || pin>9999){
            while(getchar()!='\n');
            printf("\033[31mPin harus 4 digit!\n\033[0m");
            continue;
        }else{
            printf("Apakah anda yakin dengan pin %d? (1: Ya, 0: Tidak): ", pin);
            if(scanf("%d", &setuju)!=1){
                while(getchar()!='\n');
                printf("\033[31mInput harus berupa angka!\n\033[0m");
                continue;
            }else if(setuju!=0 && setuju!=1){
                while(getchar()!='\n');
                printf("\033[31mInput tidak valid! Harap masukkan 1 atau 0.\n\033[0m");
                continue;
            }else if(setuju==1){
                valid=1;
            }else{
                valid=0;
            }
        }
    }while(!valid);
    printf("\033[32mPin berhasil disimpan!\n\033[0m", pin);
    for(kesempatan=3; kesempatan>0; kesempatan--){
        printf("Masukkan pin untuk login: ");
        if(scanf("%d", &input)!=1){
            while(getchar()!='\n');
            printf("\033[31mInput harus berupa angka!\n\033[0m");
            continue;
        }else if(input!=pin){
            if(kesempatan!=1){
                printf("\033[31mPin salah! Coba lagi.\n\033[0m");
            }else{
                printf("\033[31mKartu Anda Diblokir!\n\033[0m");
            }
        }else{
            printf("\033[32mPin benar! aktivasi kartu berhasil!\n\033[0m");
            break;
        }
    }
}