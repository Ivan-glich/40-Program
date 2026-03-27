// kelompok:
// 1. Ivan (825250051)
// 2. Rico (825250049)
// 3. Steven (825250052)
// 4. Wira Guijaya (825250048)

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<ctype.h>
#include<string.h>

int main(){
    char repeat[7];
    int skor = 0, salah = 0, a, b, jawaban, hasil, max;
    int valid;
    char op;
    srand(time(0));

    printf("==============================\n");
    printf("  Game matematika sederhana\n");
    printf("==============================\n");

    do{
        skor = 0;
        salah = 0;
        for (int soal = 1; soal <= 100; soal++){
            if(soal <=3){
                max = 10;
            }else if(soal <=6){
                max = 30;
            }else if(soal<=9){
                max = 60;
            } else{
                max = 100;
            }

        int randomop=rand()%4;
        if(randomop==0) op='+';
        else if(randomop==1) op='-';
        else if(randomop==2) op='*';
        else op='/';

        if(op=='/'){
            do{
                b=rand()%max + 1;
                int bagi=rand()%(max/b)+1;
                a=bagi*b;
            }while(a==b);
        }else{
            a = rand()%max + 1;
            b = rand()%max + 1;
        }

        switch(op){
            case '+':
                hasil = a + b;
                break;
            case '-':
                hasil = a - b;
                break;
            case '*':
                hasil = a * b;
                break;
            case '/':
                hasil = a / b;
                break;
        }

        if(soal==10){
            printf("\033[0;33mWARNING! MENUJU ENDLESS MODE\033[0m\n");
        }else if(soal>100){
            printf("\033[0;34mSELAMAT ANDA TERLALU JENIUS! IQ = 999\033[0m\n");
            break;
        }

       valid = 0;
       while (valid == 0) {
            printf("%d. %d %c %d = ", soal, a, op, b);
            if (scanf("%d", &jawaban) != 1) {
                printf("\033[0;31mInput tidak valid! Masukkan angka!\033[0m\n");
                while (getchar() != '\n');
    } else {
        valid = 1;
    }
}


        if(jawaban == hasil){
            if(soal<=3){
                skor += 5;
            }else if(soal<=6){
                skor += 10;
            }else if(soal<=9){
                skor += 15;
            }else{
                skor += 20;
            }
            printf("\033[0;32mBENAR! Skor anda saat ini: %d\033[0m\n", skor);
        } else{
            salah++;
            printf("\033[0;31mSALAH! Jawaban benar: %d. \nSisa nyawa: %d\033[0m\n", hasil, 3 - salah);
            if(salah == 3){
                printf("\033[0;31mGame Over! nyawa habis.\n\033[0m");
                printf("\033[0;32mSkor akhir anda: %d\033[0m\n", skor);
                break;
            }
        }
    }

        printf("\033[0;33mApakah anda ingin bermain lagi? \033[0m");
        scanf(" %6s", repeat);
        while (getchar() != '\n');
        for (int i=0; repeat[i];i++){
            repeat[i] = tolower(repeat[i]);
        }
        printf("\n");

    } while(strcmp(repeat, "ya") == 0 || strcmp(repeat, "y") == 0 || strcmp(repeat, "iya") == 0
    || strcmp(repeat, "yes") == 0 || strcmp(repeat, "yeah") == 0);
    printf("\033[0;32mTerima kasih sudah bermain!\033[0m\n");
    return 0;
}
