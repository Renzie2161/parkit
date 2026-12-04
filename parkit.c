#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* DATA BERSAMA — A dan B koordinasikan perubahan ukuran atau arti array. */
#define JUMLAH_PETAK 8
#define UKURAN_PLAT 11
#define MAKS_RIWAYAT 20

/* Satu struct = satu checkout; jenis dan kode diturunkan dari indeks petak. */
typedef struct {
    char plat[UKURAN_PLAT];
    int petak;
    int menit;
    int biaya;
} CatatanKeluar;

/* Tiap daftar[petak] menyimpan satu plat; teks kosong berarti petak kosong.
   Indeks 0–3 = A1–A4 (mobil), 4–7 = B1–B4 (motor).
   Riwayat adalah array CatatanKeluar; akses contoh: riwayat[0].biaya.
   (void)parameter hanya menandai parameter yang belum dipakai. Hapus baris
   tersebut saat mulai memakai parameternya. Pesan belum diimplementasikan
   berarti fitur belum siap diuji. */

/* === E: TARIF ========================================================== */

/* Contoh hitung_tarif(61, 5000) menghasilkan 10000. */
int hitung_tarif(int menit, int tarif_per_jam)
{
    int jam;

    if (menit < 0 || menit > 1440)
        return -1;
    if (tarif_per_jam != 2000 && tarif_per_jam != 5000)
        return -1;

    jam = menit / 60;
    if (menit % 60 != 0)
        jam++;
    if (jam == 0)
        jam = 1;

    return jam * tarif_per_jam;
}

/* === D: DENAH DAN PENCARIAN ============================================ */
#define PETAK_PER_BARIS (JUMLAH_PETAK / 2)

char kode_huruf_petak(int petak)
{
    return (char)('A' + (petak / PETAK_PER_BARIS));
}

int kode_nomor_petak(int petak)
{
    return petak % PETAK_PER_BARIS + 1;
}

const char *jenis_petak(int petak)
{
    return (petak < PETAK_PER_BARIS) ? "mobil" : "motor";
}

/* Mulai dengan petak = 0. Kembalikan indeks hasil, atau -1 jika tidak ada. */
int cari_plat(char daftar[][UKURAN_PLAT], const char plat[], int petak)
{
    if (petak >= JUMLAH_PETAK)
        return -1;

    if (daftar[petak][0] != '\0' && strcmp(daftar[petak], plat) == 0)
        return petak;

    return cari_plat(daftar, plat, petak + 1);
}

void tampilkan_denah(char daftar[][UKURAN_PLAT])
{
    puts("\n=== DENAH PARKIR ===");
    
    for (int baris = 0; baris < 2; baris++)
    {
        printf("%s : ", baris == 0 ? "mobil" : "motor");

        for (int kolom = 0; kolom < PETAK_PER_BARIS; kolom++)
        {
            int petak = baris * PETAK_PER_BARIS + kolom;
            char status = (daftar[petak][0] == '\0') ? '-' : 'X';

            printf("[%c%d %c] ", kode_huruf_petak(petak), kode_nomor_petak(petak), status);
        }
        printf("\n");
    }
    puts("X = terisi, - = kosong");
}

void tampilkan_daftar_urut(char daftar[][UKURAN_PLAT])
{
    int urutan[JUMLAH_PETAK];
    int jumlah_terisi = 0;

    /* Urutkan indeks agar kendaraan tetap di petak asal. */
    for (int petak = 0; petak < JUMLAH_PETAK; petak++) {
        if (daftar[petak][0] == '\0')
            continue;

        int posisi = jumlah_terisi;
        while (posisi > 0 && strcmp(daftar[urutan[posisi - 1]], daftar[petak]) > 0) {
            urutan[posisi] = urutan[posisi - 1];
            posisi--;
        }
        urutan[posisi] = petak;
        jumlah_terisi++;
    }

    if (jumlah_terisi == 0) {
        puts("Belum ada kendaraan terparkir.");
        return;
    }

    for (int posisi = 0; posisi < jumlah_terisi; posisi++) {
        int petak = urutan[posisi];
        printf("%s | %c%d\n", daftar[petak],
               kode_huruf_petak(petak), kode_nomor_petak(petak));
    }
}

/* === C: MENU DAN TAMPILAN ============================================== */

void tampilkan_menu(char daftar[][UKURAN_PLAT])
{
    int kosong = 0;
    for (int i = 0; i< JUMLAH_PETAK; i++) {
        if (daftar[i][0] == '\0') {
            kosong++;
        }
    }
    int terisi = JUMLAH_PETAK - kosong;

    puts("\n+--------------------------------------------------+");
    puts("|                 PARKIT - MENU                    |");
    printf("| Kapasitas: %d  | Terisi: %d  | Kosong: %d           |\n",
           JUMLAH_PETAK, terisi, kosong);
    puts("+--------------------------------------------------+");
    puts("| 1. Masuk               5. Riwayat                |");
    puts("| 2. Keluar              6. Urut plat              |");
    puts("| 3. Cari                7. Ekspor riwayat         |");
    puts("| 4. Denah               0. Tutup                  |");
    puts("+--------------------------------------------------+");
}

