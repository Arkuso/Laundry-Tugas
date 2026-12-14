#include <stdio.h>
#include <stdlib.h>

void menuUtama();

void errorOpsi();

int pilihMenu();

void menuInputTransaksi();

void tipePelanggan();

int pilihTipePelanggan();

void inputPelangganCriwmet();

void inputPelangganReguler();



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
    printf("ERROR: Nomor yang anda masukkan tidak ada dalam opsi.\n");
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
    printf("========================================\n");
    printf("Pilih menu (1-2): ");
}

int pilihTipePelanggan() {
    int pilihan;

    scanf("%d", pilihan);

    if (pilihan < 1 || pilihan > 2) {
        errorOpsi();
    } else if (pilihan == 1) {
        inputPelangganCriwmet();
    } else if (pilihan == 2) {
        inputPelangganReguler();
    }
}

void inputPelangganCriwmet() {
    
}

void inputPelangganReguler() {
    
}