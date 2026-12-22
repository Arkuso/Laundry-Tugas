#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void menuUtama();
void keluarProgram();
void error(char pesan[]);
void pilihMenu();

void menuInputTransaksi();
int jumlahInputTransaksi();
int pengulanganInputTransaksi(int jumlahInput);
void tipePelanggan();
int pilihTipePelanggan();

int inputPelangganMember();
int inputPelanggan();

int ambilID();
void buatID(char id[5]);
void tulisUlangID(int idTerakhir);

int tampilanPilihMember(char idMember[5]);
int validasiKetersediaanMember();
int pilihMember(char idMember[5]);
int getNamaMember(char idMember[5], char nama[50]);
int getTeleponMember(char idMember[5], char telepon[15]);
int getTierMember(char idMember[5], char tier[20]);
void cekDiskonMember(int berat, char tier[20], int *diskon);

void inputNama(char nama[50]);
void inputTelepon(char telepon[15]);
void menuPilihLayanan();
void pilihLayanan(char layanan[13]);
void inputBerat(int *berat);
void cekDiskon(int berat, int *diskon);
void biayaAwal(int berat, char layanan[13], int *biayaAwal);
void biayaFinal(int diskon, int biayaAwal, int *biayaFinal);

// Validasi (Nabhan)
int validasiPilihan(int pilihan, int batas);
int validasiNama(char nama[50]);
int validasiTelepon(char telepon[15]);
void validasiBerat(int hasil, int *berat);

// Cetak Data (Rafael)
void tampilkanMenuCetakData();
void menuCetakData();
void cetakHeaderLaporan(char subJudul[]);
void cetakHeaderTabel();
void cetakSatuBaris(char id[], char nama[], char telp[], char layanan[], char berat[], char biaya[]);
void cetakRingkasanLaporan(int totalTransaksi, int totalBerat, long long totalPendapatan);
void tampilkanSemuaTransaksi();
void filterJenisLayanan();
void tampilkanTransaksi(char filterLayanan[]);
void tampilkanRingkasanRekapitulasi();

// Cari Transaksi (Opsi 3)
void keHurufKecil(char asal[], char hasil[]);
void inputKataKunci(char kataKunci[50]);
void prosesCariTransaksi(char kataKunci[50]);
void cariTransaksiBerdasarkanNama();

// Kelola Member (Arsya)
void menuKelolaMember();

int ambilIDMember();

void buatIDMember(char id[5]);

void tulisUlangIDMember(int idTerakhir);

void tambahMember();

void tampilkanMember();

void editMember();

void hapusMember();
void menuPilihTier();
void pilihTier(char tier[20]);

int main()
{
    while (1)
    {
        menuUtama();
        pilihMenu();
    }
    return 0;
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
    printf("\nSampai Jumpa Lagi! :D\n");
    exit(0);
}

void error(char pesan[])
{
    printf("\nERROR: %s\n", pesan);
}

void pilihMenu()
{
    int pilihan = 0;

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        error("Nomor yang anda masukkan tidak ada dalam opsi.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return;
    }
    getchar();

    if (!validasiPilihan(pilihan, 5))
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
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
        cariTransaksiBerdasarkanNama();
    }
    else if (pilihan == 4)
    {
        menuKelolaMember();
    }
    else if (pilihan == 5)
    {
        keluarProgram();
    }
}

void menuInputTransaksi()
{
    int jumlahInput = jumlahInputTransaksi();

    if (pengulanganInputTransaksi(jumlahInput))
    {
        printf("\nSemua transaksi selesai! Tekan Enter untuk kembali ke Menu Utama...");
        getchar();
    }
}

