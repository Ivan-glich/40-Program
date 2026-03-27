#include<stdio.h>

int main(){
    int i, j, n=1;

    for(i=1; i<=4; i++){
        if(i%2==1){
            for(j=1; j<=5; j++){
                printf("%2d ", n);
                n++;
            }
        }else{
            int temp = n+4;
            for(j=0; j<5; j++){
                printf("%2d ", temp-j);
                n++;
            }
        }
        printf("\n");
    }
}