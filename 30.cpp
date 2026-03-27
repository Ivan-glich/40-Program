#include<stdio.h>

int main(){
    int i, j;

    for(i=1; i<=3; i++){
        for(j=1; j<i; j++){
            printf(" ");
        }
        for(j=0; j<2*(4-i)-1; j++){
            printf("*");
        }
        printf("\n");
    }

    for(i=2; i>0; i--){
        for(j=1; j<i; j++){
            printf(" ");
        }
        for(j=0; j<2*(4-i)-1; j++){
            printf("*");
        }
        printf("\n");
    }
}