#include<stdio.h>
#include<string.h>
#include<ctype.h>

int main(){
    char nama[5][50], tonumber[10];
    int stok[5]={0}, menu, pilih, jumlah, i, valid, altstok;

    printf("--- Instalasi nama barang ---\n");
    for(i=0; i<5; i++){
        printf("Masukkan nama barang di rak %d: ", i+1);
        fgets(nama[i], sizeof(nama[i]), stdin);
        nama[i][strcspn(nama[i],"\n")]='\0';
    }

    printf("\033[33m--- Menu gudang ---\033[0m\n");
        printf("1. Tambah stok\n");
        printf("2. Kurangi stok\n");
        printf("3. Lihat stok\n");
        printf("4. Akhiri program\n");
    do{
        do{
            valid=0;
            printf("Pilih menu (1-4): ");
            if(scanf("%d", &menu)!=1){
                printf("\033[31mInput tidak valid! Masukkan angka 1-4!\033[0m\n");
                while(getchar()!='\n');
            }else if(menu<1 || menu>4){
                printf("\033[31mPilihan menu tidak valid! Masukkan angka 1-4!\033[0m\n");
            }else{
                valid=1;
            }
        }while(!valid);

        switch(menu){
            case 1:
            do{
                valid=0;
                printf("Masukkan nomor rak (1-5): ");
                if(scanf("%d", &pilih)!=1){
                    printf("\033[31mInput tidak valid! Masukkan angka 1-5!\033[0m\n");
                    while(getchar()!='\n');
                    continue;
                }else if(pilih<1 || pilih>5){
                    printf("\033[31mPilihan rak tidak valid! Masukkan angka 1-5!\033[0m\n");
                }else{
                    valid=1;
                }
            }while(!valid);
            do{
                valid=0;
                printf("Masukkan total tambahan stok %s: ", nama[pilih-1]);
                if(scanf("%d", &jumlah)!=1){
                    printf("\033[31mInput tidak valid! Masukkan bilangan positif!\033[0m\n");
                    while(getchar()!='\n');
                    continue;
                }else if(jumlah<0){
                    printf("\033[31mHarap masukkan bilangan positif!\033[0m\n");
                }else{
                    stok[pilih-1]+=jumlah;
                    printf("\033[32mStok berhasil ditambahkan!\033[0m\n");
                    printf("\033[32mTotal stok %s: %d\033[0m\n", nama[pilih-1], stok[pilih-1]);
                    valid=1;
                }
            }while(!valid);
            break;
        
            case 2:
            do{
                valid=0;
                printf("Masukkan nomor rak (1-5): ");
                if(scanf("%d", &pilih)!=1){
                    printf("\033[31mInput tidak valid! Masukkan angka 1-5!\033[0m\n");
                    while(getchar()!='\n');
                    continue;
                }else if(pilih<1 || pilih>5){
                    printf("\033[31mPilihan rak tidak valid! Masukkan angka 1-5!\033[0m\n");
                }else{
                    valid=1;
                }
            }while(!valid);
            do{
                valid=0;
                printf("Masukkan total pengurangan stok %s: ", nama[pilih-1]);
                if(scanf("%d", &jumlah)!=1){
                    printf("\033[31mInput tidak valid! Masukkan bilangan positif!\033[0m\n");
                    while(getchar()!='\n');
                    continue;
                }else if(jumlah<0){
                    printf("\033[31mHarap masukkan bilangan positif!\033[0m\n");
                }else if(jumlah>stok[pilih-1]){
                    printf("\033[31mTidak dapat dikurangi dengan %d, stok tersisa: %d\033[0m\n", jumlah, stok[pilih-1]);
                }else{
                    stok[pilih-1]-=jumlah;
                    printf("\033[32mStok berhasil dikurangi!\033[0m\n");
                    printf("\033[32mTotal stok %s: %d\033[0m\n", nama[pilih-1], stok[pilih-1]);
                    valid=1;
                }
            }while(!valid);
            break;

            case 3:
            printf("\033[32m=== Laporan stok gudang ===\033[0m\n");
            for(i=0; i<5; i++){
                printf("%d. %-10s : ", i+1, nama[i]);
                for(int j=0; j<stok[i]; j++){
                    printf("-");
                }
                printf("\n");
            }
            printf("\033[33mTampilkan dalam bentuk angka? \033[0m");
            scanf("%s", tonumber);
            for(i=0; tonumber[i]; i++){
                tonumber[i]=tolower(tonumber[i]);
            }
            if(strcmp(tonumber, "yes")==0 || strcmp(tonumber, "iya")==0 || strcmp(tonumber, "y")==0 || strcmp(tonumber, "ya")==0
            || strcmp(tonumber, "yeah")==0){
                printf("\033[32m=== Laporan stok gudang ===\033[0m\n");
                for(i=0; i<5; i++){
                    printf("%d. %-10s : %d\n", i+1, nama[i], stok[i]);
                }
            }
            break;

            case 4:
            printf("\033[31mProgram selesai!\033[0m\n");
            break;
        }
    }while(menu!=4);
}