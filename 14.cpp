#include<stdio.h>

int main(){
    int n;
    char c1, c2, c3;

    printf("Masukkan n: ");
    scanf("%d", &n);
    printf("Masukkan karakter 1: ");
    scanf(" %c", &c1);
    printf("Masukkan karakter 2: ");
    scanf(" %c", &c2);
    printf("Masukkan karakter 3: ");
    scanf(" %c", &c3);

    for(int i=1; i<=n; i++){
        for(int j=1; j<=n; j++){
            if(i==1 || i==n){
                printf("%c ", c1);
            } else if(j==1 || j==n){
                printf("%c ", c2);
            } else {
                printf("%c ", c3);
            }
        }
        printf("\n");
    }
}