#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define JUMLAH_LANTAI 2
#define PETAK_MOBIL_PER_LANTAI 8
#define PETAK_MOTOR_PER_LANTAI 4
#define PETAK_PER_LANTAI (PETAK_MOBIL_PER_LANTAI + PETAK_MOTOR_PER_LANTAI)
#define JUMLAH_PETAK (JUMLAH_LANTAI * PETAK_PER_LANTAI)
#define UKURAN_PLAT 11
#define MAKS_RIWAYAT 20

typedef struct {
    char plat[UKURAN_PLAT];
    int petak;
    int menit;
    int biaya;
    long long masuk;
    long long keluar;
} CatatanKeluar;

/* Satu baris daftar menyimpan satu plat. String kosong berarti petak kosong. */

/* === E: TARIF ========================================================== */

/* Tagih minimal satu jam dan bulatkan sisa menit ke jam berikutnya. */
int hitung_tarif(int menit, int tarif_per_jam)
{
    int jam;

    if (menit < 0)
        return -1;
    if (tarif_per_jam != 2000 && tarif_per_jam != 5000)
        return -1;

    jam = menit / 60;
    if (menit % 60 != 0)
        jam++;
    if (jam == 0)
        jam = 1;
    if (jam > INT_MAX / tarif_per_jam)
        return -1;

    return jam * tarif_per_jam;
}

/* === D: DENAH DAN PENCARIAN ============================================ */
/* Indeks petak dikelompokkan per lantai, mobil sebelum motor. */

char kode_huruf_petak(int petak)
{
    return petak % PETAK_PER_LANTAI < PETAK_MOBIL_PER_LANTAI ? 'A' : 'B';
}

int kode_nomor_petak(int petak)
{
    int posisi = petak % PETAK_PER_LANTAI;
    if (kode_huruf_petak(petak) == 'B')
        posisi -= PETAK_MOBIL_PER_LANTAI;
    return (petak / PETAK_PER_LANTAI + 1) * 10 + posisi + 1;
}

const char *jenis_petak(int petak)
{
    return kode_huruf_petak(petak) == 'A' ? "Mobil" : "Motor";
}

/* Mulai dari indeks 0. Hasil -1 berarti plat tidak ditemukan. */
int cari_plat(char daftar[][UKURAN_PLAT], const char plat[], int petak)
{
    if (petak >= JUMLAH_PETAK)
        return -1;

    if (daftar[petak][0] != '\0' && strcmp(daftar[petak], plat) == 0)
        return petak;

    return cari_plat(daftar, plat, petak + 1);
}

static int hitung_petak_kosong(char daftar[][UKURAN_PLAT], int awal, int jumlah)
{
    int kosong = 0;
    for (int petak = awal; petak < awal + jumlah; petak++) {
        if (daftar[petak][0] == '\0')
            kosong++;
    }
    return kosong;
}

/* Gambar satu baris petak dengan kode dan status. */
static void tampilkan_baris_petak(char daftar[][UKURAN_PLAT], int awal, int jumlah)
{
    for (int baris = 0; baris < 4; baris++) {
        printf("  %c  ", baris == 1 ? '^' : '|');
        for (int kolom = 0; kolom < jumlah; kolom++) {
            int petak = awal + kolom;
            if (baris == 0 || baris == 3)
                printf("+-------");
            else if (baris == 1)
                printf("|  %c%d  ", kode_huruf_petak(petak), kode_nomor_petak(petak));
            else
                printf("| %-6s", daftar[petak][0] == '\0' ? "--" : "[XXXX]");
        }
        printf("%c  %c\n", baris == 0 || baris == 3 ? '+' : '|', baris == 1 ? 'v' : '|');
    }
}

/* Sambungkan kedua sisi denah dengan jalur selebar empat petak. */
static void tampilkan_jalur(const char *judul, const char *ujung, char arah)
{
    const int lebar_jalur = 37;
    printf("  +");
    int panjang = (int)strlen(judul);
    int sebelum = (lebar_jalur - panjang) / 2;
    for (int posisi = 0; posisi < sebelum; posisi++)
        putchar('-');
    fputs(judul, stdout);
    for (int posisi = sebelum + panjang; posisi < lebar_jalur; posisi++) {
        int penanda = posisi == lebar_jalur / 4 || posisi == 3 * lebar_jalur / 4;
        putchar(panjang == 0 && penanda ? arah : '-');
    }
    puts(ujung);
}

