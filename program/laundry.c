#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct
{
    char id[5];
    char nama[61];
    char telepon[14];
    int Layanan;
    int berat;
    float biaya;
    float diskon;
    float biayaFinal;
} transaksi;

void menuUtama();

void keluarProgram();

void error(char pesan[]);

void pilihMenu();

void menuInputTransaksi();

int jumlahInputTransaksi();

int pengulanganInputTransaksi(int jumlahInput);

void tipePelanggan();

int pilihTipePelanggan();

void ambilTanggal(char tanggal[11]);

int inputPelangganMember();

int pilihMember(char idMember[5]);

int getNamaMember(char idMember[5], char nama[61]);

int getTeleponMember(char idMember[5], char telepon[14]);

int getTierMember(char idMember[5], char tier[20]);

void cekDiskonMember(int berat, char tier[20], float *diskon);

int inputPelanggan();

int ambilID();

void buatID(char id[5]);

void tulisUlangID(int idTerakhir);

int tampilanPilihMember(char idMember[5]);

int validasiKetersediaanMember();

void inputNama(char nama[61]);

void inputTelepon(char telepon[14]);

void menuPilihLayanan();

void pilihLayanan(int *layanan);

void namaLayanan(int layanan, char nama[13]);

void inputBerat(int *berat);

void cekDiskon(int berat, float *diskon);

void biayaAwal(int berat, int layanan, float *biayaAwal);

void biayaFinal(float diskon, float biayaAwal, float *biayaFinal);

int simpanTransaksi(transaksi data, char tanggal[11]);

// Validasi (Nabhan)
int validasiPilihan(int pilihan, int batas);

int validasiNama(char nama[61]);

int validasiTelepon(char telepon[14]);

void validasiBerat(int hasil, int *berat);

// Cetak Data (Rafael)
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

// Cari Transaksi (Opsi 3)

void keHurufKecil(char asal[], char hasil[]);

void inputKataKunci(char kataKunci[61]);

void prosesCariTransaksi(char kataKunci[61]);

void cariTransaksiBerdasarkanNama();

// Kelola Member (Arsya)

void menuKelolaMember();

int ambilIDMember();

void buatIDMember(char id[5]);
int tulisUlangIDMember(int idTerakhir);
void tambahMember();

void tampilkanMember(int jeda);

void editMember();

void hapusMember();

void menuPilihTier();

