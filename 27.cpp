#include<stdio.h>

int main(){
    int n=8, a=1, b=1, c, i;

    printf("%d %d", a, b);
    for(i=1; i<=6; i++){
        c=a+b;
        printf(" %d", c);
        a=b;
        b=c;
    }
}