#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct
{
    char id[5];
    char nama[50];
    char telepon[14];
    int Layanan;
    int berat;
    float biaya;
    float diskon;
    float biayaFinal;
} transaksi;

void menuUtama(); // Tampilkan Menu Utama

void keluarProgram(); // Tampilkan pesan error untuk opsi

void error(char pesan[]);

void pilihMenu();

void menuInputTransaksi();

int jumlahInputTransaksi();

void pengulanganInputTransaksi(int jumlahInput);

void tipePelanggan();

int pilihTipePelanggan();

void ambilTanggal(char tanggal[11]);

int inputPelangganMember();

int pilihMember(char idMember[5]);

int getNamaMember(char idMember[5], char nama[50]);

int getTeleponMember(char idMember[5], char telepon[14]);

void cekDiskonMember(int berat, float *diskon);

void inputPelanggan();

int ambilID();

void buatID(char id[5]);

void tulisUlangID(int idTerakhir);

int tampilanPilihMember(char idMember[5]);

int validasiKetersediaanMember();

void inputNama(char nama[50]);

void inputTelepon(char telepon[14]);

void menuPilihLayanan();

void pilihLayanan(int *layanan);

void namaLayanan(int layanan, char nama[13]);

void inputBerat(int *berat);

void cekDiskon(int berat, float *diskon);

void biayaAwal(int berat, int layanan, float *biayaAwal);

void biayaFinal(float diskon, float biayaAwal, float *biayaFinal);

void simpanTransaksi(transaksi data, char tanggal[11]);

int validasiPilihan(int pilihan, int batas);

int validasiNama(char nama[50]);

int validasiTelepon(char telepon[15]);

void validasiBerat(int hasil, int *berat);

// Prototipe Cetak Data (Opsi 2 - Modular)
void tampilkanMenuCetakData();

void menuCetakData();

void cetakHeaderLaporan(char subJudul[]);

void cetakHeaderTabel();

void cetakSatuBaris(char id[], char nama[], char telp[], char layanan[], char berat[], char biaya[], char tanggal[]);

void cetakRingkasanLaporan(int totalTransaksi, int totalBerat, long long totalPendapatan);

void tampilkanSemuaTransaksi();

void filterJenisLayanan();

void tampilkanTransaksi(char filterLayanan[]);

void tampilkanRingkasanRekapitulasi();

// Prototipe Kelola Member (Opsi 4 - Arsya)
void menuKelolaMember();

int ambilIDMember();

void buatIDMember(char id[5]);

void tulisUlangIDMember(int idTerakhir);

void tambahMember();

void tampilkanMember(int jeda);

void editMember();

void hapusMember();

void laporanPendapatanBulanan();

int inputPeriode(char periode[20]);

int validasiPeriode(char periode[]);

int bacaTransaksi(FILE *file, char baris[256], char *kolom[7]);

int cekPeriode(char tanggal[], char periode[]);

void hitungRekapitulasi(char berat[], char biaya[], int *totalTransaksi, int *totalBerat, long long *totalPendapatan);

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
    printf("5. Pendapatan Bulanan\n");
    printf("6. Keluar Program\n");
    printf("========================================\n");
    printf("Pilih menu (1-6): ");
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
    int pilihan;

    scanf("%d", &pilihan);
    getchar();

    if (!validasiPilihan(pilihan, 6))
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
        menuKelolaMember();
    }
    else if (pilihan == 5)
    {
        laporanPendapatanBulanan();
    }
    else if (pilihan == 6)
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

        if (!pilihTipePelanggan())
        {
            return;
        }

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

int pilihTipePelanggan()
{
    int pilihan;

    scanf("%d", &pilihan);
    getchar();

    if (!validasiPilihan(pilihan, 3))
    {
        return 1;
    }
    else if (pilihan == 1)
    {
        return inputPelangganMember();
    }
    else if (pilihan == 2)
    {
        inputPelanggan();
    }
    else if (pilihan == 3)
    {
        return 0;
    }

    return 1;
}