/* Kelompokkan petak agar denah tetap muat di terminal sempit. */
static void tampilkan_area(char daftar[][UKURAN_PLAT], int awal, int jumlah)
{
    const int petak_per_baris = 4;
    int kosong = hitung_petak_kosong(daftar, awal, jumlah);
    char label[32];
    snprintf(label, sizeof label, " Area %s | %d/%d kosong ",
             jenis_petak(awal), kosong, jumlah);
    tampilkan_jalur(label, "+", '>');
    for (int posisi = 0; posisi < jumlah; posisi += petak_per_baris) {
        if (posisi > 0)
            tampilkan_jalur("", "+", '>');
        int sisa = jumlah - posisi;
        tampilkan_baris_petak(daftar, awal + posisi,
                              sisa < petak_per_baris ? sisa : petak_per_baris);
    }
}

void tampilkan_denah(char daftar[][UKURAN_PLAT])
{
    for (int lantai = 0; lantai < JUMLAH_LANTAI; lantai++) {
        int awal = lantai * PETAK_PER_LANTAI;
        printf("\n          DENAH PARKIR | LANTAI %d\n\n", lantai + 1);
        tampilkan_jalur("", "+", '>');
        tampilkan_area(daftar, awal, PETAK_MOBIL_PER_LANTAI);
        tampilkan_jalur(lantai == 0 ? " Naik ke lantai 2 " : " Turun ke lantai 1 ",
                        lantai == 0 ? "+--^" : "+--v", '>');
        tampilkan_area(daftar, awal + PETAK_MOBIL_PER_LANTAI, PETAK_MOTOR_PER_LANTAI);
        if (lantai == 0)
            tampilkan_jalur(" Jalan keluar ", "+-->", '>');
        else
            tampilkan_jalur("", "+", '<');
    }
    puts("\nIndikator: [XXXX] terisi, -- kosong");
}

/* Urutkan indeks tanpa memindahkan kendaraan dari petak asal. */
static int urutkan_petak(char daftar[][UKURAN_PLAT], const long long masuk[],
                         int pilihan, int urutan[])
{
    int jumlah = 0;
    for (int petak = 0; petak < JUMLAH_PETAK; petak++) {
        if (!daftar[petak][0])
            continue;
        int posisi = jumlah;
        while (pilihan != 3 && posisi > 0) {
            int sebelumnya = urutan[posisi - 1];
            int pindah;
            if (pilihan == 2 && masuk[sebelumnya] != masuk[petak])
                pindah = masuk[petak] != 0 &&
                         (masuk[sebelumnya] == 0 || masuk[sebelumnya] > masuk[petak]);
            else
                pindah = strcmp(daftar[sebelumnya], daftar[petak]) > 0;
            if (!pindah)
                break;
            urutan[posisi--] = sebelumnya;
        }
        urutan[posisi] = petak;
        jumlah++;
    }
    return jumlah;
}

/* === C: MENU DAN TAMPILAN ============================================== */

/* Jam lokal mengikuti waktu sistem ditambah offset simulasi. */
static int format_waktu(long long nilai, char teks[20])
{
    time_t waktu = (time_t)nilai;
    struct tm *lokal = nilai > 0 && (long long)waktu == nilai ? localtime(&waktu) : NULL;
    if (lokal && strftime(teks, 20, "%Y-%m-%d %H:%M:%S", lokal))
        return 1;
    strcpy(teks, "-");
    return 0;
}

static long long waktu_simulasi(long long offset)
{
    long long sekarang = (long long)time(NULL);
    if (sekarang <= 0 || offset > LLONG_MAX - sekarang)
        return 0;
    return sekarang + offset;
}

enum { LEBAR_TEKS_MENU = 50 };

/* Judul dan kapasitas bisa diratakan ke tengah. */
static void cetak_baris_menu(const char *teks, int rata_tengah)
{
    int sisa = LEBAR_TEKS_MENU - (int)strlen(teks);
    int kiri = rata_tengah && sisa > 0 ? sisa / 2 : 0;
    printf("| %*s%-*s |\n", kiri, "", LEBAR_TEKS_MENU - kiri, teks);
}

static const char garis_menu[] = "+----------------------------------------------------+";

