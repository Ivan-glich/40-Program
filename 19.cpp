#include<stdio.h>
#include<string.h>
int main() {
    char pilihan[10];
    char repeat[5];
    float celsius, fahrenheit;
    int valid;

    printf("============================================\n");
    printf(" Program konversi suhu Celcius & Fahrenheit\n");
    printf("============================================\n");

    while(1){
    printf("Pilih konversi (Celcius/Fahrenheit): ");
    scanf("%s", pilihan);

    if(strcmp(pilihan, "Celcius") == 0 || strcmp(pilihan, "celcius") == 0 || strcmp(pilihan, "CELCIUS") == 0 
        || strcmp(pilihan, "C") == 0 || strcmp(pilihan, "c") == 0){
    
    do{
        printf("Masukkan suhu (Celcius): ");
        valid = scanf("%f", &celsius);
        while (getchar() != '\n');
        if(valid != 1) {
            printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
        }
    } while(valid != 1);
        fahrenheit = (celsius * 9/5) + 32; 
        printf("\033[1;32mHasil konversi: %.2f%FF\033[0m\n", fahrenheit, 248);
    }
    
    else if(strcmp(pilihan, "Fahrenheit") == 0 || strcmp(pilihan, "fahrenheit") == 0 || strcmp(pilihan, "FAHRENHEIT") == 0
        || strcmp(pilihan, "F") == 0 || strcmp(pilihan, "f") == 0){
        
    do{
        printf("Masukkan suhu (Fahrenheit): ");
        valid = scanf("%f", &fahrenheit);
        while (getchar() != '\n');
        if(valid != 1) {
            printf("\033[1;31mERROR 404! Harap masukkan angka\033[0m\n");
        }
    } while (valid != 1);
        celsius = (fahrenheit - 32) * 5/9;
        printf("\033[1;32mHasil konversi: %.2f%CC\033[0m\n", celsius, 248);
    } else {
        printf("\033[1;31mPilihan tidak valid! Harap masukkan 'Celcius' atau 'Fahrenheit'\033[0m\n");
        continue;
    }

    printf("\033[0;33mApakah Anda ingin mengulangi? \033[0m");
    scanf(" %s", &repeat);

    if(!(strcmp(repeat, "y") == 0 || strcmp(repeat, "Y") == 0 || strcmp(repeat, "YES") == 0 || strcmp(repeat, "Yes") == 0
    || strcmp(repeat, "yes") == 0 || strcmp(repeat, "iya") == 0 || strcmp(repeat, "Iya") == 0 || strcmp(repeat, "IYA") == 0
    || strcmp(repeat, "Ya") == 0 || strcmp(repeat, "YA") == 0 || strcmp(repeat, "ya") == 0)){
    printf("\033[1;31mGAK MAU TINGGAL TUTUP AJA!\033[0m\n");
    break;
        }
    }
return 0;
}