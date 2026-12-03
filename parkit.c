#include <stdio.h>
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
    /* TODO D: Jika petak sudah mencapai JUMLAH_PETAK, berhenti dengan -1.
       Bandingkan isi daftar[petak] dengan plat memakai strcmp.
       Jika cocok, kembalikan petak. Jika tidak, panggil fungsi ini lagi
       dari petak + 1 dan kembalikan hasilnya. Jangan urutkan array petak.
       Coba target pada indeks 0, indeks 7, dan target yang tidak ada. */
    if (petak >= JUMLAH_PETAK)
        return -1;
    
    if(daftar[petak][0] != '\0' && strcmp(daftar[petak], plat) == 0)
        return petak;

    return cari_plat(daftar, plat, petak + 1);
}

void tampilkan_denah(char daftar[][UKURAN_PLAT])
{
    /* TODO D: Cetak satu baris mobil dan satu baris motor. Pakai for untuk
       membaca empat petak di tiap baris. Tampilkan kode dan statusnya,
       misalnya [A1 X] dan [A2 -]. Jangan ubah isi daftar. */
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
    /* TODO D: Buat array indeks petak aktif dan urutkan berdasarkan plat.
       Contoh: Z di A1 dan B di A2 menghasilkan urutan A2, A1.
       Geser indeks, bukan isi daftar, agar lokasi kendaraan tidak berubah. */
    (void)daftar;
    puts("Pengurutan belum diimplementasikan.");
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

/* Isi buffer plat pada sukses (1); kembalikan 0 pada batal atau input salah. */
int baca_plat(char plat[])
{
    /* TODO A: Baca satu baris ke buffer sementara. Buang newline, bukan
       spasi pemisah. Format tepat 10 karakter: huruf di posisi 0 dan 7–9,
       spasi di 1 dan 6, angka di 2–5. Ubah huruf kecil jadi kapital.
       Contoh b 1234 abc -> B 1234 ABC. Isi plat hanya jika seluruhnya sah.
       Tolak input terlalu panjang dan buang sisa baris sebelum kembali. */
    (void)plat;
    puts("Pembaca plat belum diimplementasikan.");
    return 0;
}

void kendaraan_masuk(char daftar[][UKURAN_PLAT])
{
    /* TODO A:
       1. Baca plat; bila gagal atau hasil cari_plat(..., 0) bukan -1, berhenti.
       2. Minta jenis, tampilkan denah D, lalu minta kode petak atau 0 (batal).
       3. Ubah kode yang sah ke indeks: A3 -> 2, B2 -> 5. Tolak jenis yang
          tidak cocok dan petak terisi; minta pilih lagi tanpa mengubah data.
       4. Salin plat ke daftar[petak] hanya setelah semua cek lulus. */
    (void)daftar;
    puts("Kendaraan masuk belum diimplementasikan.");
}

/* Kembalikan jumlah catatan baru, atau jumlah lama ketika batal/gagal. */
int kendaraan_keluar(char daftar[][UKURAN_PLAT],
                     CatatanKeluar riwayat[], int jumlah)
{
    /* TODO A:
       1. Baca plat dan cari indeksnya. Berhenti bila tidak ditemukan.
       2. Baca durasi dalam menit. Panggil hitung_tarif milik E (mobil
          Rp5000/jam, motor Rp2000/jam); tampilkan biaya sebelum konfirmasi.
       3. Jika disetujui, isi tiap field pada satu CatatanKeluar.
          Saat penuh, geser catatan ke kiri supaya catatan terlama keluar.
       4. Setelah mencatat, kosongkan plat dengan daftar[petak][0] = '\0'.
          Jika batal, jangan ubah daftar maupun riwayat. */
    (void)daftar;
    (void)riwayat;
    puts("Kendaraan keluar belum diimplementasikan.");
    return jumlah;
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