void tampilkan_menu(char daftar[][UKURAN_PLAT], long long offset)
{
    int kosong = hitung_petak_kosong(daftar, 0, JUMLAH_PETAK);
    int terisi = JUMLAH_PETAK - kosong;

    char ringkasan[80];
    snprintf(ringkasan, sizeof ringkasan, "Kapasitas: %d | Terisi: %d | Kosong: %d",
             JUMLAH_PETAK, terisi, kosong);
    const char *baris_menu[] = {
        "1. Masuk                 5. Riwayat",
        "2. Keluar                6. Daftar kendaraan",
        "3. Cari                  7. Majukan waktu",
        "4. Denah                 0. Tutup"
    };
    putchar('\n');
    puts(garis_menu);
    cetak_baris_menu("PARKIT", 1);
    cetak_baris_menu(ringkasan, 1);
    cetak_baris_menu("", 0);
    char jam[20];
    format_waktu(waktu_simulasi(offset), jam);
    snprintf(ringkasan, sizeof ringkasan, "Waktu simulasi: %s", jam);
    cetak_baris_menu(ringkasan, 0);
    for (int lantai = 0; lantai < JUMLAH_LANTAI; lantai++) {
        int awal = lantai * PETAK_PER_LANTAI;
        int mobil = PETAK_MOBIL_PER_LANTAI -
                    hitung_petak_kosong(daftar, awal, PETAK_MOBIL_PER_LANTAI);
        int motor = PETAK_MOTOR_PER_LANTAI -
                    hitung_petak_kosong(daftar, awal + PETAK_MOBIL_PER_LANTAI,
                                       PETAK_MOTOR_PER_LANTAI);
        snprintf(ringkasan, sizeof ringkasan,
                 "Lantai %d: %d/%d terisi (Mobil %d/%d, Motor %d/%d)",
                 lantai + 1, mobil + motor, PETAK_PER_LANTAI,
                 mobil, PETAK_MOBIL_PER_LANTAI, motor, PETAK_MOTOR_PER_LANTAI);
        cetak_baris_menu(ringkasan, 0);
    }
    puts(garis_menu);
    for (size_t baris = 0; baris < sizeof baris_menu / sizeof baris_menu[0]; baris++)
        cetak_baris_menu(baris_menu[baris], 0);
    puts(garis_menu);
}

/* Habiskan sisa input yang terlalu panjang agar tidak terbaca di prompt berikutnya. */
static int baca_baris(char teks[], size_t kapasitas)
{
    size_t panjang = 0;
    int karakter;
    int valid = 1;

    while ((karakter = getchar()) != EOF && karakter != '\n') {
        if (karakter == '\0' || panjang == kapasitas - 1)
            valid = 0;
        else
            teks[panjang++] = (char)karakter;
    }
    if (karakter == EOF && (panjang == 0 || ferror(stdin)))
        return 0;
    if (panjang > 0 && teks[panjang - 1] == '\r')
        panjang--;
    teks[panjang] = '\0';
    return valid ? 1 : -1;
}

/* EOF dianggap keluar. Pilihan yang tidak valid menghasilkan -1. */
int baca_pilihan(void)
{
    char masukan[4];
    printf("Pilihan (0-7): ");
    int hasil = baca_baris(masukan, sizeof masukan);
    if (hasil == 0)
        return 0;
    if (hasil == 1 && masukan[0] >= '0' && masukan[0] <= '7' && masukan[1] == '\0')
        return masukan[0] - '0';
    return -1;
}

/* Tampilkan satu hasil pencarian atau seluruh daftar dengan kolom yang sama. */
static void cetak_daftar_kendaraan(const char *judul, char daftar[][UKURAN_PLAT],
                                  const long long masuk[], const int urutan[], int jumlah)
{
    const char garis[] = "+------------+-------+-------+---------------------+";
    printf("\n%s\n", judul);
    puts(garis);
    puts("| Plat       | Jenis | Petak | Waktu masuk         |");
    puts(garis);
    for (int baris = 0; baris < jumlah; baris++) {
        int petak = urutan[baris];
        char jam[20];
        format_waktu(masuk[petak], jam);
        printf("| %-10s | %-5s | %c%-4d | %-19s |\n",
               daftar[petak], jenis_petak(petak), kode_huruf_petak(petak),
               kode_nomor_petak(petak), jam);
    }
    puts(garis);
}

