#include <stdio.h>
#include <stdlib.h>

void menuUtama(); // Tampilkan Menu Utama

void errorOpsi(); // Tampilkan pesan error untuk opsi

int pilihMenu();

void menuInputTransaksi();

void tipePelanggan();

int pilihTipePelanggan();

void inputPelangganCriwmet();

void inputPelangganReguler();

void pilihCriwmet();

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
        
    } else if (pilihan == 3) {
        
    } else if (pilihan == 4) {
        
    } else if (pilihan == 5) {
        
    } else if (pilihan == 6) {
        printf("\nSampai Jumpa Lagi! :D");
        return 0;
    }

}

void menuInputTransaksi() {
    tipePelanggan();
    pilihTipePelanggan();
}

void tipePelanggan() {
    printf("========================================\n");
    printf("        APLIKASI LAUNDRY CRIWMET\n");
    printf("       ---[ INPUT  TRANSAKSI ]---\n");
    printf("========================================\n");
    printf("Tipe Pelanggan:\n");
    printf("1. Criwmet\n");
    printf("2. Reguler\n");
    printf("3. Kembali ke menu utama\n");
    printf("========================================\n");
    printf("Pilih menu (1-3): ");
}

int pilihTipePelanggan() {
    int pilihan;

    scanf("%d", &pilihan);
    if (pilihan < 1 || pilihan > 3) {
        errorOpsi();
    } else if (pilihan == 1) {
        inputPelangganCriwmet();
    } else if (pilihan == 2) {
        inputPelangganReguler();
    } else if (pilihan == 3) {
        main();
    }
}

void inputPelangganCriwmet() {
    pilihCriwmet();
}

void inputPelangganReguler() {
    
}

void pilihCriwmet() {
    
}