/* Kembalikan 0 pada EOF; -1 pada input yang bukan satu pilihan sah. */
int baca_pilihan(void)
{
    char masukan[16];
    printf("Pilihan (0-7): ");
    if (fgets(masukan, sizeof masukan, stdin) == NULL) {
        return 0;
    }

    int len = 0;
    while (masukan[len] != '\0' && masukan[len] != '\n') {
        len++;
    }

    if (masukan[len] == '\0' && len == (int)(sizeof masukan - 1)) {
        int sisa;
        while ((sisa = getchar()) != '\n' && sisa != EOF) {
            ;
        }
        return -1;
    }

    if (len > 0 && masukan[len - 1] == '\r') {
        len--;
    }

    if (len == 1 && masukan[0] >= '0' && masukan[0] <= '7') {
        return masukan[0] - '0';
    }

    return -1;
}

void tampilkan_hasil_cari(const char plat[], int petak)
{
    if (petak < 0 || petak >= JUMLAH_PETAK) {
        printf("Plat %s tidak ditemukan.\n", plat);
        return;
    }

    const char *jenis = (petak < 4) ? "Mobil" : "Motor";
    char baris = (petak < 4) ? 'A' : 'B';
    int nomor = (petak % 4) + 1;
    char kode_petak[4];
    snprintf(kode_petak, sizeof kode_petak, "%c%d", baris, nomor);

    printf("Plat %s (%s) berada di petak %s.\n", plat, jenis, kode_petak);
}

void cetak_riwayat(FILE *tujuan, const CatatanKeluar riwayat[], int jumlah)
{
    if (jumlah <= 0) {
        fprintf(tujuan, "Riwayat kosong.\n");
        return;
    }

    fprintf(tujuan, "+----+------------+-------+-------+----------+------------+\n");
    fprintf(tujuan, "| No | Plat       | Jenis | Petak | Durasi   | Biaya      |\n");
    fprintf(tujuan, "+----+------------+-------+-------+----------+------------+\n");

    for (int i = 0; i < jumlah; i++) {
        int p = riwayat[i].petak;
        const char *jenis = (p < 4) ? "Mobil" : "Motor";
        char baris = (p < 4) ? 'A' : 'B';
        int nomor = (p % 4) + 1;
        char kode_petak[4];
        snprintf(kode_petak, sizeof kode_petak, "%c%d", baris, nomor);

        fprintf(tujuan, "| %2d | %-10s | %-5s | %-5s | %4d mnt | Rp %7d |\n",
                i + 1,
                riwayat[i].plat,
                jenis,
                kode_petak,
                riwayat[i].menit,
                riwayat[i].biaya);
    }

    fprintf(tujuan, "+----+------------+-------+-------+----------+------------+\n");
}

/* === A: PLAT DAN TRANSAKSI ============================================== */

/* Baca satu baris; selalu habiskan input yang melebihi buffer. */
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

/* Kapitalisasi huruf ASCII tanpa mengubah karakter lain. */
static char huruf_besar(char karakter)
{
    if (karakter >= 'a' && karakter <= 'z')
        return (char)(karakter - 'a' + 'A');
    return karakter;
}

/* Isi plat hanya setelah seluruh format L DDDD LLL sah. */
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

/* Parkirkan kendaraan pada petak yang cocok dan masih kosong. */
void kendaraan_masuk(char daftar[][UKURAN_PLAT])
{
    char plat[UKURAN_PLAT];
    if (!baca_plat(plat))
        return;
    if (cari_plat(daftar, plat, 0) >= 0) {
        puts("Plat sudah terdaftar.");
        return;
    }

    char pilihan[4];
    printf("Jenis (1 mobil, 2 motor, 0 batal): ");
    if (baca_baris(pilihan, sizeof pilihan) != 1 ||
        strcmp(pilihan, "0") == 0)
        return;
    if (strcmp(pilihan, "1") != 0 && strcmp(pilihan, "2") != 0) {
        puts("Jenis kendaraan tidak valid.");
        return;
    }

    char baris = pilihan[0] == '1' ? 'A' : 'B';
    tampilkan_denah(daftar);
    for (;;) {
        printf("Pilih petak %c1-%c%d (0 batal): ", baris, baris, PETAK_PER_BARIS);
        int hasil = baca_baris(pilihan, sizeof pilihan);
        if (hasil == 0 || (hasil == 1 && strcmp(pilihan, "0") == 0))
            return;
        if (hasil != 1 || strlen(pilihan) != 2 ||
            huruf_besar(pilihan[0]) != baris ||
            pilihan[1] < '1' || pilihan[1] > '0' + PETAK_PER_BARIS) {
            puts("Pilih kode petak sesuai jenis kendaraan.");
            continue;
        }

        int petak = (baris - 'A') * PETAK_PER_BARIS + pilihan[1] - '1';
        if (daftar[petak][0] != '\0') {
            printf("Petak %c%c sudah terisi.\n", baris, pilihan[1]);
            continue;
        }

        memcpy(daftar[petak], plat, sizeof plat);
        printf("%s masuk ke petak %c%c.\n", plat, baris, pilihan[1]);
        return;
    }
}