void pilihTier(char tier[20]);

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

    if (!validasiPilihan(pilihan, 6))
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
        return 0;
    }

    char tanggal[11];
    ambilTanggal(tanggal);

    printf("\nTransaksi dibuat pada tanggal: %s\n", tanggal);

    if (!getNamaMember(idMember, data.nama))
    {
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    if (!getTeleponMember(idMember, data.telepon))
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
    printf("Nama    : %s\n", data.nama);
    printf("Telepon : %s\n", data.telepon);
    printf("Tier    : %s\n", tier);

    menuPilihLayanan();
    pilihLayanan(&data.Layanan);

    inputBerat(&data.berat);

    cekDiskonMember(data.berat, tier, &data.diskon);

    biayaAwal(data.berat, data.Layanan, &data.biaya);

    biayaFinal(data.diskon, data.biaya, &data.biayaFinal);

    buatID(data.id);

    if (data.id[0] == '\0')
    {
        error("ID transaksi tidak dapat dibuat.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    if (!simpanTransaksi(data, tanggal))
    {
        return 0;
    }

    printf("Tier: %s\n", tier);
    return 1;
}

int getNamaMember(char idMember[5], char nama[61])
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
            if (strlen(namaMember) > 60)
            {
                fclose(file);
                error("Nama member melebihi 60 karakter.");
                return 0;
            }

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
        baris[strcspn(baris, "\n")] = '\0';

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
        baris[strcspn(baris, "\r\n")] = '\0';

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

void cekDiskonMember(int berat, char tier[20], float *diskon)
{
    float diskonBerat = 0;
    cekDiskon(berat, &diskonBerat);

    float diskonTier = 0;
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
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    return simpanTransaksi(data, tanggal);
}

int simpanTransaksi(transaksi data, char tanggal[11])
{
    char layanan[13];
    namaLayanan(data.Layanan, layanan);

    FILE *file = fopen("data.txt", "a");
    if (file == NULL)
    {
        error("Gagal membuka file data.txt.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    int hasil = fprintf(file, "%s|%s|%s|%s|%d|%.0f|%s\n", data.id, data.nama, data.telepon, layanan, data.berat, data.biayaFinal, tanggal);
    int tutup = fclose(file);
    if (hasil < 0 || tutup != 0)
    {
        error("Transaksi gagal disimpan.");
        printf("Tekan Enter untuk melanjutkan...");
        getchar();
        return 0;
    }

    printf("\nTransaksi berhasil disimpan!\n");
    printf("ID: %s | Diskon: %.0f%% | Total Bayar: Rp %.0f\n", data.id, data.diskon, data.biayaFinal);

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

void inputNama(char nama[61])
{
    printf("\nMasukkan nama: ");
    fgets(nama, 61, stdin);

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
        *diskon = 10;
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

int validasiNama(char nama[61])
{
    if (strchr(nama, '\n') == NULL)
    {
        int karakter = getchar();

        if (karakter != '\n')
        {
            while (karakter != '\n')
            {
                karakter = getchar();
            }

            error("Nama maksimal 60 karakter.");
            return 0;
        }
    }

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
    else if (strspn(nama, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ \n") != strlen(nama))
    {
        error("Nama hanya boleh berisi huruf dan spasi.");
        return 0;
    }
    else
    {
        return 1;
    }
}

int validasiTelepon(char telepon[14])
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
    int karakter = getchar();

    if (karakter != '\n')
    {
        hasil = 0;

        while (karakter != '\n')
        {
            karakter = getchar();
        }
    }

    if (hasil != 1)
    {
        error("Berat harus berupa bilangan bulat.");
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
    while (asal[i] != '\0' && i < 60)
    {
        hasil[i] = tolower((unsigned char)asal[i]);
        i++;
    }
    hasil[i] = '\0';
}

void inputKataKunci(char kataKunci[61])
{
    while (1)
    {
        system("cls");
        printf("========================================\n");
        printf("        APLIKASI LAUNDRY CRIWMET\n");
        printf("    ---[ CARI TRANSAKSI PELANGGAN ]---\n");
        printf("========================================\n");
        printf("Masukkan nama pelanggan yang dicari: ");
        fgets(kataKunci, 61, stdin);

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

void prosesCariTransaksi(char kataKunci[61])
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

    char kataKunciKecil[61];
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
        char *tanggalStr = strtok(NULL, "|");

        if (tanggalStr == NULL)
        {
            tanggalStr = "-";
        }

        if (id && nama && telp && layanan && beratStr && biayaStr)
        {
            char namaKecil[61];
            keHurufKecil(nama, namaKecil);

            if (strstr(namaKecil, kataKunciKecil) != NULL)
            {
                cetakSatuBaris(id, nama, telp, layanan, beratStr, biayaStr, tanggalStr);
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
    char kataKunci[61];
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

void buatIDMember(char id[5])
{
    int idTerakhir = ambilIDMember();

    if (idTerakhir < 0 || idTerakhir >= 999)
    {
        id[0] = '\0';
        return;
    }

    idTerakhir++;

    if (!tulisUlangIDMember(idTerakhir))
    {
        id[0] = '\0';
        return;
    }

    sprintf(id, "M%03d", idTerakhir);
}

int tulisUlangIDMember(int idTerakhir)
{
    FILE *file = fopen("lastMemberID.txt", "w");

    if (file == NULL)
    {
        return 0;
    }

    int hasil = fprintf(file, "%d", idTerakhir);
    int tutup = fclose(file);

    if (hasil < 0 || tutup != 0)
    {
        return 0;
    }

    return 1;
}

void tambahMember()
{
    system("cls");
    printf("========================================\n");
    printf("         DAFTAR MEMBER BARU\n");
    printf("========================================\n");

    char nama[61];
    inputNama(nama);

    char telepon[14];
    inputTelepon(telepon);

    char tier[20];
    menuPilihTier();
    pilihTier(tier);

    char id[5] = "";
    buatIDMember(id);

    if (id[0] == '\0')
    {
        error("ID member tidak dapat dibuat.");
        printf("\nTekan Enter untuk kembali...");
        getchar();
        return;
    }

    FILE *file = fopen("member.txt", "a");
    if (file == NULL)
    {
        error("Gagal membuka file member.txt.");
    }
    else
    {
        int hasil = fprintf(file, "%s|%s|%s|%s\n", id, nama, telepon, tier);
        int tutup = fclose(file);

        if (hasil < 0 || tutup != 0)
        {
            error("Data member gagal disimpan.");
        }
        else
        {
            printf("\nMember berhasil didaftarkan!\n");
            printf("ID: %s | Tier: %s\n", id, tier);
        }
    }

    printf("\nTekan Enter untuk kembali...");
    getchar();
}

void tampilkanMember(int jeda)
{
    system("cls");
    printf("==============================================================================\n");
    printf("                        === DAFTAR MEMBER CRIWMET ===\n");
    printf("==============================================================================\n");

    FILE *file = fopen("member.txt", "r");

    if (file == NULL)
    {
        printf("  Belum ada data member (file 'member.txt' belum ada).\n");
        printf("==============================================================================\n");

        if (jeda == 1)
        {
            printf("\nTekan Enter untuk kembali...");
            getchar();
        }

        return;
    }

    printf("| %-6s | %-25s | %-18s | %-16s |\n", "ID", "Nama Member", "No. Telepon", "Tier");
    printf("------------------------------------------------------------------------------\n");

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
        char *tier = strtok(NULL, "|");

        if (id && nama && telp && tier)
        {
            printf("| %-6.6s | %-25.25s | %-18.18s | %-16.16s |\n", id, nama, telp, tier);
            totalMember++;
        }
    }

    fclose(file);

    if (totalMember == 0)
    {
        printf("  Belum ada data member.\n");
    }

    printf("------------------------------------------------------------------------------------------------\n");
    printf("Total Member: %d\n", totalMember);
    printf("==============================================================================\n");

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
    int gagalTulis = 0;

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

            char namaBaru[61];
            inputNama(namaBaru);

            char teleponBaru[14];
            inputTelepon(teleponBaru);

            char tierBaru[20];
            menuPilihTier();
            pilihTier(tierBaru);

            if (fprintf(temp, "%s|%s|%s|%s\n", id, namaBaru, teleponBaru, tierBaru) < 0)
            {
                gagalTulis = 1;
                break;
            }
        }
        else
        {
            if (fputs(salinan, temp) == EOF)
            {
                gagalTulis = 1;
                break;
            }
        }
    }

    fclose(file);
    if (fclose(temp) != 0)
    {
        gagalTulis = 1;
    }

    if (gagalTulis)
    {
        remove("temp.txt");
        error("Gagal menulis data member ke file sementara.");
    }
    else if (ditemukan)
    {
        remove("member.bak");

        if (rename("member.txt", "member.bak") != 0)
        {
            remove("temp.txt");
            error("Gagal mencadangkan file member.txt.");
        }
        else if (rename("temp.txt", "member.txt") != 0)
        {
            rename("member.bak", "member.txt");
            remove("temp.txt");
            error("Gagal memperbarui file member.txt.");
        }
        else
        {
            remove("member.bak");
            printf("\nData member %s berhasil diperbarui.\n", cariID);
        }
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
    int gagalTulis = 0;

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

        if (fputs(salinan, temp) == EOF)
        {
            gagalTulis = 1;
            break;
        }
    }

    fclose(file);
    if (fclose(temp) != 0)
    {
        gagalTulis = 1;
    }

    if (gagalTulis)
    {
        remove("temp.txt");
        error("Gagal menulis data member ke file sementara.");
    }
    else if (ditemukan)
    {
        remove("member.bak");

        if (rename("member.txt", "member.bak") != 0)
        {
            remove("temp.txt");
            error("Gagal mencadangkan file member.txt.");
        }
        else if (rename("temp.txt", "member.txt") != 0)
        {
            rename("member.bak", "member.txt");
            remove("temp.txt");
            error("Gagal memperbarui file member.txt.");
        }
        else
        {
            remove("member.bak");
            printf("\nMember %s berhasil dihapus.\n", cariID);
        }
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