static void tampilkan_daftar_urut(char daftar[][UKURAN_PLAT], const long long masuk[])
{
    if (hitung_petak_kosong(daftar, 0, JUMLAH_PETAK) == JUMLAH_PETAK) {
        puts("\nBelum ada kendaraan terparkir.");
        return;
    }
    putchar('\n');
    puts(garis_menu);
    cetak_baris_menu("DAFTAR KENDARAAN", 1);
    puts(garis_menu);
    cetak_baris_menu("1. Plat (A-Z)", 0);
    cetak_baris_menu("2. Waktu masuk (terlama dulu)", 0);
    cetak_baris_menu("3. Petak (per lantai)", 0);
    cetak_baris_menu("0. Kembali", 0);
    puts(garis_menu);
    char masukan[4];
    for (;;) {
        printf("Urut berdasarkan (0-3): ");
        int hasil = baca_baris(masukan, sizeof masukan);
        if (hasil == 0 || (hasil == 1 && strcmp(masukan, "0") == 0))
            return;
        if (hasil == 1 && masukan[0] >= '1' && masukan[0] <= '3' && masukan[1] == '\0') {
            int urutan[JUMLAH_PETAK];
            int pilihan = masukan[0] - '0';
            const char *judul[] = {"URUT PLAT", "URUT WAKTU MASUK", "URUT PETAK"};
            int jumlah = urutkan_petak(daftar, masuk, pilihan, urutan);
            cetak_daftar_kendaraan(judul[pilihan - 1], daftar, masuk, urutan, jumlah);
            return;
        }
        puts("Masukkan satu angka 0-3.");
    }
}

void cetak_riwayat(FILE *tujuan, const CatatanKeluar riwayat[], int jumlah)
{
    if (jumlah <= 0) {
        fprintf(tujuan, "Riwayat kosong.\n");
        return;
    }

    const char garis[] = "+----+------------+-------+-------+---------------"
                         "+---------------+---------------------+---------------------+";
    fprintf(tujuan, "%s\n", garis);
    fprintf(tujuan, "| No | Plat       | Jenis | Petak | Durasi        "
                    "| Biaya         | Masuk               | Keluar              |\n");
    fprintf(tujuan, "%s\n", garis);

    for (int indeks_catatan = 0; indeks_catatan < jumlah; indeks_catatan++) {
        const CatatanKeluar *catatan = &riwayat[indeks_catatan];
        int petak = catatan->petak;
        char masuk[20], keluar[20];
        format_waktu(catatan->masuk, masuk);
        format_waktu(catatan->keluar, keluar);
        fprintf(tujuan, "| %2d | %-10s | %-5s | %c%-4d | %9d mnt | Rp %10d "
                        "| %-19s | %-19s |\n",
                indeks_catatan + 1, catatan->plat, jenis_petak(petak),
                kode_huruf_petak(petak), kode_nomor_petak(petak),
                catatan->menit, catatan->biaya, masuk, keluar);
    }

    fprintf(tujuan, "%s\n", garis);
}

/* === A: PLAT DAN TRANSAKSI ============================================== */

static char huruf_besar(char karakter)
{
    if (karakter >= 'a' && karakter <= 'z')
        return (char)(karakter - 'a' + 'A');
    return karakter;
}

/* Salin plat setelah format seperti B 1234 ABC lolos pemeriksaan. */
int baca_plat(char plat[])
{
    char masukan[UKURAN_PLAT + 1];
    printf("Plat (contoh B 1234 ABC, 0 batal): ");
    int hasil = baca_baris(masukan, sizeof masukan);
    if (hasil == 0 || (hasil == 1 && strcmp(masukan, "0") == 0))
        return 0;

    if (hasil != 1 || strlen(masukan) != UKURAN_PLAT - 1 ||
        masukan[1] != ' ' || masukan[6] != ' ') {
        puts("Format plat salah. Gunakan format B 1234 ABC.");
        return 0;
    }

    for (size_t posisi = 0; posisi < UKURAN_PLAT - 1; posisi++) {
        if (posisi == 1 || posisi == 6)
            continue;
        char karakter = huruf_besar(masukan[posisi]);
        int digit = posisi >= 2 && posisi <= 5;
        if (digit ? (karakter < '0' || karakter > '9')
                  : (karakter < 'A' || karakter > 'Z')) {
            puts("Format plat salah. Gunakan format B 1234 ABC.");
            return 0;
        }
        masukan[posisi] = karakter;
    }
    memcpy(plat, masukan, UKURAN_PLAT);
    return 1;
}

