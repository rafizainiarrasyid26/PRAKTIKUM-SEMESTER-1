/*
 * program    : SISTEM BIODATA MAHASISWA
 * nama       : RAFI ZAINI ARRASYID
 * nim        : 12046126006
 * kelas      : SISTEM INFORMASI TK 1 26-A
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char nama[50], nim[20], prodi[30];
    char nama_kapital[50];
    char nim_balik[20];
    char gabungan[100];
    int i, n;

    printf("=== BIODATA MAHASISWA ===\n");
    printf("Nama lengkap : ");
    fgets(nama, sizeof(nama), stdin);
    nama[strcspn(nama, "\n")] = '\0';  
    printf("NIM          : ");
    scanf("%19s", nim);

    printf("Prodi        : ");
    scanf(" %29[^\n]", prodi);    

    strcpy(nama_kapital, nama);
    for (i = 0; nama_kapital[i] != '\0'; i++) {
        nama_kapital[i] = toupper((unsigned char)nama_kapital[i]);
    }

   
    n = strlen(nim);
    for (i = 0; i < n; i++) {
        nim_balik[i] = nim[n - 1 - i];
    }
    nim_balik[n] = '\0';

    strcpy(gabungan, nama);
    strcat(gabungan, " (");
    strcat(gabungan, nim);
    strcat(gabungan, ")");

 
    printf("\n=== HASIL OPERASI STRING ===\n");
    printf("Nama asli       : %s\n", nama);
    printf("Nama kapital    : %s\n", nama_kapital);
    printf("NIM             : %s\n", nim);
    printf("NIM terbalik    : %s\n", nim_balik);
    printf("Prodi           : %s\n", prodi);
    printf("Panjang nama    : %zu karakter\n", strlen(nama));
    printf("Gabungan        : %s\n", gabungan);

    return 0;
}
