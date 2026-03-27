#include<stdio.h>
#include<math.h>
int main(){
    float E = 3.5;
    float I = 1.0;
    float R = 17.3;
    float C = 5.0;
    float F = 0.05;
    float L = 0.01;
    float theta = 0.0; //cos(theta) = 1 ((Theta adalah 0))
    float phi = 3.14;

    float alpha;

    alpha = E * 1 * theta / sqrt(pow(R,2) + pow((2*phi * F * 1 - 1/2 * phi * F * C),2));
    printf("Hasil dari alpha adalah: %.2f", alpha);
    return 0;
}
