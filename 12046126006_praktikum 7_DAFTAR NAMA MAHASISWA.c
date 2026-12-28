/*
 *Program   : SISTEM DAFTAR NAMA MAHASISWA
 * Nama     : Rafi zaini arrasyid
 * NIM      : 12046126006
 * Deskripsi:switc-case (char) + nested if untuk denda
 */


#include <stdio.h>
#include <string.h>

int main() {
    char nama[5][50];
    char temp[50];
    int i, j;

    printf("=== DAFTAR NAMA MAHASISWA + SORTING ===\n");
    printf("Masukkan 5 nama lengkap mahasiswa:\n");
    for (i = 0; i < 5; i++) {
        printf("Nama ke-%d: ", i + 1);
        fgets(nama[i], 50, stdin);
        nama[i][strcspn(nama[i], "\n")] = '\0';
    }

    printf("\nSebelum diurutkan:\n");
    for (i = 0; i < 5; i++) {
        printf("  %d. %s\n", i + 1, nama[i]);
    }

    for (i = 0; i < 5 - 1; i++) {
        for (j = 0; j < 5 - 1 - i; j++) {
            if (strcmp(nama[j], nama[j + 1]) > 0) {
                strcpy(temp, nama[j]);
                strcpy(nama[j], nama[j + 1]);
                strcpy(nama[j + 1], temp);
            }
        }
    }

    printf("\nSesudah diurutkan (A-Z):\n");
    for (i = 0; i < 5; i++) {
        printf("  %d. %s\n", i + 1, nama[i]);
    }
    return 0;
}
