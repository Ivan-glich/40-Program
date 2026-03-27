#include<stdio.h>

void sort(int x[]){
    int i, j, sortir;
    for(i=0; i<10-1; i++){
        for(j=0; j<10-i-1; j++){
            if(x[j]>x[j+1]){
                sortir=x[j];
                x[j]=x[j+1];
                x[j+1]=sortir;
            }
        }
    }
}

int main(){
    int x[10], i;

    for(i=0; i<10; i++){
        printf("Masukkan angka %d: ", i+1);
        scanf("%d", &x[i]);
    }

    sort(x);

    printf("Data disortir: \n");
    for(i=0; i<10; i++){
        printf("%d, ", x[i]);
    }
}