void kendaraan_masuk(char daftar[][UKURAN_PLAT])
{
    char plat[UKURAN_PLAT];
    if (!baca_plat(plat))
        return;
    if (cari_plat(daftar, plat, 0) >= 0) {
        puts("Plat sudah terdaftar.");
        return;
    }

    int nomor = (int)strtol(plat + 2, NULL, 10);
    if (nomor == 0) {
        puts("Nomor plat 0000 tidak valid.");
        return;
    }
    if (nomor >= 9000 || (nomor >= 7000 && nomor <= 7999)) {
        puts("ParkIt hanya menyediakan petak mobil penumpang dan motor.");
        return;
    }

    char baris = nomor >= 3000 && nomor <= 6999 ? 'B' : 'A';
    char pilihan[5];
    tampilkan_denah(daftar);
    int awal_area = baris == 'A' ? 0 : PETAK_MOBIL_PER_LANTAI;
    int jumlah_area = baris == 'A' ? PETAK_MOBIL_PER_LANTAI : PETAK_MOTOR_PER_LANTAI;
    int lantai = 0;
    while (lantai < JUMLAH_LANTAI &&
           hitung_petak_kosong(daftar, lantai * PETAK_PER_LANTAI + awal_area, jumlah_area) == 0)
        lantai++;
    if (lantai == JUMLAH_LANTAI) {
        printf("Area %s penuh di semua lantai.\n", jenis_petak(awal_area));
        return;
    }
    for (;;) {
        printf("Pilih petak %c (contoh %c21, 0 batal): ", baris, baris);
        int hasil = baca_baris(pilihan, sizeof pilihan);
        if (hasil == 0 || (hasil == 1 && strcmp(pilihan, "0") == 0))
            return;
        if (hasil != 1 || strlen(pilihan) != 3 ||
            huruf_besar(pilihan[0]) != baris ||
            pilihan[1] < '1' || pilihan[1] > '0' + JUMLAH_LANTAI ||
            pilihan[2] < '1' || pilihan[2] > '0' + jumlah_area) {
            puts("Pilih kode petak sesuai jenis kendaraan dan lantai.");
            continue;
        }

        int petak = (pilihan[1] - '1') * PETAK_PER_LANTAI + awal_area + pilihan[2] - '1';
        if (daftar[petak][0] != '\0') {
            printf("Petak %c%d sudah terisi.\n", baris, kode_nomor_petak(petak));
            continue;
        }

        memcpy(daftar[petak], plat, sizeof plat);
        printf("%s masuk ke petak %c%d.\n", plat, baris, kode_nomor_petak(petak));
        return;
    }
}

/* Catat checkout hanya setelah biaya ditampilkan dan disetujui. */
int kendaraan_keluar(char daftar[][UKURAN_PLAT], long long masuk_petak[],
                     CatatanKeluar riwayat[], int jumlah, long long offset)
{
    char plat[UKURAN_PLAT];
    if (!baca_plat(plat))
        return jumlah;
    int petak = cari_plat(daftar, plat, 0);
    if (petak < 0) {
        puts("Plat tidak ditemukan.");
        return jumlah;
    }

    char masukan[32];
    long long masuk = masuk_petak[petak];
    long long keluar = waktu_simulasi(offset);
    int tarif = kode_huruf_petak(petak) == 'A' ? 5000 : 2000;
    if (!keluar || keluar < masuk) {
        puts("Waktu keluar tidak valid.");
        return jumlah;
    }

    long long menit;
    int biaya;
    if (masuk == 0) {
        printf("Sesi lama: durasi parkir (0-1440 menit): ");
        if (baca_baris(masukan, sizeof masukan) != 1)
            return jumlah;
        char *akhir;
        menit = strtol(masukan, &akhir, 10);
        if (akhir == masukan || *akhir != '\0' || menit < 0 || menit > 1440) {
            puts("Durasi tidak valid.");
            return jumlah;
        }
        biaya = hitung_tarif((int)menit, tarif);
    } else {
        long long detik = keluar - masuk;
        menit = detik / 60 + (detik % 60 != 0);
        if (menit > INT_MAX) {
            puts("Durasi melampaui batas penyimpanan.");
            return jumlah;
        }
        biaya = hitung_tarif((int)menit, tarif);
        if (biaya < 0) {
            puts("Biaya melampaui batas penyimpanan.");
            return jumlah;
        }
    }
    char waktu_masuk[20], waktu_keluar[20];
    format_waktu(masuk, waktu_masuk);
    format_waktu(keluar, waktu_keluar);
    printf("Masuk: %s | Keluar: %s\n", waktu_masuk, waktu_keluar);
    printf("\nCheckout: %s | %s | Petak %c%d | %lld menit\n", plat,
           jenis_petak(petak), kode_huruf_petak(petak), kode_nomor_petak(petak), menit);
    printf("Biaya: Rp %d. Konfirmasi (1 ya, 0 batal): ", biaya);
    if (baca_baris(masukan, sizeof masukan) != 1 || strcmp(masukan, "1") != 0) {
        puts("Checkout dibatalkan.");
        return jumlah;
    }

    if (jumlah == MAKS_RIWAYAT) {
        memmove(riwayat, riwayat + 1, (MAKS_RIWAYAT - 1) * sizeof *riwayat);
        jumlah--;
    }
    CatatanKeluar *catatan = &riwayat[jumlah];
    memcpy(catatan->plat, plat, sizeof plat);
    catatan->petak = petak;
    catatan->menit = (int)menit;
    catatan->biaya = biaya;
    catatan->masuk = masuk;
    catatan->keluar = keluar;
    masuk_petak[petak] = 0;
    daftar[petak][0] = '\0';
    return jumlah + 1;
}

