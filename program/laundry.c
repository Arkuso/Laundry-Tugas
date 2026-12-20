#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void menuUtama(); // Tampilkan Menu Utama

void keluarProgram();// Tampilkan pesan error untuk opsi

void error(char pesan[]);

void pilihMenu();

void menuInputTransaksi();

int jumlahInputTransaksi();

void pengulanganInputTransaksi(int jumlahInput);

void tipePelanggan();

void pilihTipePelanggan();

void inputPelangganCriwmet();

void inputPelanggan();

int ambilID();

void buatID(char id[5]);

void tulisUlangID(int idTerakhir);

void pilihCriwmet();

void inputNama(char nama[50]);

void inputTelepon(char telepon[15]);

void menuPilihLayanan();

void pilihLayanan(char layanan[13]);

void inputBerat(int *berat);

void cekDiskon(int berat, int *diskon);

void biayaAwal(int berat, char layanan[13], int *biayaAwal);

void biayaFinal(int diskon, int biayaAwal, int *biayaFinal);

int validasiPilihan(int pilihan, int batas);

int validasiNama(char nama[50]);

int validasiTelepon(char telepon[15]);

void validasiBerat(int hasil, int *berat);

void menuCetakData();

void tampilkanSemuaTransaksi();

void filterJenisLayanan();

void tampilkanTransaksi(char filterLayanan[]);


int main()
{
    menuUtama();
    pilihMenu();
}

