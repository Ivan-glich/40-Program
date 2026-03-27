#include<stdio.h>

int main(){
    int x, y, ulang;

    printf("Masukkan x: ");
    scanf("%d", &x);
    printf("Masukkan y: ");
    scanf("%d", &y);
    
    ulang=x;
    while(ulang!=0){
        printf("%d ", y);
        y += x;
        ulang--;
    }
}