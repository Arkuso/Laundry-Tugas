#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void menuUtama(); // Tampilkan Menu Utama

void keluarProgram();

void errorOpsi(); // Tampilkan pesan error untuk opsi

void error();

int pilihMenu();

void menuInputTransaksi();

void tipePelanggan();

void pilihTipePelanggan();

void inputPelangganCriwmet();

void inputPelanggan();

void pilihCriwmet();

void inputNama();

void inputTelepon();
    
void pilihLayanan();

void inputBerat();

void cekDiskon();

void buatID();

int main() {   
    menuUtama();
    pilihMenu();
}

void menuUtama() {
    system("cls");
    printf("========================================\n");
    printf("        APLIKASI LAUNDRY CRIWMET\n");
    printf("        ------[ MENU UTAMA ]------\n");
    printf("========================================\n");
    printf("1. Input Transaksi\n");
    printf("2. Cetak Data Laundry\n");
    printf("3. Cari Transaksi Berdasarkan Nama\n");
    printf("4. Kelola Member\n");
    printf("5. Keluar Program\n");
    printf("========================================\n");
    printf("Pilih menu (1-5): ");
}

void keluarProgram() {
    printf("\nSampai Jumpa Lagi! :D");
    exit(1);
}

void errorOpsi() {
    printf("\nERROR: Nomor yang anda masukkan tidak ada dalam opsi.\n");
}

void error(char pesan[]) {
    printf("\nERROR: %s\n", pesan);
}

int pilihMenu() {
    int pilihan;

    scanf("%d", &pilihan);

    if (pilihan < 1 || pilihan > 5) {
        errorOpsi();
    } else if (pilihan == 1) {
        menuInputTransaksi();
    } else if (pilihan == 2) {
        
    } else if (pilihan == 3) {
        
    } else if (pilihan == 4) {
        
    } else if (pilihan == 5) {
        keluarProgram();
    }

}

void menuInputTransaksi() {
    tipePelanggan();
    pilihTipePelanggan();
}

void tipePelanggan() {
    system("cls");
    printf("========================================\n");
    printf("        APLIKASI LAUNDRY CRIWMET\n");
    printf("       ---[ INPUT  TRANSAKSI ]---\n");
    printf("========================================\n");
    printf("Tipe Pelanggan:\n");
    printf("1. Member\n");
    printf("2. Biasa\n");
    printf("3. Kembali ke menu utama\n");
    printf("========================================\n");
    printf("Pilih menu (1-3): ");
}

void pilihTipePelanggan() {
    int pilihan;

    scanf("%d", &pilihan);
    getchar();

    if (pilihan < 1 || pilihan > 3) {
        errorOpsi();
    } else if (pilihan == 1) {
        inputPelangganCriwmet();
    } else if (pilihan == 2) {
        inputPelanggan();
    } else if (pilihan == 3) {
        main();
    }
}

void inputPelangganCriwmet() {
    pilihCriwmet();
}

void inputPelanggan() {     // Modular InputPelanggan
    inputNama();
    inputTelepon();
    pilihLayanan();
    inputBerat();
    cekDiskon();
    buatID();
}

void inputNama() {          
    char nama[50];
    FILE *file = fopen("data.txt", "a");

    printf("\nMasukkan nama: ");
    fgets(nama, sizeof(nama), stdin);

    if (nama[0] == '\n') {
        error("\nNama tidak boleh kosong.");
        inputPelanggan();   
    } else if (nama[0] == ' ') {
        error("\nNama tidak boleh diawali spasi.");
        return;
    } else {
        printf("Nama: %s", nama);
    }

    nama[strcspn(nama, "\n")] = '\0';
    fprintf(file, "%s|", nama);

    fclose(file);
}

void inputTelepon() {
    char telepon[15];
    FILE *file = fopen("data.txt", "a");

    printf("\nMasukkan nomor telepon: ");
    fgets(telepon, sizeof(telepon), stdin); // Dilebihkan agar bisa memberikan error kepada pengguna, bahwasannya nomor telepon yang dimasukkan tidak valid

    if (telepon[0] == '\n') {
        error("\nNomor telepon tidak boleh kosong.");
        inputPelanggan();   
    } else if (telepon[0] == ' ') {
        error("\nNomor telepon tidak boleh diawali spasi.");
        return;
    } else if (strlen(telepon) < 10 || strlen(telepon) > 13) {
        error("\nPanjang nomor telepon tidak valid.");
    } else {
        printf("Telepon: %s", telepon);
    }

    telepon[strcspn(telepon, "\n")] = '\0';
    fprintf(file, "%s|", telepon);

    fclose(file);
}
    
void pilihLayanan() {

}

void inputBerat() {

}

void cekDiskon() {

}

void buatID() {
    
}                           // Modular InputPelanggan Sampai Sini

void pilihCriwmet() {

}

