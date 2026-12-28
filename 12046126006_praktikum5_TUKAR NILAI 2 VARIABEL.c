/*
 * program    : SISTEM NILAI VARIABEL
 * nama       : RAFI ZAINI ARRASYID
 * nim        : 12046126006
 * kelas      : SISTEM INFORMASI TK 1 26-A
 */

#include <stdio.h>

void tukar(int *a, int *b);

int main() {
    int angka_a, angka_b;

    printf("=== PROGRAM TUKAR NILAI ===\n");
    printf("Masukkan angka A : ");
    scanf("%d", &angka_a);
    printf("Masukkan angka B : ");
    scanf("%d", &angka_b);

    printf("\nSebelum tukar: A = %d, B = %d\n", angka_a, angka_b);

    
    tukar(&angka_a, &angka_b);

    printf("Setelah tukar : A = %d, B = %d\n", angka_a, angka_b);
    return 0;
}

void tukar(int *a, int *b) {
    int temp;
    temp = *a;    
    *a = *b;     
    *b = temp;   
}