/* Catat checkout hanya setelah biaya ditampilkan dan disetujui. */
int kendaraan_keluar(char daftar[][UKURAN_PLAT],
                     CatatanKeluar riwayat[], int jumlah)
{
    char plat[UKURAN_PLAT];
    if (!baca_plat(plat))
        return jumlah;
    int petak = cari_plat(daftar, plat, 0);
    if (petak < 0) {
        puts("Plat tidak ditemukan.");
        return jumlah;
    }

    char masukan[16];
    printf("Durasi parkir (0-1440 menit): ");
    if (baca_baris(masukan, sizeof masukan) != 1)
        return jumlah;
    char *akhir;
    long menit = strtol(masukan, &akhir, 10);
    if (akhir == masukan || *akhir != '\0' || menit < 0 || menit > 1440) {
        puts("Durasi tidak valid.");
        return jumlah;
    }

    int biaya = hitung_tarif((int)menit, petak < PETAK_PER_BARIS ? 5000 : 2000);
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
    daftar[petak][0] = '\0';
    puts("Checkout tercatat.");
    return jumlah + 1;
}

/* === B + A: INTEGRASI DAN VERIFIKASI ==================================== */

void ekspor_riwayat(const CatatanKeluar riwayat[], int jumlah)
{
    char masukan[16];
    printf("Timpa riwayat.txt? (1 = Ya, 0 = Batal): ");
    if (fgets(masukan, sizeof masukan, stdin) == NULL) {
        puts("Ekspor dibatalkan.");
        return;
    }

    int i = 0;
    while (masukan[i] != '\0' && masukan[i] != '\n')
        i++;
    if (masukan[i] == '\0' && i == (int)(sizeof masukan - 1)) {
        int sisa;
        while ((sisa = getchar()) != '\n' && sisa != EOF)
            ;
        puts("Ekspor dibatalkan.");
        return;
    }
    if (i > 0 && masukan[i - 1] == '\r')
        i--;
    if (i != 1 || masukan[0] != '1') {
        puts("Ekspor dibatalkan.");
        return;
    }

    FILE *berkas = fopen("riwayat.txt", "w");
    if (berkas == NULL) {
        puts("Gagal membuka riwayat.txt.");
        return;
    }

    cetak_riwayat(berkas, riwayat, jumlah);
    int gagal_tulis = ferror(berkas);
    int status_tutup = fclose(berkas);
    if (gagal_tulis || status_tutup == EOF) {
        puts("Gagal menyimpan riwayat.txt.");
        return;
    }

    puts("Riwayat berhasil diekspor ke riwayat.txt.");
}

int main(void)
{
    char daftar[JUMLAH_PETAK][UKURAN_PLAT] = {0};
    CatatanKeluar riwayat[MAKS_RIWAYAT];
    int jumlah_riwayat = 0;

    puts("ParkIt | Starter kelompok");
    while (1) {
        tampilkan_menu(daftar);
        int pilihan = baca_pilihan();
        if (pilihan == 0)
            break;
        if (pilihan == -1) {
            puts("Masukkan satu angka 0-7.");
            continue;
        }
        if (pilihan == 1) {
            kendaraan_masuk(daftar);
        } else if (pilihan == 2) {
            jumlah_riwayat = kendaraan_keluar(daftar, riwayat, jumlah_riwayat);
        } else if (pilihan == 3) {
            char plat[UKURAN_PLAT];
            if (baca_plat(plat)) {
                int petak = cari_plat(daftar, plat, 0);
                tampilkan_hasil_cari(plat, petak);
            }
        } else if (pilihan == 4) {
            tampilkan_denah(daftar);
        } else if (pilihan == 5) {
            cetak_riwayat(stdout, riwayat, jumlah_riwayat);
        } else if (pilihan == 6) {
            tampilkan_daftar_urut(daftar);
        } else if (pilihan == 7) {
            ekspor_riwayat(riwayat, jumlah_riwayat);
        }
    }
    return 0;
}
