/*
 * program    : SISTEM BOOKINGAN STUDIO MUSIC
 * nama       : RAFI ZAINI ARRASYID
 * nim        : 12046126006
 * kelas      : SISTEM INFORMASI TK 1 26-A
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAKS 200
#define JAM_BUKA 9
#define JAM_TUTUP 21
#define FILE_DATA "booking.txt"

struct Booking {
    char nama[30];
    int studio, hari, jam, durasi;
};

struct Booking data[MAKS];
int jumlah = 0;

const char *namaStudio[3] = {"Studio A (Reguler)", "Studio B (Premium)", "Studio C (Rekaman)"};
const int tarif[3] = {35000, 50000, 80000};
const char *namaHari[7] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};

void bacaTeks(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) == NULL) {
        printf("\nInput selesai, program ditutup.\n");
        exit(0);
    }
    if (strchr(teks, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    teks[strcspn(teks, "\n")] = '\0';
}

int bacaAngka(const char *pesan, int min, int maks) {
    char teks[20], sisa;
    int angka;
    while (1) {
        printf("%s (%d-%d): ", pesan, min, maks);
        bacaTeks(teks, sizeof(teks));
        if (sscanf(teks, "%d %c", &angka, &sisa) == 1 && angka >= min && angka <= maks)
            return angka;
        printf("Input tidak valid.\n");
    }
}

void bacaNama(char nama[], int ukuran) {
    do {
        printf("Nama pemesan: ");
        bacaTeks(nama, ukuran);
    } while (strlen(nama) == 0 || strchr(nama, ';') != NULL);
}

void simpanData(void) {
    FILE *file = fopen(FILE_DATA, "w");
    if (file == NULL) {
        printf("Data gagal disimpan.\n");
        return;
    }
    for (int i = 0; i < jumlah; i++)
        fprintf(file, "%s;%d;%d;%d;%d\n", data[i].nama, data[i].studio,
                data[i].hari, data[i].jam, data[i].durasi);
    fclose(file);
}

void muatData(void) {
    FILE *file = fopen(FILE_DATA, "r");
    if (file == NULL) return;
    while (jumlah < MAKS &&
           fscanf(file, " %29[^;];%d;%d;%d;%d", data[jumlah].nama, &data[jumlah].studio,
                  &data[jumlah].hari, &data[jumlah].jam, &data[jumlah].durasi) == 5)
        jumlah++;
    fclose(file);
}

int cariJadwal(int studio, int hari, int jam) {
    for (int i = 0; i < jumlah; i++)
        if (data[i].studio == studio && data[i].hari == hari &&
            jam >= data[i].jam && jam < data[i].jam + data[i].durasi)
            return i;
    return -1;
}

void tampilBooking(int i) {
    struct Booking b = data[i];
    printf("%d. %s | %s | %s %02d.00-%02d.00 | Rp%d\n", i + 1, b.nama,
           namaStudio[b.studio - 1], namaHari[b.hari - 1], b.jam, b.jam + b.durasi,
           tarif[b.studio - 1] * b.durasi);
}

void pilihStudioHari(int *studio, int *hari) {
    printf("\n");
    for (int i = 0; i < 3; i++)
        printf("%d. %s - Rp%d/jam\n", i + 1, namaStudio[i], tarif[i]);
    *studio = bacaAngka("Pilih studio", 1, 3);
    *hari = bacaAngka("Pilih hari, 1=Senin", 1, 7);
}

void lihatJadwal(void) {
    int studio, hari;
    pilihStudioHari(&studio, &hari);
    printf("\nJadwal %s, %s\n", namaStudio[studio - 1], namaHari[hari - 1]);
    for (int jam = JAM_BUKA; jam < JAM_TUTUP; jam++) {
        int i = cariJadwal(studio, hari, jam);
        printf("%02d.00-%02d.00 : %s\n", jam, jam + 1, i == -1 ? "Kosong" : data[i].nama);
    }
}

void pesanStudio(void) {
    struct Booking b;
    if (jumlah >= MAKS) {
        printf("Data booking sudah penuh.\n");
        return;
    }
    pilihStudioHari(&b.studio, &b.hari);
    b.jam = bacaAngka("Jam mulai", JAM_BUKA, JAM_TUTUP - 1);
    b.durasi = bacaAngka("Durasi dalam jam", 1, JAM_TUTUP - b.jam);

    for (int jam = b.jam; jam < b.jam + b.durasi; jam++) {
        if (cariJadwal(b.studio, b.hari, jam) != -1) {
            printf("Maaf, jam %02d.00 sudah dipesan.\n", jam);
            return;
        }
    }

    bacaNama(b.nama, sizeof(b.nama));
    data[jumlah] = b;
    jumlah++;
    simpanData();
    printf("\nBooking berhasil!\n");
    tampilBooking(jumlah - 1);
}

void batalkanBooking(void) {
    if (jumlah == 0) {
        printf("Belum ada booking.\n");
        return;
    }
    for (int i = 0; i < jumlah; i++) tampilBooking(i);
    printf("Ketik 0 untuk kembali.\n");
    int nomor = bacaAngka("Nomor yang dibatalkan", 0, jumlah);
    if (nomor == 0) return;

    for (int i = nomor - 1; i < jumlah - 1; i++) data[i] = data[i + 1];
    jumlah--;
    simpanData();
    printf("Booking dibatalkan.\n");
}

int samaNama(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == *b;
}

void cariPemesan(void) {
    char nama[30];
    int ketemu = 0;
    bacaNama(nama, sizeof(nama));
    for (int i = 0; i < jumlah; i++) {
        if (samaNama(data[i].nama, nama)) {
            tampilBooking(i);
            ketemu = 1;
        }
    }
    if (!ketemu) printf("Data tidak ditemukan.\n");
}

void laporanPendapatan(void) {
    long total = 0;
    printf("\n=== LAPORAN PENDAPATAN ===\n");
    for (int s = 1; s <= 3; s++) {
        int jam = 0;
        for (int i = 0; i < jumlah; i++)
            if (data[i].studio == s) jam += data[i].durasi;
        long hasil = (long)jam * tarif[s - 1];
        printf("%s: %d jam, Rp%ld\n", namaStudio[s - 1], jam, hasil);
        total += hasil;
    }
    printf("Total: Rp%ld\n", total);
}

int main(void) {
    int menu;
    muatData();

    do {
        printf("\n=== BOOKING STUDIO MUSIK ===\n");
        printf("1. Lihat jadwal\n2. Pesan studio\n3. Batalkan booking\n");
        printf("4. Cari pemesan\n5. Laporan pendapatan\n6. Keluar\n");
        menu = bacaAngka("Pilih menu", 1, 6);

        switch (menu) {
            case 1: lihatJadwal(); break;
            case 2: pesanStudio(); break;
            case 3: batalkanBooking(); break;
            case 4: cariPemesan(); break;
            case 5: laporanPendapatan(); break;
            case 6: printf("Terima kasih!\n"); break;
        }
    } while (menu != 6);

    return 0;
}