/* === B + A: INTEGRASI DAN VERIFIKASI ==================================== */

#define BERKAS_PARKIR "parkit.dat"

/* Baca angka nonnegatif hingga pemisah yang diminta. */
static int baca_angka(char **awal, char pemisah, long long *nilai)
{
    if (**awal < '0' || **awal > '9')
        return 0;
    errno = 0;
    char *akhir;
    long long angka = strtoll(*awal, &akhir, 10);
    if (errno == ERANGE || *akhir != pemisah)
        return 0;
    *nilai = angka;
    *awal = akhir + (pemisah != '\0');
    return 1;
}

/* Kembalikan offset lama jika batal atau input tidak valid. */
static long long majukan_waktu(long long offset)
{
    char teks[32], jam[20];
    printf("Majukan berapa menit? (0 batal): ");
    if (baca_baris(teks, sizeof teks) != 1)
        return offset;
    char *awal = teks;
    long long menit;
    if (!baca_angka(&awal, '\0', &menit) || menit > (LLONG_MAX - offset) / 60 ||
        !format_waktu(waktu_simulasi(offset + menit * 60), jam)) {
        puts("Jumlah menit tidak valid.");
        return offset;
    }
    return offset + menit * 60;
}

/* Simpan ke file sementara sebelum mengganti snapshot yang masih valid. */
static int simpan_parkir(char daftar[][UKURAN_PLAT], const long long masuk[],
                         const CatatanKeluar riwayat[], int jumlah, long long offset)
{
    const char *sementara = BERKAS_PARKIR ".tmp";
    FILE *berkas = fopen(sementara, "w");
    if (!berkas)
        return 0;

    fprintf(berkas, "%lld\n", offset);
    for (int petak = 0; petak < JUMLAH_PETAK; petak++) {
        if (daftar[petak][0])
            fprintf(berkas, "%s,%lld\n", daftar[petak], masuk[petak]);
        else
            fputs("-\n", berkas);
    }
    for (int indeks = 0; indeks < jumlah; indeks++)
        fprintf(berkas, "%s,%d,%d,%d,%lld,%lld\n", riwayat[indeks].plat,
                riwayat[indeks].petak, riwayat[indeks].menit, riwayat[indeks].biaya,
                riwayat[indeks].masuk, riwayat[indeks].keluar);
    fputs("END\n", berkas);

    int gagal = ferror(berkas);
    if (fclose(berkas) == EOF)
        gagal = 1;
    if (!gagal) {
#ifdef _WIN32
        if (MoveFileExA(sementara, BERKAS_PARKIR,
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
#else
        if (rename(sementara, BERKAS_PARKIR) == 0)
#endif
            return 1;
    }
    remove(sementara);
    return 0;
}

/* Baris tanpa newline dianggap terpotong. */
static int baca_record(FILE *berkas, char teks[], int kapasitas)
{
    if (!fgets(teks, kapasitas, berkas))
        return feof(berkas) && !ferror(berkas) ? 0 : -1;
    char *akhir = strchr(teks, '\n');
    if (!akhir)
        return -1;
    *akhir = '\0';
    return 1;
}

/* Pastikan plat dan jenis petak dalam snapshot sesuai aturan aplikasi. */
static int plat_snapshot_sah(const char plat[], int petak)
{
    if (strlen(plat) != UKURAN_PLAT - 1 || plat[1] != ' ' || plat[6] != ' ')
        return 0;
    for (int posisi = 0; posisi < UKURAN_PLAT - 1; posisi++) {
        if (posisi == 1 || posisi == 6)
            continue;
        if (posisi >= 2 && posisi <= 5) {
            if (plat[posisi] < '0' || plat[posisi] > '9')
                return 0;
        } else if (plat[posisi] < 'A' || plat[posisi] > 'Z') {
            return 0;
        }
    }
    long nomor = strtol(plat + 2, NULL, 10);
    int motor = nomor >= 3000 && nomor <= 6999;
    return nomor > 0 && nomor < 9000 && (nomor < 7000 || nomor >= 8000) &&
           motor == (kode_huruf_petak(petak) == 'B');
}

static int muat_parkir(char daftar[][UKURAN_PLAT], long long masuk[],
                       CatatanKeluar riwayat[], int *jumlah, long long *offset)
{
    FILE *berkas = fopen(BERKAS_PARKIR, "r");
    if (!berkas)
        return errno == ENOENT;

    char teks[96], jam[20];
    int sah = baca_record(berkas, teks, sizeof teks) == 1;
    int lama = sah && strcmp(teks, "PARKIT-1") == 0;
    if (sah && !lama) {
        /* Snapshot lama dapat diawali penanda sebelum baris offset. */
        if (strcmp(teks, "PARKIT-2") == 0)
            sah = baca_record(berkas, teks, sizeof teks) == 1;
        char *awal = teks;
        sah = sah && baca_angka(&awal, '\0', offset) &&
              format_waktu(waktu_simulasi(*offset), jam);
    }
    for (int petak = 0; sah && petak < JUMLAH_PETAK; petak++) {
        sah = baca_record(berkas, teks, sizeof teks) == 1;
        if (!sah || strcmp(teks, "-") == 0)
            continue;
        if (!lama) {
            char *awal = teks + UKURAN_PLAT;
            sah = strlen(teks) > UKURAN_PLAT && teks[UKURAN_PLAT - 1] == ',' &&
                  baca_angka(&awal, '\0', &masuk[petak]) &&
                  (!masuk[petak] || format_waktu(masuk[petak], jam));
            if (!sah)
                break;
            teks[UKURAN_PLAT - 1] = '\0';
        }
        sah = plat_snapshot_sah(teks, petak) && cari_plat(daftar, teks, 0) < 0;
        if (sah)
            memcpy(daftar[petak], teks, UKURAN_PLAT);
    }

    int hasil = 0;
    while (sah && (hasil = baca_record(berkas, teks, sizeof teks)) == 1) {
        if (strcmp(teks, "END") == 0)
            break;
        char *pemisah = strchr(teks, ',');
        if (!pemisah || *jumlah == MAKS_RIWAYAT) {
            sah = 0;
            break;
        }
        *pemisah = '\0';
        char *awal = pemisah + 1;
        long long petak, menit, biaya, waktu_masuk = 0, waktu_keluar = 0;
        sah = baca_angka(&awal, ',', &petak) && petak < JUMLAH_PETAK &&
              plat_snapshot_sah(teks, (int)petak) &&
              baca_angka(&awal, ',', &menit) && menit <= INT_MAX &&
              baca_angka(&awal, lama ? '\0' : ',', &biaya) && biaya <= INT_MAX;
        if (sah && !lama)
            sah = baca_angka(&awal, ',', &waktu_masuk) &&
                  baca_angka(&awal, '\0', &waktu_keluar) &&
                  waktu_keluar >= waktu_masuk &&
                  (!waktu_masuk || format_waktu(waktu_masuk, jam)) &&
                  (!waktu_keluar || format_waktu(waktu_keluar, jam));
        if (!sah)
            break;
        CatatanKeluar *catatan = &riwayat[*jumlah];
        memcpy(catatan->plat, teks, UKURAN_PLAT);
        catatan->petak = (int)petak;
        catatan->menit = (int)menit;
        catatan->biaya = (int)biaya;
        catatan->masuk = waktu_masuk;
        catatan->keluar = waktu_keluar;
        (*jumlah)++;
    }
    sah = sah && hasil == 1 && strcmp(teks, "END") == 0 &&
          baca_record(berkas, teks, sizeof teks) == 0;
    return fclose(berkas) != EOF && sah;
}

/* Kerjakan transaksi pada salinan agar gagal simpan tidak mengubah data aktif. */
static int proses_transaksi(int pilihan, char daftar[][UKURAN_PLAT], long long masuk[],
                            CatatanKeluar riwayat[], int jumlah, long long offset)
{
    char daftar_baru[JUMLAH_PETAK][UKURAN_PLAT];
    long long masuk_baru[JUMLAH_PETAK];
    CatatanKeluar riwayat_baru[MAKS_RIWAYAT];
    memcpy(daftar_baru, daftar, sizeof daftar_baru);
    memcpy(masuk_baru, masuk, sizeof masuk_baru);
    memcpy(riwayat_baru, riwayat, jumlah * sizeof *riwayat);

    int jumlah_baru = jumlah;
    if (pilihan == 1) {
        kendaraan_masuk(daftar_baru);
        for (int petak = 0; petak < JUMLAH_PETAK; petak++) {
            if (daftar[petak][0] || !daftar_baru[petak][0])
                continue;
            masuk_baru[petak] = waktu_simulasi(offset);
            char jam[20];
            if (!format_waktu(masuk_baru[petak], jam)) {
                puts("Waktu masuk tidak valid. Transaksi tidak diterapkan.");
                return jumlah;
            }
            break;
        }
    } else {
        jumlah_baru = kendaraan_keluar(daftar_baru, masuk_baru, riwayat_baru, jumlah, offset);
    }
    if (memcmp(daftar_baru, daftar, sizeof daftar_baru) == 0)
        return jumlah;
    if (!simpan_parkir(daftar_baru, masuk_baru, riwayat_baru, jumlah_baru, offset)) {
        puts("Gagal menyimpan perubahan. Transaksi tidak diterapkan.");
        return jumlah;
    }
    memcpy(daftar, daftar_baru, sizeof daftar_baru);
    memcpy(masuk, masuk_baru, sizeof masuk_baru);
    memcpy(riwayat, riwayat_baru, jumlah_baru * sizeof *riwayat);
    puts("Perubahan tersimpan.");
    return jumlah_baru;
}

static void cari_kendaraan(char daftar[][UKURAN_PLAT], const long long masuk[])
{
    char plat[UKURAN_PLAT];
    if (!baca_plat(plat))
        return;
    int petak = cari_plat(daftar, plat, 0);
    if (petak >= 0)
        cetak_daftar_kendaraan("HASIL PENCARIAN", daftar, masuk, &petak, 1);
    else
        printf("\nPlat %s tidak ditemukan.\n", plat);
}

/* Pertahankan offset lama jika pembaruan jam gagal disimpan. */
static long long proses_waktu(char daftar[][UKURAN_PLAT], const long long masuk[],
                              const CatatanKeluar riwayat[], int jumlah, long long offset)
{
    long long offset_baru = majukan_waktu(offset);
    if (offset_baru == offset)
        return offset;
    if (simpan_parkir(daftar, masuk, riwayat, jumlah, offset_baru))
        return offset_baru;
    puts("Gagal menyimpan. Waktu simulasi tidak berubah.");
    return offset;
}

int main(void)
{
    char daftar[JUMLAH_PETAK][UKURAN_PLAT] = {0};
    long long masuk[JUMLAH_PETAK] = {0};
    long long offset = 0;
    CatatanKeluar riwayat[MAKS_RIWAYAT] = {0};
    int jumlah_riwayat = 0;
    if (!muat_parkir(daftar, masuk, riwayat, &jumlah_riwayat, &offset)) {
        fputs("Gagal memuat parkit.dat. File tidak diubah.\n", stderr);
        return 1;
    }

    while (1) {
        tampilkan_menu(daftar, offset);
        int pilihan = baca_pilihan();
        if (pilihan == 0)
            break;
        if (pilihan == -1) {
            puts("Masukkan satu angka 0-7.");
            continue;
        }
        if (pilihan == 1 || pilihan == 2) {
            jumlah_riwayat = proses_transaksi(pilihan, daftar, masuk, riwayat,
                                              jumlah_riwayat, offset);
        } else if (pilihan == 3) {
            cari_kendaraan(daftar, masuk);
        } else if (pilihan == 4) {
            tampilkan_denah(daftar);
        } else if (pilihan == 5) {
            cetak_riwayat(stdout, riwayat, jumlah_riwayat);
        } else if (pilihan == 6) {
            tampilkan_daftar_urut(daftar, masuk);
        } else if (pilihan == 7) {
            offset = proses_waktu(daftar, masuk, riwayat, jumlah_riwayat, offset);
        }
    }
    return 0;
}
