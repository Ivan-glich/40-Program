#include<stdio.h>

int main(){
    int i, j, n1 = 7, n2 = 10, sls1 = 8, diff = 4, sls2 = 8;

    for(i=5; i>=1; i--){
        for(j=1; j<=i; j++){
            printf("*");
        }
        printf("%d %d\n", n1, n2);
        n1 += sls1;
        sls1 += diff;
        diff--;
        n2 += sls2;
        sls2 -= 2;   
    }
}