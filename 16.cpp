#include<stdio.h>
#include<string.h>
#include<ctype.h>

float biaya_asuransi(char jenis[50], float tanggungan, float luas){
    float biaya=0.035*tanggungan*luas;
    if(strcmp(jenis,"kedelai")==0 || strcmp(jenis,"kentang")==0 
    || strcmp(jenis,"bawang merah")==0 || strcmp(jenis,"cabai")==0){
        return 2*biaya;
    }else if(strcmp(jenis,"padi")==0 || strcmp(jenis,"singkong")==0
    || strcmp(jenis,"jagung")==0){
        return 1.5*biaya;
    }else{
        return biaya;
    }
}

void slip(char nama[50], char jenis[][50], float biaya[], int jumlah){
    float total=0;
    printf("\033[32m------- SLIP ASURANSI PERTANIAN -------\n\033[0m");
    printf("Nama Petani: %s\n", nama);
    printf("%-20s %-15s\n", "Jenis Ladang", "Biaya Asuransi");
    for(int i=0; i<jumlah; i++){
        jenis[i][0]=toupper(jenis[i][0]);
        for (int j = 1; jenis[i][j]!='\0'; j++){
        jenis[i][j]=tolower(jenis[i][j]);
        }
        printf("%-20s Rp %.2f\n", jenis[i], biaya[i]);
        total += biaya[i];
    }
    printf("-----------------------------------\n");
    printf("   TOTAL ASURANSI : \033[32mRp %.2f\n\033[0m", total);
    printf("-----------------------------------\n");
}

int main(){
    char nama[50], jenis[3][50];
    float tanggungan[3], luas[3], biaya[3];
    int jumlah, valid, kapital;

    printf("Masukkan nama petani: ");
    fgets(nama, sizeof(nama), stdin);
    nama[strcspn(nama, "\n")]='\0';
    kapital=1;
    for(int i=0; nama[i]; i++){
        if(kapital && isalpha(nama[i])){
            nama[i]=toupper(nama[i]);
            kapital=0;
        }else if(isspace(nama[i])){
            kapital=1;
        }else{
            nama[i]=tolower(nama[i]);
        }
    }

    do{
        valid=0; 
        printf("Masukkan jumlah ladang (max 3): ");
        if(scanf("%d", &jumlah) != 1){
            printf("\033[31mInput tidak valid! Silakan masukkan angka\n\033[0m");
            while(getchar() != '\n');
            continue;
        }
        if(jumlah <1){
            printf("\033[31mJumlah ladang harus >0!\n\033[0m");
        }else if(jumlah >3){
            printf("\033[31mMaksimum ladang dimiliki adalah 3!\n\033[0m");
        }else{
            valid=1;
        }
    }while(!valid);

    printf("\033[33mDaftar harga asuransi per jenis ladang:\n\033[0m");
    printf("1. 2x biaya: kedelai, kentang, bawang merah, cabai\n");
    printf("2. 1.5x biaya: padi, singkong, jagung\n");
    printf("3. 1x biaya: jenis tanaman lainnya\n");

    for(int i=0; i<jumlah; i++){
        while(getchar() != '\n');
        printf("Ladang ke-%d:\n", i+1);
        printf("Masukkan jenis tanaman: ");
        fgets(jenis[i], sizeof(jenis[i]), stdin);
        jenis[i][strcspn(jenis[i], "\n")]='\0';
        for(int j=0; jenis[i][j]; j++){
            jenis[i][j]=tolower(jenis[i][j]);
        }
        do{
            valid=0;
            printf("Masukkan biaya tanggungan ladang (RP): ");
            if(scanf("%f", &tanggungan[i]) !=1){
                printf("\033[31mInput tidak valid! Silakan masukkan angka\n\033[0m");
                while(getchar() != '\n');
                continue;
            }else if(tanggungan[i]<=0){
                printf("\033[31mBiaya tanggungan harus lebih dari 0!\n\033[0m");
            }else{
                valid=1;
            }
        }while(!valid);
        do{
            valid=0;
            printf("Masukkan luas ladang (dalam hektar): ");
            if(scanf("%f", &luas[i]) !=1){
                printf("\033[31mInput tidak valid! Silakan masukkan angka\n\033[0m");
                while(getchar() != '\n');
                continue;
            }else if(luas[i]<=0){
                printf("\033[31mLuas ladang harus lebih dari 0!\n\033[0m");
            }else{
                valid=1;
            }
        }while(!valid);

        biaya[i] = biaya_asuransi(jenis[i], tanggungan[i], luas[i]);
    }

    slip(nama, jenis, biaya, jumlah);
}