int jumlahInputTransaksi()
{
    int jumlahInput = 0;

    while (1)
    {
        system("cls");
        printf("Berapa transaksi yang ingin diinput?\n");

        if (scanf("%d", &jumlahInput) != 1)
        {
            while (getchar() != '\n')
                ;
            error("Jumlah transaksi harus berupa angka.");
            printf("Tekan Enter untuk mencoba lagi...");
            getchar();
            continue;
        }
        getchar();

        if (jumlahInput <= 0)
        {
            error("Jumlah transaksi harus lebih dari 0.");
            printf("Tekan Enter untuk mencoba lagi...");
            getchar();
            continue;
        }
        break;
    }

    return jumlahInput;
}

int pengulanganInputTransaksi(int jumlahInput)
{
    int i = 0;

    while (i < jumlahInput)
    {
        tipePelanggan();
        int status = pilihTipePelanggan();

        if (status == 1)
        {
            i++;
            if (i < jumlahInput)
            {
                printf("\nTekan Enter untuk melanjutkan ke transaksi berikutnya...");
                getchar();
            }
        }
        else if (status == -1)
        {
            return 0;
        }
    }

    return 1;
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

int pilihTipePelanggan()
{
    int pilihan = 0;

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        error("Nomor yang anda masukkan tidak ada dalam opsi.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }
    getchar();

    if (!validasiPilihan(pilihan, 3))
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }
    else if (pilihan == 1)
    {
        return inputPelangganMember();
    }
    else if (pilihan == 2)
    {
        return inputPelanggan();
    }
    else if (pilihan == 3)
    {
        return -1;
    }

    return 0;
}

int inputPelangganMember()
{
    char idMember[5];

    if (!tampilanPilihMember(idMember))
    {
        return 0;
    }

    char nama[50];
    if (!getNamaMember(idMember, nama))
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    char telepon[15];
    if (!getTeleponMember(idMember, telepon))
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    char tier[20];
    if (!getTierMember(idMember, tier))
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    printf("\nData Member:\n");
    printf("ID      : %s\n", idMember);
    printf("Nama    : %s\n", nama);
    printf("Telepon : %s\n", telepon);
    printf("Tier    : %s\n", tier);

    menuPilihLayanan();

    char layanan[13];
    pilihLayanan(layanan);

    int berat = 0;
    inputBerat(&berat);

    int diskon = 0;
    cekDiskonMember(berat, tier, &diskon);

    int biaya = 0;
    biayaAwal(berat, layanan, &biaya);

    int biayaAkhir = 0;
    biayaFinal(diskon, biaya, &biayaAkhir);

    char id[5] = "";
    buatID(id);

    if (id[0] == '\0')
    {
        error("ID transaksi tidak dapat dibuat.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    FILE *file = fopen("data.txt", "a");
    if (file != NULL)
    {
        fprintf(file, "%s|%s|%s|%s|%d|%d\n", id, nama, telepon, layanan, berat, biayaAkhir);
        fclose(file);
        printf("\nTransaksi berhasil disimpan!\n");
        printf("ID: %s | Tier: %s | Diskon: %d%% | Total Bayar: Rp %d\n", id, tier, diskon, biayaAkhir);
    }

    return 1;
}

int getNamaMember(char idMember[5], char nama[50])
{
    FILE *file = fopen("member.txt", "r");

    if (file == NULL)
    {
        error("File member tidak dapat dibuka.");
        return 0;
    }

    char baris[256];

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';

        char *id = strtok(baris, "|");
        char *namaMember = strtok(NULL, "|");

        if (id && namaMember && strcmp(id, idMember) == 0)
        {
            strcpy(nama, namaMember);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    error("Member tidak ditemukan.");
    return 0;
}

int getTeleponMember(char idMember[5], char telepon[15])
{
    FILE *file = fopen("member.txt", "r");

    if (file == NULL)
    {
        error("File member tidak dapat dibuka.");
        return 0;
    }

    char baris[256];

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';

        char *id = strtok(baris, "|");
        strtok(NULL, "|");
        char *teleponMember = strtok(NULL, "|");

        if (id && teleponMember && strcmp(id, idMember) == 0)
        {
            strcpy(telepon, teleponMember);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    error("Member tidak ditemukan.");
    return 0;
}

int getTierMember(char idMember[5], char tier[20])
{
    FILE *file = fopen("member.txt", "r");

    if (file == NULL)
    {
        error("File member tidak dapat dibuka.");
        return 0;
    }

    char baris[256];

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';

        char *id = strtok(baris, "|");
        strtok(NULL, "|");
        strtok(NULL, "|");
        char *tierMember = strtok(NULL, "|");

        if (id && tierMember && strcmp(id, idMember) == 0)
        {
            strcpy(tier, tierMember);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    error("Tier member tidak ditemukan.");
    return 0;
}

void cekDiskonMember(int berat, char tier[20], int *diskon)
{
    int diskonBerat = 0;
    cekDiskon(berat, &diskonBerat);

    int diskonTier = 0;
    if (strcmp(tier, "Member") == 0)
    {
        diskonTier = 5;
    }
    else if (strcmp(tier, "Super Member") == 0)
    {
        diskonTier = 10;
    }
    else if (strcmp(tier, "Member Sultan") == 0)
    {
        diskonTier = 15;
    }

    *diskon = diskonBerat + diskonTier;
}

int inputPelanggan()
{
    char nama[50];
    inputNama(nama);

    char telepon[15];
    inputTelepon(telepon);

    menuPilihLayanan();

    char layanan[13];
    pilihLayanan(layanan);

    int berat = 0;
    inputBerat(&berat);

    int diskon = 0;
    cekDiskon(berat, &diskon);

    int biaya = 0;
    biayaAwal(berat, layanan, &biaya);

    int biayaAkhir = 0;
    biayaFinal(diskon, biaya, &biayaAkhir);

    char id[5] = "";
    buatID(id);

    if (id[0] == '\0')
    {
        error("ID transaksi tidak dapat dibuat.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    FILE *file = fopen("data.txt", "a");
    if (file != NULL)
    {
        fprintf(file, "%s|%s|%s|%s|%d|%d\n", id, nama, telepon, layanan, berat, biayaAkhir);
        fclose(file);
        printf("\nTransaksi berhasil disimpan!\n");
        printf("ID: %s | Diskon: %d%% | Total Bayar: Rp %d\n", id, diskon, biayaAkhir);
    }

    return 1;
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

    if (strchr(nama, '\n') == NULL)
    {
        while (getchar() != '\n')
            ;
    }

    if (!validasiNama(nama))
    {
        inputNama(nama);
    }
    else
    {
        nama[strcspn(nama, "\n")] = '\0';
    }
}

void inputTelepon(char telepon[15])
{
    printf("\nMasukkan nomor telepon: ");
    fgets(telepon, 15, stdin);

    if (strchr(telepon, '\n') == NULL)
    {
        while (getchar() != '\n')
            ;
    }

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
    printf("\nJenis Layanan:\n");
    printf("1. Cuci Kering (Rp 5.000/kg)\n");
    printf("2. Cuci Setrika (Rp 7.000/kg)\n");
    printf("3. Express (Rp 10.000/kg)\n");
    printf("\nPilih menu (1-3): ");
}

void pilihLayanan(char layanan[13])
{
    int pilihan = 0;

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        error("Nomor yang anda masukkan tidak ada dalam opsi.");
        menuPilihLayanan();
        pilihLayanan(layanan);
        return;
    }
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
    while (getchar() != '\n')
        ;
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
        *diskon = 10;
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

// Modular Validasi (Nabhan)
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
    if (nama[0] == '\n' || nama[0] == '\0')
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
    int panjang = strcspn(telepon, "\n");

    if (telepon[0] == '\n' || telepon[0] == '\0')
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
    else if (panjang < 10 || panjang > 13)
    {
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
        inputBerat(berat);
    }
    else if (*berat <= 0)
    {
        error("Berat harus lebih dari 0.");
        inputBerat(berat);
    }
}

int tampilanPilihMember(char idMember[5])
{
    if (!validasiKetersediaanMember())
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    tampilkanMember();

    return pilihMember(idMember);
}

int validasiKetersediaanMember()
{
    FILE *file = fopen("member.txt", "r");

    if (file == NULL)
    {
        error("Belum ada member yang terdaftar.");
        return 0;
    }

    char baris[256];

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';

        char *id = strtok(baris, "|");
        char *nama = strtok(NULL, "|");
        char *telepon = strtok(NULL, "|");
        char *tier = strtok(NULL, "|");

        if (id && nama && telepon && tier)
        {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    error("Belum ada member yang terdaftar.");
    return 0;
}

int pilihMember(char idMember[5])
{
    int pilihan = 0;

    printf("Pilih ID Member (angka): ");

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        error("Masukan harus berupa angka.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }
    getchar();

    if (!validasiPilihan(pilihan, ambilIDMember()))
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    sprintf(idMember, "M%03d", pilihan);

    return 1;
}

// Modul Cetak Data (Opsi 2 - Rafael)
void tampilkanMenuCetakData()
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
}

void menuCetakData()
{
    int pilihan = 0;

    while (1)
    {
        tampilkanMenuCetakData();

        if (scanf("%d", &pilihan) != 1)
        {
            while (getchar() != '\n')
                ;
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
            tampilkanRingkasanRekapitulasi();
        }
        else if (pilihan == 4)
        {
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

void cetakHeaderLaporan(char subJudul[])
{
    int spasi = (100 - (int)strlen(subJudul)) / 2;
    system("cls");
    printf("====================================================================================================\n");
    printf("                                   === LAPORAN LAUNDRY CRIWMET ===                                  \n");
    printf("%*s%s\n", spasi, "", subJudul);
    printf("====================================================================================================\n");
}

void cetakHeaderTabel()
{
    printf("| %-6s | %-22s | %-15s | %-14s | %-10s | %-14s |\n",
           "ID", "Nama Pelanggan", "No. Telepon", "Jenis Layanan", "Berat", "Total Biaya");
    printf("----------------------------------------------------------------------------------------------------\n");
}

void cetakSatuBaris(char id[], char nama[], char telp[], char layanan[], char berat[], char biaya[])
{
    printf("| %-6s | %-22s | %-15s | %-14s | %7s kg | Rp %-11s |\n",
           id, nama, telp, layanan, berat, biaya);
}

void cetakRingkasanLaporan(int totalTransaksi, int totalBerat, long long totalPendapatan)
{
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("Total Transaksi     : %d\n", totalTransaksi);
    printf("Total Berat Laundry : %d kg\n", totalBerat);
    printf("Total Pendapatan    : Rp %lld\n", totalPendapatan);
    printf("====================================================================================================\n");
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

    cetakHeaderLaporan(subJudul);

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

    cetakHeaderTabel();

    char baris[256];
    int totalTransaksi = 0;
    int totalBerat = 0;
    long long totalPendapatan = 0;

    while (fgets(baris, sizeof(baris), fp) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';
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

            cetakSatuBaris(id, nama, telp, layanan, beratStr, biayaStr);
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

    cetakRingkasanLaporan(totalTransaksi, totalBerat, totalPendapatan);
    printf("\nTekan Enter untuk kembali...");
    getchar();
    system("cls");
}

void tampilkanRingkasanRekapitulasi()
{
    cetakHeaderLaporan("Ringkasan Rekapitulasi");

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

    char baris[256];
    int totalTransaksi = 0;
    int totalBerat = 0;
    long long totalPendapatan = 0;

    while (fgets(baris, sizeof(baris), fp) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';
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
            totalTransaksi++;
            totalBerat += atoi(beratStr);
            totalPendapatan += atoll(biayaStr);
        }
    }

    fclose(fp);
    cetakRingkasanLaporan(totalTransaksi, totalBerat, totalPendapatan);
    printf("\nTekan Enter untuk kembali...");
    getchar();
    system("cls");
}

// Modul Cari Transaksi Berdasarkan Nama (Opsi 3)
void keHurufKecil(char asal[], char hasil[])
{
    int i = 0;
    while (asal[i] != '\0')
    {
        hasil[i] = tolower(asal[i]);
        i++;
    }
    hasil[i] = '\0';
}

void inputKataKunci(char kataKunci[50])
{
    while (1)
    {
        system("cls");
        printf("========================================\n");
        printf("        APLIKASI LAUNDRY CRIWMET\n");
        printf("    ---[ CARI TRANSAKSI PELANGGAN ]---\n");
        printf("========================================\n");
        printf("Masukkan nama pelanggan yang dicari: ");
        fgets(kataKunci, 50, stdin);

        if (strchr(kataKunci, '\n') == NULL)
        {
            while (getchar() != '\n')
                ;
        }

        kataKunci[strcspn(kataKunci, "\n")] = '\0';

        if (kataKunci[0] == '\0')
        {
            error("Nama pencarian tidak boleh kosong.");
            printf("Tekan Enter untuk mencoba lagi...");
            getchar();
            continue;
        }
        else if (kataKunci[0] == ' ')
        {
            error("Nama pencarian tidak boleh diawali spasi.");
            printf("Tekan Enter untuk mencoba lagi...");
            getchar();
            continue;
        }
        break;
    }
}

void prosesCariTransaksi(char kataKunci[50])
{
    char subJudul[80];
    sprintf(subJudul, "Hasil Pencarian: %s", kataKunci);
    cetakHeaderLaporan(subJudul);

    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL)
    {
        printf("  File 'data.txt' belum ada atau tidak dapat dibuka.\n");
        printf("====================================================================================================\n");
        printf("\nTekan Enter untuk kembali ke Menu Utama...");
        getchar();
        return;
    }

    cetakHeaderTabel();

    char kataKunciKecil[50];
    keHurufKecil(kataKunci, kataKunciKecil);

    char baris[256];
    int ditemukan = 0;

    while (fgets(baris, sizeof(baris), fp) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';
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
            char namaKecil[50];
            keHurufKecil(nama, namaKecil);

            if (strstr(namaKecil, kataKunciKecil) != NULL)
            {
                cetakSatuBaris(id, nama, telp, layanan, beratStr, biayaStr);
                ditemukan = 1;
            }
        }
    }

    fclose(fp);

    if (!ditemukan)
    {
        printf("  Data transaksi dengan nama '%s' tidak ditemukan.\n", kataKunci);
    }

    printf("====================================================================================================\n");
    printf("\nTekan Enter untuk kembali ke Menu Utama...");
    getchar();
}

void cariTransaksiBerdasarkanNama()
{
    char kataKunci[50];
    inputKataKunci(kataKunci);
    prosesCariTransaksi(kataKunci);
}

// Modul Kelola Member (Opsi 4 - Arsya)
void menuKelolaMember()
{
    int pilihan = 0;

    while (1)
    {
        system("cls");
        printf("========================================\n");
        printf("        APLIKASI LAUNDRY CRIWMET\n");
        printf("        ---[ KELOLA MEMBER ]---\n");
        printf("========================================\n");
        printf("1. Daftar Member Baru\n");
        printf("2. Lihat Daftar Member\n");
        printf("3. Edit Data Member\n");
        printf("4. Hapus Member\n");
        printf("5. Kembali ke Menu Utama\n");
        printf("========================================\n");
        printf("Pilih menu (1-5): ");

        if (scanf("%d", &pilihan) != 1)
        {
            while (getchar() != '\n')
                ;
            error("Nomor yang anda masukkan tidak ada dalam opsi.");
            printf("Tekan Enter untuk melanjutkan...");
            getchar();
            continue;
        }
        getchar();

        if (pilihan == 1)
        {
            tambahMember();
        }
        else if (pilihan == 2)
        {
            tampilkanMember();
        }
        else if (pilihan == 3)
        {
            editMember();
        }
        else if (pilihan == 4)
        {
            hapusMember();
        }
        else if (pilihan == 5)
        {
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

void menuPilihTier()
{
    printf("\nPilih Tier Member:\n");
    printf("1. Member (Diskon 5%%)\n");
    printf("2. Super Member (Diskon 10%%)\n");
    printf("3. Member Sultan (Diskon 15%%)\n");
    printf("\nPilih tier (1-3): ");
}

void pilihTier(char tier[20])
{
    int pilihan = 0;

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        error("Nomor yang anda masukkan tidak ada dalam opsi.");
        menuPilihTier();
        pilihTier(tier);
        return;
    }
    getchar();

    if (!validasiPilihan(pilihan, 3))
    {
        menuPilihTier();
        pilihTier(tier);
    }
    else if (pilihan == 1)
    {
        strcpy(tier, "Member");
    }
    else if (pilihan == 2)
    {
        strcpy(tier, "Super Member");
    }
    else if (pilihan == 3)
    {
        strcpy(tier, "Member Sultan");
    }
}

int ambilIDMember()
{
    int idTerakhir = 0;
    FILE *file = fopen("lastMemberID.txt", "r");

    if (file != NULL)
    {
        if (fscanf(file, "%d", &idTerakhir) != 1)
        {
            idTerakhir = 0;
        }
        fclose(file);
    }

    return idTerakhir;
}

void buatIDMember(char id[5])
{
    int idTerakhir = ambilIDMember();

    if (idTerakhir < 0 || idTerakhir >= 999)
    {
        return;
    }

    idTerakhir++;
    sprintf(id, "M%03d", idTerakhir);
    tulisUlangIDMember(idTerakhir);
}

void tulisUlangIDMember(int idTerakhir)
{
    FILE *file = fopen("lastMemberID.txt", "w");

    if (file == NULL)
    {
        return;
    }

    fprintf(file, "%d", idTerakhir);
    fclose(file);
}

void tambahMember()
{
    system("cls");
    printf("========================================\n");
    printf("         DAFTAR MEMBER BARU\n");
    printf("========================================\n");

    char nama[50];
    inputNama(nama);

    char telepon[15];
    inputTelepon(telepon);

    char tier[20];
    menuPilihTier();
    pilihTier(tier);

    char id[5] = "";
    buatIDMember(id);

    FILE *file = fopen("member.txt", "a");
    if (file == NULL)
    {
        error("Gagal membuka file member.txt.");
    }
    else
    {
        fprintf(file, "%s|%s|%s|%s\n", id, nama, telepon, tier);
        fclose(file);
        printf("\nMember berhasil didaftarkan!\n");
        printf("ID: %s | Tier: %s\n", id, tier);
    }

    printf("\nTekan Enter untuk kembali...");
    getchar();
}

void tampilkanMember()
{
    system("cls");
    printf("==============================================================================\n");
    printf("                        === DAFTAR MEMBER CRIWMET ===\n");
    printf("==============================================================================\n");

    FILE *file = fopen("member.txt", "r");
    if (file == NULL)
    {
        printf("  Belum ada data member.\n");
        printf("==============================================================================\n");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        return;
    }

    printf("| %-6s | %-25s | %-18s | %-16s |\n", "ID", "Nama Member", "No. Telepon", "Tier");
    printf("------------------------------------------------------------------------------\n");

    char baris[256];
    int totalMember = 0;

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        baris[strcspn(baris, "\n")] = '\0';
        if (baris[0] == '\0')
        {
            continue;
        }

        char *id = strtok(baris, "|");
        char *nama = strtok(NULL, "|");
        char *telp = strtok(NULL, "|");
        char *tier = strtok(NULL, "|");

        if (id && nama && telp && tier)
        {
            printf("| %-6s | %-25s | %-18s | %-16s |\n", id, nama, telp, tier);
            totalMember++;
        }
    }

    fclose(file);

    if (totalMember == 0)
    {
        printf("  Belum ada data member.\n");
    }

    printf("------------------------------------------------------------------------------\n");
    printf("Total Member: %d\n", totalMember);
    printf("==============================================================================\n");
    printf("\nTekan Enter untuk melanjutkan...");
    getchar();
}

void editMember()
{
    system("cls");
    printf("========================================\n");
    printf("           EDIT DATA MEMBER\n");
    printf("========================================\n");

    FILE *file = fopen("member.txt", "r");
    if (file == NULL)
    {
        printf("Belum ada data member.\n");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        return;
    }

    char cariID[10];
    printf("Masukkan ID Member yang ingin diedit (contoh: M001): ");
    fgets(cariID, sizeof(cariID), stdin);
    if (strchr(cariID, '\n') == NULL)
    {
        while (getchar() != '\n')
            ;
    }
    cariID[strcspn(cariID, "\n")] = '\0';

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL)
    {
        fclose(file);
        error("Gagal membuat file sementara.");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        return;
    }

    char baris[256];
    int ditemukan = 0;

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        char salinan[256];
        strcpy(salinan, baris);

        baris[strcspn(baris, "\n")] = '\0';
        char *id = strtok(baris, "|");
        char *nama = strtok(NULL, "|");
        char *telp = strtok(NULL, "|");
        char *tier = strtok(NULL, "|");

        if (id && nama && telp && tier && strcmp(id, cariID) == 0)
        {
            ditemukan = 1;
            printf("\nData lama: %s | %s | %s\n", nama, telp, tier);
            printf("Masukkan data baru:\n");

            char namaBaru[50];
            inputNama(namaBaru);

            char teleponBaru[15];
            inputTelepon(teleponBaru);

            char tierBaru[20];
            menuPilihTier();
            pilihTier(tierBaru);

            fprintf(temp, "%s|%s|%s|%s\n", id, namaBaru, teleponBaru, tierBaru);
        }
        else
        {
            fputs(salinan, temp);
        }
    }

    fclose(file);
    fclose(temp);

    if (ditemukan)
    {
        remove("member.txt");
        rename("temp.txt", "member.txt");
        printf("\nData member %s berhasil diperbarui.\n", cariID);
    }
    else
    {
        remove("temp.txt");
        error("ID Member tidak ditemukan.");
    }

    printf("\nTekan Enter untuk kembali...");
    getchar();
}

void hapusMember()
{
    system("cls");
    printf("========================================\n");
    printf("             HAPUS MEMBER\n");
    printf("========================================\n");

    FILE *file = fopen("member.txt", "r");
    if (file == NULL)
    {
        printf("Belum ada data member.\n");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        return;
    }

    char cariID[10];
    printf("Masukkan ID Member yang ingin dihapus (contoh: M001): ");
    fgets(cariID, sizeof(cariID), stdin);
    if (strchr(cariID, '\n') == NULL)
    {
        while (getchar() != '\n')
            ;
    }
    cariID[strcspn(cariID, "\n")] = '\0';

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL)
    {
        fclose(file);
        error("Gagal membuat file sementara.");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        return;
    }

    char baris[256];
    int ditemukan = 0;

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        char salinan[256];
        strcpy(salinan, baris);

        baris[strcspn(baris, "\n")] = '\0';
        char *id = strtok(baris, "|");

        if (id && strcmp(id, cariID) == 0)
        {
            ditemukan = 1;
            continue;
        }

        fputs(salinan, temp);
    }

    fclose(file);
    fclose(temp);

    if (ditemukan)
    {
        remove("member.txt");
        rename("temp.txt", "member.txt");
        printf("\nMember %s berhasil dihapus.\n", cariID);
    }
    else
    {
        remove("temp.txt");
        error("ID Member tidak ditemukan.");
    }

    printf("\nTekan Enter untuk kembali...");
    getchar();
}