void ambilTanggal(char tanggal[11])
{
    time_t sekarang = time(NULL);

    strftime(tanggal, 11, "%d/%m/%Y", localtime(&sekarang));
}

int inputPelangganMember()
{
    transaksi data = {0};
    char idMember[5];

    if (!tampilanPilihMember(idMember))
    {
        printf("\nTekan Enter untuk kembali...");
        getchar();

        tipePelanggan();
        return pilihTipePelanggan();
    }

    char tanggal[11];
    ambilTanggal(tanggal);

    printf("\nTransaksi dibuat pada tanggal: %s\n", tanggal);

    if (!getNamaMember(idMember, data.nama))
    {
        return 1;
    }

    if (!getTeleponMember(idMember, data.telepon))
    {
        return 1;
    }

    menuPilihLayanan();
    pilihLayanan(&data.Layanan);

    inputBerat(&data.berat);

    cekDiskonMember(data.berat, &data.diskon);

    biayaAwal(data.berat, data.Layanan, &data.biaya);

    biayaFinal(data.diskon, data.biaya, &data.biayaFinal);

    buatID(data.id);

    if (data.id[0] == '\0')
    {
        error("ID transaksi tidak dapat dibuat.");
        return 1;
    }

    simpanTransaksi(data, tanggal);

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

int getTeleponMember(char idMember[5], char telepon[14])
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
        baris[strcspn(baris, "\r\n")] = '\0';

        char *id = strtok(baris, "|");
        strtok(NULL, "|");
        char *teleponMember = strtok(NULL, "|");

        if (id && teleponMember && strcmp(id, idMember) == 0)
        {
            if (strlen(teleponMember) > 13)
            {
                fclose(file);
                error("Nomor telepon member melebihi 13 digit.");
                return 0;
            }

            strcpy(telepon, teleponMember);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    error("Member tidak ditemukan.");
    return 0;
}

void cekDiskonMember(int berat, float *diskon)
{
}

void inputPelanggan()
{ // Modular InputPelanggan
    system("cls");

    transaksi data = {0};

    char tanggal[11];
    ambilTanggal(tanggal);

    printf("Transaksi dibuat pada tanggal: %s\n", tanggal);

    inputNama(data.nama);

    inputTelepon(data.telepon);

    menuPilihLayanan();
    pilihLayanan(&data.Layanan);

    inputBerat(&data.berat);

    cekDiskon(data.berat, &data.diskon);

    biayaAwal(data.berat, data.Layanan, &data.biaya);

    biayaFinal(data.diskon, data.biaya, &data.biayaFinal);

    buatID(data.id);

    if (data.id[0] == '\0')
    {
        error("ID transaksi tidak dapat dibuat.");
        return;
    }

    simpanTransaksi(data, tanggal);
}

void simpanTransaksi(transaksi data, char tanggal[11])
{
    char layanan[13];
    namaLayanan(data.Layanan, layanan);

    FILE *file = fopen("data.txt", "a");
    if (file != NULL)
    {
        fprintf(file, "%s|%s|%s|%s|%d|%.0f|%s\n", data.id, data.nama, data.telepon, layanan, data.berat, data.biayaFinal, tanggal);
        fclose(file);
    }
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

void inputTelepon(char telepon[14]) // Parameter Input/Output
{
    char input[15];

    printf("\nMasukkan nomor telepon: ");

    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        telepon[0] = '\0';
        return;
    }

    if (strchr(input, '\n') == NULL)
    {
        int karakter;

        while ((karakter = getchar()) != '\n' && karakter != EOF)
        {
        }
    }

    input[strcspn(input, "\n")] = '\0';

    if (!validasiTelepon(input))
    {
        inputTelepon(telepon);
    }
    else
    {
        strcpy(telepon, input);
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

void pilihLayanan(int *layanan) // Parameter Output
{
    int pilihan = 0;

    scanf("%d", &pilihan);
    getchar();

    if (!validasiPilihan(pilihan, 3))
    {
        menuPilihLayanan();
        pilihLayanan(layanan);
    }
    else
    {
        *layanan = pilihan;
    }
}

void namaLayanan(int layanan, char nama[13])
{
    if (layanan == 1)
    {
        strcpy(nama, "Cuci Kering");
    }
    else if (layanan == 2)
    {
        strcpy(nama, "Cuci Setrika");
    }
    else if (layanan == 3)
    {
        strcpy(nama, "Express");
    }
    else
    {
        nama[0] = '\0';
    }
}

void inputBerat(int *berat)
{
    printf("\nMasukkan berat cucian: ");

    int hasil = scanf("%d", berat);
    validasiBerat(hasil, berat);
}

void biayaAwal(int berat, int layanan, float *biayaAwal)
{
    if (layanan == 1)
    {
        *biayaAwal = 5000.0f * berat;
    }
    else if (layanan == 2)
    {
        *biayaAwal = 7000.0f * berat;
    }
    else if (layanan == 3)
    {
        *biayaAwal = 10000.0f * berat;
    }
}

void cekDiskon(int berat, float *diskon)
{
    if (berat > 5)
    {
        *diskon = 10; // persen
    }
    else
    {
        *diskon = 0;
    }
}

void biayaFinal(float diskon, float biayaAwal, float *biayaFinal)
{
    *biayaFinal = biayaAwal - (biayaAwal * diskon / 100);
}
// Modular InputPelanggan Sampai Sini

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
    if (telepon[0] == '\0')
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
    else if (strspn(telepon, "0123456789") != strlen(telepon))
    {
        error("Nomor telepon hanya boleh berisi angka.");
        return 0;
    }
    else if (strlen(telepon) < 10 || strlen(telepon) > 13)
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
    }
    else if (*berat <= 0)
    {
        error("Berat harus lebih dari 0.");
    }
}

int tampilanPilihMember(char idMember[5])
{
    if (!validasiKetersediaanMember())
    {
        return 0;
    }

    tampilkanMember(0);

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
        baris[strcspn(baris, "\r\n")] = '\0';

        char *id = strtok(baris, "|");
        char *nama = strtok(NULL, "|");
        char *telepon = strtok(NULL, "|");

        if (id && nama && telepon)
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
    int pilihan;

    printf("Pilih ID Member: ");

    if (scanf("%d", &pilihan) != 1)
    {
        error("Masukan harus berupa angka.");
        return 0;
    }

    getchar();

    if (!validasiPilihan(pilihan, ambilIDMember()))
    {
        return 0;
    }

    sprintf(idMember, "M%03d", pilihan);

    return 1;
}

// ========================================
// MODUL CETAK DATA (Opsi 2 - Rafael)
// ========================================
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
            system("cls");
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
    int spasi = (113 - (int)strlen(subJudul)) / 2;
    system("cls");
    printf("=================================================================================================================\n");
    printf("                                         === LAPORAN LAUNDRY CRIWMET ===                                         \n");
    printf("%*s%s\n", spasi, "", subJudul);
    printf("=================================================================================================================\n");
}

