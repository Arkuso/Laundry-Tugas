#include <stdio.h>
#include <stdlib.h>

void menuUtama(); // Tampilkan Menu Utama

void errorOpsi(); // Tampilkan pesan error untuk opsi

int pilihMenu();

int main() {   
    menuUtama();
    pilihMenu();
}

void menuUtama() {
    printf("========================================\n");
    printf("        APLIKASI LAUNDRY CRIWMET\n");
    printf("        ------[ MENU UTAMA ]------\n");
    printf("========================================\n");
    printf("1. Input Transaksi\n");
    printf("2. Cetak Data Laundry\n");
    printf("3. Cari Transaksi Berdasarkan Nama\n");
    printf("4. Kelola Member\n");
    printf("5. Lost & Found\n");
    printf("6. Keluar Program\n");
    printf("========================================\n");
    printf("Pilih menu (1-6): ");
}

void errorOpsi() {
    printf("\nERROR: Nomor yang anda masukkan tidak ada dalam opsi.\n");
}

int pilihMenu() {
    int pilihan;

    scanf("%d", &pilihan);

    if (pilihan < 1 || pilihan > 6) {
        errorOpsi();
    } else if (pilihan == 1) {
        menuInputTransaksi();
    } else if (pilihan == 2) {
        cetakDataLaundry();
    } else if (pilihan == 3) {
        searchTransaksi();
    } else if (pilihan == 4) {
        manageCriwmet();
    } else if (pilihan == 5) {
        lostFound();
    } else if (pilihan == 6) {
        printf("\nSampai Jumpa Lagi! :D");
        return 0;
    }

}