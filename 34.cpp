#include<stdio.h>

void sort(int x[], int n){
    int i, j, key;
    for(i=1; i<n; i++){
        key=x[i];
        j=i-1;
        while(j>=0 && x[j]>key){
            x[j+1]=x[j];
            j--;
        }
        x[j+1]=key;
    }
}

int main(){
    int x[10], i;

    for(i=0; i<10; i++){
        printf("Masukkan angka %d: ", i+1);
        scanf("%d", &x[i]);
    }

    sort(x, 10);

    printf("Data disortir: \n");
    for(i=0; i<10; i++){
        printf("%d, ", x[i]);
    }
}