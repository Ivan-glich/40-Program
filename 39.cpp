#include <stdio.h>

typedef struct{
    char npm[10];
    char nama[50];
}mahasiswa;

int main(){
    mahasiswa m1 = {"530000001", "Kujan"}
    ,m2={"530000002", "Korlopan"}
    ,m3= {"530000003", "Tobarf"};
    FILE *fpw;

    fpw = fopen("mahasiswa.txt", "wb");

    fwrite(&m1, sizeof(mahasiswa), 1, fpw);
    fwrite(&m2, sizeof(mahasiswa), 1, fpw);
    fwrite(&m3, sizeof(mahasiswa), 1, fpw);
    fclose(fpw);
    
    FILE *fpr;
    
    fpr=fopen("mahasiswa.txt", "r");

    mahasiswa r1;
    mahasiswa r2;
    mahasiswa r3;

    fread(&r1, sizeof(mahasiswa), 1, fpr);
    fread(&r2, sizeof(mahasiswa), 1, fpr);
    fread(&r3, sizeof(mahasiswa), 1, fpr);

    printf("%s\t%s\n", r1.npm, r1.nama);
    printf("%s\t%s\n", r2.npm, r2.nama);
    printf("%s\t%s\n", r3.npm, r3.nama);
}
