#include<stdio.h>
#include<string.h>
#include<ctype.h>

int main(){
    int sks, semester, skripsi, tulisan, skpi, sertifikasi, dropout = 0;
    float ipk, ip, total = 0;
    int lulus = 1;
    int valid;
    char repeat[5];
    char input[10];

    printf("===============================================\n");
    printf("  PROGRAM PENENTUAN KELULUSAN MAHASISWA UNTAR\n");
    printf("===============================================\n");
    
    do{
        total = 0;
        lulus = 1;
        dropout = 0;
        do{
            valid = 1;
            printf("Masukkan SKS yang telah ditempuh: ");
            if(scanf("%d", &sks) != 1){
                printf("\033[31mInput tidak valid!\033[0m\n");
                while(getchar() != '\n');
                valid = 0;
            } else if(sks < 0){
                printf("\033[31mInput tidak bisa negatif!\033[0m\n");
                valid = 0;
            }
        } while(!valid);

        for(semester = 1; semester <= 16; semester++){
        do{
            valid = 1;
            printf("Masukkan IP semester %d: ", semester);
            if(scanf("%f", &ip) != 1){
                printf("\033[31mInput tidak valid!\033[0m\n");
                while(getchar() != '\n');
                valid = 0;
            } else if(ip < 0 || ip > 4){
                printf("\033[31mInput harus antara 0.00 - 4.00!\033[0m\n");
                valid = 0;
            }
        } while(!valid);
        total += ip;
        ipk = total/semester;
        if(ipk>=2.40 && semester>=8){
            break;
        }
    }
    if(ipk<2.40 && semester>16){
        printf("\033[31mBatas semester tercapai, IPK masih di bawah 2.4, anda di DROP OUT!\033[0m\n");
        dropout = 1;
    }

if(!dropout){
    do{
        valid = 1;
        printf("Apakah sudah lulus skripsi? ");
        scanf("%9s",input);
        for (int i = 0; input[i]; i++) {
            input[i] = tolower((unsigned char) input[i]);
        }
        if(strcmp(input,"sudah")==0){
            skripsi = 1;
        } else if(strcmp(input, "belum")==0){
            skripsi = 0;
        } else{
            printf("\033[31mInput tidak valid! Harus 'sudah' atau 'belum'.\033[0m\n");
            valid = 0;
        }
    } while(!valid);

    do{
        valid = 1;
        printf("Apakah sudah memiliki tulisan ilmiah? ");
        scanf("%9s",input);
        for (int i = 0; input[i]; i++) {
            input[i] = tolower((unsigned char) input[i]);
        }
        if(strcmp(input,"sudah")==0){
            tulisan = 1;
        } else if(strcmp(input, "belum")==0){
            tulisan = 0;
        } else{
            printf("\033[31mInput tidak valid! Harus 'sudah' atau 'belum'.\033[0m\n");
            valid = 0;
        }
    } while(!valid);

    do{
        valid = 1;
        printf("Apakah sudah memiliki sertifikasi? ");
        scanf("%9s",input);
        for (int i = 0; input[i]; i++) {
            input[i] = tolower((unsigned char) input[i]);
        }
        if(strcmp(input,"sudah")==0){
            sertifikasi = 1;
        } else if(strcmp(input, "belum")==0){
            sertifikasi = 0;
        } else{
            printf("\033[31mInput tidak valid! Harus 'sudah' atau 'belum'.\033[0m\n");
            valid = 0;
        }
    } while(!valid);

    do{
        valid = 1;
        printf("Masukkan jumlah poin SKPI: ");
        if(scanf("%d", &skpi) != 1){
                printf("\033[31mInput tidak valid!\033[0m\n");
                while(getchar() != '\n');
                valid = 0;
            } else if(skpi < 0){
                printf("\033[31mInput tidak bisa negatif!\033[0m\n");
                valid = 0;
            }
    }while(!valid);

    if (sks < 144) {
        printf("\033[31m- Tidak lulus: SKS kurang dari 144\033[0m\n");
        lulus = 0;
    } if (skripsi == 0) {
        printf("\033[31m- Tidak lulus: Belum lulus skripsi\033[0m\n");
        lulus = 0;
    } if (tulisan == 0) {
        printf("\033[31m- Tidak lulus: Belum memiliki tulisan ilmiah\033[0m\n");
        lulus = 0;
    } if (skpi < 150) {
        printf("\033[31m- Tidak lulus: Poin SKPI kurang dari 150\033[0m\n");
        lulus = 0;
    } if (sertifikasi == 0) {
        printf("\033[31m- Tidak lulus: Belum memiliki sertifikasi\033[0m\n");
        lulus = 0;
    }

    if (lulus) {
        printf("\033[32mSelamat! Mahasiswa dinyatakan LULUS!\033[0m\n");
        printf("\033[32mDengan IPK diraih: %.2f\033[0m\n",ipk);
    } else {
        printf("\033[31mMahasiswa dinyatakan TIDAK LULUS!\033[0m\n");
    }
}

    printf("\033[0;33mMau ulangi program? \033[0m");
    scanf("%4s", repeat);
    for (int i = 0; repeat[i]; i++) {
    repeat[i] = tolower((unsigned char) repeat[i]);
    }
    printf("\n");

    } while(strcmp(repeat, "yes") == 0 || strcmp(repeat, "y") == 0 || strcmp(repeat, "iya") == 0 || strcmp(repeat, "ya") == 0
    || strcmp(repeat, "mau") == 0 || strcmp(repeat, "boleh") == 0);
    printf("\033[1;31mOKE! PROGRAM SELESAI!\033[0m\n");
    return 0;
}