void cetakHeaderTabel()
{
    printf("+--------+------------------------+-----------------+----------------+------------+----------------+------------+\n");
    printf("| %-6s | %-22s | %-15s | %-14s | %10s | %14s | %-10s |\n", "ID", "Nama Pelanggan", "No. Telepon", "Jenis Layanan", "Berat", "Total Biaya", "Tanggal");
    printf("+--------+------------------------+-----------------+----------------+------------+----------------+------------+\n");
}

void cetakSatuBaris(char id[], char nama[], char telp[], char layanan[], char berat[], char biaya[], char tanggal[])
{
    printf("| %-6.6s | %-22.22s | %-15.15s | %-14.14s | %7s kg | Rp %11s | %-10.10s |\n",
           id, nama, telp, layanan, berat, biaya, tanggal);
}

void cetakRingkasanLaporan(int totalTransaksi, int totalBerat, long long totalPendapatan)
{
    printf("-----------------------------------------------------------------------------------------------------------------\n");
    printf("Total Transaksi     : %d\n", totalTransaksi);
    printf("Total Berat Laundry : %d kg\n", totalBerat);
    printf("Total Pendapatan    : Rp %lld\n", totalPendapatan);
    printf("=================================================================================================================\n");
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

    int pilihan;
    pilihLayanan(&pilihan);

    char layanan[13];
    namaLayanan(pilihan, layanan);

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
        char *tanggalStr = strtok(NULL, "|");

        if (tanggalStr == NULL)
        {
            tanggalStr = "-";
        }

        if (id && nama && telp && layanan && beratStr && biayaStr)
        {
            if (filterLayanan[0] != '\0' && strcmp(layanan, filterLayanan) != 0)
            {
                continue;
            }

            cetakSatuBaris(id, nama, telp, layanan, beratStr, biayaStr, tanggalStr);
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

// ========================================
// MODUL KELOLA MEMBER (Opsi 4 - Arsya)
// ========================================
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
            tampilkanMember(1);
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

    char id[5];
    buatIDMember(id);

    FILE *file = fopen("member.txt", "a");
    if (file == NULL)
    {
        error("Gagal membuka file member.txt.");
    }
    else
    {
        fprintf(file, "%s|%s|%s\n", id, nama, telepon);
        fclose(file);
        printf("\nMember berhasil didaftarkan dengan ID: %s\n", id);
    }

    printf("\nTekan Enter untuk kembali...");
    getchar();
}

void tampilkanMember(int jeda)
{
    system("cls");
    printf("============================================================\n");
    printf("               === DAFTAR MEMBER CRIWMET ===\n");
    printf("============================================================\n");

    FILE *file = fopen("member.txt", "r");

    if (file == NULL)
    {
        printf("  Belum ada data member (file 'member.txt' belum ada).\n");
        printf("============================================================\n");

        if (jeda == 1)
        {
            printf("\nTekan Enter untuk kembali...");
            getchar();
        }

        return;
    }

    printf("| %-6s | %-25s | %-18s |\n",
           "ID", "Nama Member", "No. Telepon");
    printf("------------------------------------------------------------\n");

    char baris[256];
    int totalMember = 0;

    while (fgets(baris, sizeof(baris), file) != NULL)
    {
        baris[strcspn(baris, "\r\n")] = '\0';

        if (baris[0] == '\0')
        {
            continue;
        }

        char *id = strtok(baris, "|");
        char *nama = strtok(NULL, "|");
        char *telp = strtok(NULL, "|");

        if (id && nama && telp)
        {
            printf("| %-6.6s | %-25.25s | %-18.18s |\n",
                   id, nama, telp);
            totalMember++;
        }
    }

    fclose(file);

    if (totalMember == 0)
    {
        printf("  Belum ada data member.\n");
    }

    printf("------------------------------------------------------------\n");
    printf("Total Member: %d\n", totalMember);
    printf("============================================================\n");

    if (jeda == 1)
    {
        printf("\nTekan Enter untuk kembali...");
        getchar();
    }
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
    cariID[strcspn(cariID, "\r\n")] = '\0';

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

        baris[strcspn(baris, "\r\n")] = '\0';
        char *id = strtok(baris, "|");
        char *nama = strtok(NULL, "|");
        char *telp = strtok(NULL, "|");

        if (id && nama && telp && strcmp(id, cariID) == 0)
        {
            ditemukan = 1;
            printf("\nData lama -> Nama: %s | Telepon: %s\n", nama, telp);
            printf("Masukkan data baru:\n");

            char namaBaru[50];
            inputNama(namaBaru);

            char teleponBaru[15];
            inputTelepon(teleponBaru);

            fprintf(temp, "%s|%s|%s\n", id, namaBaru, teleponBaru);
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
    cariID[strcspn(cariID, "\r\n")] = '\0';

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

        baris[strcspn(baris, "\r\n")] = '\0';
        char *id = strtok(baris, "|");

        if (id && strcmp(id, cariID) == 0)
        {
            ditemukan = 1;
            continue; // Lewati baris ini agar terhapus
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

int inputPeriode(char periode[20])
{
    do
    {
        printf("Masukkan periode laporan (MM/YYYY): ");

        if (fgets(periode, 20, stdin) == NULL)
        {
            return 0;
        }

        periode[strcspn(periode, "\r\n")] = '\0';
    } while (!validasiPeriode(periode));

    return 1;
}

int validasiPeriode(char periode[])
{
    if (strlen(periode) != 7 || periode[2] != '/')
    {
        error("Format periode harus MM/YYYY.");
        return 0;
    }
    else if (strspn(periode, "0123456789") != 2 || strspn(periode + 3, "0123456789") != 4)
    {
        error("Bulan dan tahun harus berupa angka.");
        return 0;
    }
    else if (atoi(periode) < 1 || atoi(periode) > 12)
    {
        error("Bulan tidak valid.");
        return 0;
    }
    else
    {
        return 1;
    }
}

int bacaTransaksi(FILE *file, char baris[256], char *kolom[7])
{
    while (fgets(baris, 256, file) != NULL)
    {
        baris[strcspn(baris, "\r\n")] = '\0';

        kolom[0] = strtok(baris, "|");
        kolom[1] = strtok(NULL, "|");
        kolom[2] = strtok(NULL, "|");
        kolom[3] = strtok(NULL, "|");
        kolom[4] = strtok(NULL, "|");
        kolom[5] = strtok(NULL, "|");
        kolom[6] = strtok(NULL, "|");

        if (kolom[0] && kolom[1] && kolom[2] && kolom[3] && kolom[4] && kolom[5] && kolom[6])
        {
            return 1;
        }
    }

    return 0;
}

int cekPeriode(char tanggal[], char periode[])
{
    return strlen(tanggal) == 10 && strcmp(tanggal + 3, periode) == 0;
}

void hitungRekapitulasi(char berat[], char biaya[], int *totalTransaksi, int *totalBerat, long long *totalPendapatan)
{
    (*totalTransaksi)++;
    *totalBerat += atoi(berat);
    *totalPendapatan += atoll(biaya);
}

void laporanPendapatanBulanan()
{
    char periode[20];

    system("cls");

    if (!inputPeriode(periode))
    {
        return;
    }

    char subJudul[60];
    sprintf(subJudul, "Laporan Pendapatan Bulanan: %s", periode);

    cetakHeaderLaporan(subJudul);

    FILE *file = fopen("data.txt", "r");

    if (file == NULL)
    {
        error("File data transaksi tidak ditemukan.");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        return;
    }

    cetakHeaderTabel();

    char baris[256];
    char *kolom[7];
    int totalTransaksi = 0;
    int totalBerat = 0;
    long long totalPendapatan = 0;

    while (bacaTransaksi(file, baris, kolom))
    {
        if (cekPeriode(kolom[6], periode))
        {
            cetakSatuBaris(kolom[0], kolom[1], kolom[2], kolom[3], kolom[4], kolom[5], kolom[6]);
            hitungRekapitulasi(kolom[4], kolom[5], &totalTransaksi, &totalBerat, &totalPendapatan);
        }
    }

    fclose(file);

    if (totalTransaksi == 0)
    {
        printf("Belum ada transaksi pada periode %s.\n", periode);
    }

    cetakRingkasanLaporan(totalTransaksi, totalBerat, totalPendapatan);

    printf("\nTekan Enter untuk kembali...");
    getchar();
}