void menuUtama()
{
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

void keluarProgram()
{
    system("cls");
    printf("\nSampai Jumpa Lagi! :D");
    exit(1);
}

void error(char pesan[])
{
    printf("\nERROR: %s\n", pesan);
}

void pilihMenu()
{
    int pilihan;

    scanf("%d", &pilihan);

    if (!validasiPilihan(pilihan, 5))
    {
        return;
    }
    else if (pilihan == 1)
    {
        menuInputTransaksi();
    }
    else if (pilihan == 2)
    {
        menuCetakData();
    }
    else if (pilihan == 3)
    {
    }
    else if (pilihan == 4)
    {
    }
    else if (pilihan == 5)
    {
        keluarProgram();
    }
}

void menuInputTransaksi()
{
    int jumlahInput = jumlahInputTransaksi();
    pengulanganInputTransaksi(jumlahInput);
}

int jumlahInputTransaksi()
{
    int jumlahInput = 0;

    system("cls");
    printf("Berapa transaksi yang ingin diinput?\n");

    scanf("%d", &jumlahInput);

    return jumlahInput;
}

void pengulanganInputTransaksi(int jumlahInput)
{
    int i = 0;
    
    while (i < jumlahInput)
    {
        tipePelanggan();
        pilihTipePelanggan();
        i++;
    }
}

void tipePelanggan()
{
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

void pilihTipePelanggan()
{
    int pilihan;

    scanf("%d", &pilihan);
    getchar();

    if (!validasiPilihan(pilihan, 3))
    {
        return;
    }
    else if (pilihan == 1)
    {
        inputPelangganCriwmet();
    }
    else if (pilihan == 2)
    {
        inputPelanggan();
    }
    else if (pilihan == 3)
    {
        main();
    }
}

void inputPelangganCriwmet()
{
    pilihCriwmet();
}

void inputPelanggan()
{ // Modular InputPelanggan
    char nama[50];
    inputNama(nama);

    char telepon[15];
    inputTelepon(telepon);
    menuPilihLayanan();

    char layanan[13];
    pilihLayanan(layanan);

    int berat;
    inputBerat(&berat);

    int diskon;
    cekDiskon(berat, &diskon);

    int biaya;
    biayaAwal(berat, layanan, &biaya);
    
    int biayaAkhir;
    biayaFinal(diskon, biaya, &biayaAkhir);

    char id[5] = "";
    buatID(id);

    if (id[0] == '\0')
    {
        error("ID transaksi tidak dapat dibuat.");
        return;
    }

    FILE *file = fopen("data.txt", "a");
    fprintf(file, "%s|%s|%s|%s|%d|%d\n", id, nama, telepon, layanan, berat, biayaAkhir);
    fclose(file);
}

int ambilID()
{
    int idTerakhir = 0;
    FILE *file = fopen("lastID.txt", "r");

    if (file != NULL)
    {
        int hasil = fscanf(file, "%d", &idTerakhir);

        if (hasil == EOF && feof(file))
        {
            idTerakhir = 0;
        }
        else if (hasil != 1)
        {
            idTerakhir = -1;
        }

        fclose(file);
    }

    return idTerakhir;
}

void buatID(char id[5])
{
    int idTerakhir = ambilID();

    if (idTerakhir < 0 || idTerakhir >= 999)
    {
        return;
    }

    idTerakhir++;

    sprintf(id, "L%03d", idTerakhir);

    tulisUlangID(idTerakhir);
}

void tulisUlangID(int idTerakhir)
{
    FILE *file = fopen("lastID.txt", "w");

    if (file == NULL)
    {
        return;
    }

    fprintf(file, "%d", idTerakhir);
    fclose(file);
}

void inputNama(char nama[50])
{
    printf("\nMasukkan nama: ");
    fgets(nama, 50, stdin);

    if (!validasiNama(nama))
    {
        inputNama(nama);
    }
    else
    {
        nama[strcspn(nama, "\n")] = '\0';
    }
}

void inputTelepon(char telepon[15]) // Parameter Input/Output
{
    printf("\nMasukkan nomor telepon: ");
    fgets(telepon, 15, stdin);

    if (!validasiTelepon(telepon))
    {
        inputTelepon(telepon);
    }
    else
    {
        telepon[strcspn(telepon, "\n")] = '\0';
    }
}

void menuPilihLayanan()
{
    printf("\nTipe Pelanggan:\n");
    printf("1. Cuci Kering (Rp 5.000/kg)\n");
    printf("2. Cuci Setrika (Rp 7.000/kg)\n");
    printf("3. Express (Rp 10.000/kg)\n");
    printf("\nPilih menu (1-3): ");
}

void pilihLayanan(char layanan[13]) // Parameter Output
{
    int pilihan;

    scanf("%d", &pilihan);
    getchar();

    if (!validasiPilihan(pilihan, 3))
    {
        menuPilihLayanan();
        pilihLayanan(layanan);
    }
    else if (pilihan == 1)
    {
        strcpy(layanan, "Cuci Kering");
    }
    else if (pilihan == 2)
    {
        strcpy(layanan, "Cuci Setrika");
    }
    else if (pilihan == 3)
    {
        strcpy(layanan, "Express");
    }
}

void inputBerat(int *berat)
{
    printf("\nMasukkan berat cucian: ");

    int hasil = scanf("%d", berat);
    validasiBerat(hasil, berat);
}

void biayaAwal(int berat, char layanan[13], int *biayaAwal)
{
    if (strcmp(layanan, "Cuci Kering") == 0)
    {
        *biayaAwal = 5000 * berat;
    }
    else if (strcmp(layanan, "Cuci Setrika") == 0)
    {
        *biayaAwal = 7000 * berat;
    }
    else if (strcmp(layanan, "Express") == 0)
    {
        *biayaAwal = 10000 * berat;
    }
}

void cekDiskon(int berat, int *diskon)
{
    if (berat > 5)
    {
        *diskon = 10; //persen
    } 
    else
    {
        *diskon = 0;
    } 
} 

void biayaFinal(int diskon, int biayaAwal, int *biayaFinal) 
{
    *biayaFinal = biayaAwal - (biayaAwal * diskon / 100);
}
// Modular InputPelanggan Sampai Sini


// Modular Validasi
int validasiPilihan(int pilihan, int batas)
{
    if (pilihan < 1 || pilihan > batas)
    {
        error("Nomor yang anda masukkan tidak ada dalam opsi.");
        return 0;
    }
    else
    {
        return 1;
    }
}

int validasiNama(char nama[50])
{
    if (nama[0] == '\n')
    {
        error("Nama tidak boleh kosong.");
        return 0;
    }
    else if (nama[0] == ' ')
    {
        error("Nama tidak boleh diawali spasi.");
        return 0;
    }
    else if (strpbrk(nama, "1234567890")) 
    {
        error("Nama tidak boleh berisi angka.");
        return 0;
    }
    else
    {
        return 1;
    }
}

int validasiTelepon(char telepon[15])
{
    if (telepon[0] == '\n')
    {
        error("Nomor telepon tidak boleh kosong.");
        return 0;
    }
    else if (telepon[0] == ' ')
    {
        error("Nomor telepon tidak boleh diawali spasi.");
        return 0;
    }
    else if (strpbrk(telepon, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ")) 
    {
        error("Nomor telepon tidak boleh berisi huruf.");
        return 0;
    }
    else if (strlen(telepon) < 11 || strlen(telepon) > 13) {
        error("Jumlah digit nomor telepon tidak sesuai.");
        return 0;
    }
    else
    {
        return 1;
    }
}

void validasiBerat(int hasil, int *berat)
{
    if (hasil != 1)
    {
        error("Berat harus berupa angka.");
    }
    else if (*berat <= 0)
    {
        error("Berat harus lebih dari 0.");
    }
}





void pilihCriwmet()
{
}

void menuCetakData()
{
    int pilihan = 0;

    while (1)
    {
        system("cls");
        printf("========================================\n");
        printf("        APLIKASI LAUNDRY CRIWMET\n");
        printf("       ---[ CETAK DATA LAUNDRY ]---\n");
        printf("========================================\n");
        printf("1. Tampilkan Semua Transaksi\n");
        printf("2. Filter Berdasarkan Jenis Layanan\n");
        printf("3. Tampilkan Ringkasan Rekapitulasi\n");
        printf("4. Kembali ke Menu Utama\n");
        printf("========================================\n");
        printf("Pilih opsi laporan (1-4): ");

        if (scanf("%d", &pilihan) != 1)
        {
            while (getchar() != '\n');
            error("Nomor yang anda masukkan tidak ada dalam opsi.");
            printf("Tekan Enter untuk melanjutkan...");
            getchar();
            continue;
        }
        getchar();

        if (pilihan == 1)
        {
            tampilkanSemuaTransaksi();
        }
        else if (pilihan == 2)
        {
            filterJenisLayanan();
        }
        else if (pilihan == 3)
        {
            getchar();
        }
        else if (pilihan == 4)
        {
            system("cls");
            menuUtama();
            pilihMenu();
            return;
        }
        else
        {
            error("Nomor yang anda masukkan tidak ada dalam opsi.");
            printf("Tekan Enter untuk melanjutkan...");
            getchar();
        }
    }
}

void tampilkanSemuaTransaksi()
{
    tampilkanTransaksi("");
}

void filterJenisLayanan()
{
    system("cls");
    printf("========================================\n");
    printf("        APLIKASI LAUNDRY CRIWMET\n");
    printf("     ---[ FILTER JENIS LAYANAN ]---\n");
    printf("========================================\n");
    menuPilihLayanan();

    char layanan[13];
    pilihLayanan(layanan);

    tampilkanTransaksi(layanan);
}

// filterLayanan kosong ("") berarti tampilkan semua transaksi
void tampilkanTransaksi(char filterLayanan[])
{
    char subJudul[60];
    if (filterLayanan[0] == '\0')
    {
        strcpy(subJudul, "Semua Transaksi");
    }
    else
    {
        sprintf(subJudul, "Filter Jenis Layanan: %s", filterLayanan);
    }
    int spasi = (100 - (int)strlen(subJudul)) / 2;

    system("cls");
    printf("====================================================================================================\n");
    printf("                                   === LAPORAN LAUNDRY CRIWMET ===                                  \n");
    printf("%*s%s\n", spasi, "", subJudul);
    printf("====================================================================================================\n");

    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL)
    {
        printf("  File 'data.txt' belum ada atau tidak dapat dibuka.\n");
        printf("====================================================================================================\n");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        system("cls");
        return;
    }

    printf("| %-6s | %-22s | %-15s | %-14s | %-10s | %-14s |\n",
           "ID", "Nama Pelanggan", "No. Telepon", "Jenis Layanan", "Berat", "Total Biaya");
    printf("----------------------------------------------------------------------------------------------------\n");

    char baris[256];
    int totalTransaksi = 0;
    int totalBerat = 0;
    long long totalPendapatan = 0;

    while (fgets(baris, sizeof(baris), fp) != NULL)
    {
        size_t len = strlen(baris);
        while (len > 0 && (baris[len - 1] == '\n' || baris[len - 1] == '\r'))
        {
            baris[--len] = '\0';
        }
        if (baris[0] == '\0')
        {
            continue;
        }

        char *id = strtok(baris, "|");
        char *nama = strtok(NULL, "|");
        char *telp = strtok(NULL, "|");
        char *layanan = strtok(NULL, "|");
        char *beratStr = strtok(NULL, "|");
        char *biayaStr = strtok(NULL, "|");

        if (id && nama && telp && layanan && beratStr && biayaStr)
        {
            if (filterLayanan[0] != '\0' && strcmp(layanan, filterLayanan) != 0)
            {
                continue;
            }

            printf("| %-6.6s | %-22.22s | %-15.15s | %-14.14s | %7s kg | Rp %-11s |\n",
                   id, nama, telp, layanan, beratStr, biayaStr);
            totalTransaksi++;
            totalBerat += atoi(beratStr);
            totalPendapatan += atoll(biayaStr);
        }
    }

    fclose(fp);
    
    if (totalTransaksi == 0)
    {
        if (filterLayanan[0] == '\0')
        {
            printf("  Belum ada data transaksi.\n");
        }
        else
        {
            printf("  Belum ada transaksi dengan layanan %s.\n", filterLayanan);
        }
    }

    printf("----------------------------------------------------------------------------------------------------\n");
    printf("Total Transaksi     : %d\n", totalTransaksi);
    printf("Total Berat Laundry : %d kg\n", totalBerat);
    printf("Total Pendapatan    : Rp %lld\n", totalPendapatan);
    printf("====================================================================================================\n");
    printf("\nTekan Enter untuk kembali...");
    getchar();
    system("cls");
}
