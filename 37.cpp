#include<stdio.h>

int main(){
    int j,i,space;
    int tinggi = 5;

    for (int i = 1; i<=tinggi; i++){
        for(space=1;space<=tinggi-i;space++){
            printf(" ");
        }
        for(j=1;j<=(2*i-1);j++){
            printf("*");
        }
        printf("\n");
    }
    return 0;
}