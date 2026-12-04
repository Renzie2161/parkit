# ParkIt

Proyek akhir Dasar Pemrograman C. Aplikasi inti kelompok dikerjakan di **`parkit.c`**: satu file, satu `main()`, fungsi biasa, array, dan tampilan ASCII.

## Mulai

Pasang GCC. Dari root, kompilasi dan jalankan aplikasi:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic parkit.c -o parkit.exe
.\parkit.exe
```

Setiap lantai punya 8 petak mobil dan 4 petak motor. Misalnya, `A21` adalah petak mobil nomor 1 di lantai 2. `B24` adalah petak motor nomor 4 di lantai yang sama.

ParkIt membaca `parkit.dat` saat dibuka. File ini menyimpan kendaraan yang masih terparkir, 20 checkout terakhir, dan selisih jam simulasi. Perubahan disimpan saat transaksi selesai, bukan saat keluar dari program. Jika file tidak bisa dibaca, program berhenti tanpa menimpanya. Penyimpanan ini tidak menjamin data aman saat listrik mati.

Pilih `7` untuk memajukan jam dalam menit, atau masukkan `0` untuk batal. Checkout menghitung durasi dari jam masuk dan keluar. Tarif dibulatkan ke atas dengan minimum satu jam.

File lama bertanda `PARKIT-1` atau `PARKIT-2` masih bisa dibuka. Hanya kendaraan lama tanpa waktu masuk yang memerlukan durasi manual. Waktu yang tidak diketahui ditampilkan sebagai `-`. ParkIt tidak lagi mengekspor riwayat dan tidak menyentuh `riwayat.txt` lama. Jalankan satu instance per direktori kerja.

Kode dibagi menurut tanggung jawab fungsi dalam satu `parkit.c`. Pembaca baris, pemetaan petak, dan pencetak riwayat dipakai bersama. Header `.h` buatan sendiri baru diperlukan jika implementasi dipisah menjadi beberapa berkas `.c` dengan antarmuka bersama.

Untuk pemanasan, pilih file di `latihan/` sesuai tugas. Contoh untuk C:

```powershell
gcc -Wall -Wextra -Wpedantic latihan/C/c_menu.c -o latihan.exe
.\latihan.exe
```

Setelah latihan, buka `parkit.c`, cari komentar `===` sesuai hurufmu, dan mulai dari satu fungsi. Ubah badan fungsi, bukan tanda tangannya, kecuali sudah sepakat dengan pemanggil. A dan B menyambungkan fungsi ke `main()` setelah siap.

| Anggota | Urutan latihan | Lanjut di `parkit.c` |
|---|---|---|
| A | [`a_parkir.c`](latihan/A/a_parkir.c): pilih petak → [`a_struct_riwayat.c`](latihan/A/a_struct_riwayat.c): isi dan baca array struct. | Validasi plat, transaksi, isi `struct CatatanKeluar`. |
| B | [`b_penyimpanan.c`](latihan/B/b_penyimpanan.c): cek checkout batal/setuju → [`b_ekspor.c`](latihan/B/b_ekspor.c): latihan file teks. | Integrasi, simpan/muat `parkit.dat`, verifikasi restart. |
| C | [`c_menu.c`](latihan/C/c_menu.c): baca pilihan → [`c_kolom.c`](latihan/C/c_kolom.c): ratakan kolom ASCII. | Menu dan format riwayat di layar. |
| D | [`d_denah.c`](latihan/D/d_denah.c): denah dan rekursi → [`d_urut_plat.c`](latihan/D/d_urut_plat.c): urutkan plat lewat indeks. | Denah, pencarian rekursif, pengurutan tanpa memindahkan kendaraan. |
| E | [`e_tarif.c`](latihan/E/e_tarif.c): bulatkan durasi → [`e_uji_tarif.c`](latihan/E/e_uji_tarif.c): cek biaya mobil, motor, dan jenis salah. | Tarif rupiah sesuai jenis kendaraan. |

Kompilasi satu file latihan sekali jalan karena masing-masing punya `main()`. Bagian `Coba` di tiap file bisa dikerjakan tanpa menunggu anggota lain.

Kerjakan bagianmu di branch sendiri. Kamu boleh menyesuaikan teks, format, atau cara membaca input selama hasil dan aturan parkir tetap sama. Sepakati dulu jika perubahan menyentuh bagian anggota lain.

## Perubahan dari versi awal: bahan belajar A–E

Pembanding: commit `b7cc156` (`feat: transaction & plate number formatting.`). Berikut perubahan sejak commit itu, bukan daftar fitur baru yang wajib disalin.

| Anggota | Sebelum | Sesudah | Yang perlu dipahami dan dicoba |
|---|---|---|---|
| **A: Plat dan transaksi** | Operator memilih jenis dan mengisi durasi. | Angka plat menentukan jenis kendaraan. Durasi sesi baru dihitung saat checkout. | Coba masukkan motor ke A21. Petak harus ditolak. Batalkan checkout dan pastikan kendaraan tetap terparkir. |
| **B: Integrasi dan file** | Data aktif hanya ada di memori. Menu `7` mengekspor riwayat. | `parkit.dat` memulihkan kendaraan, riwayat, dan jam simulasi. Menu `7` memajukan waktu. | `simpan_parkir` menulis file sementara sebelum mengganti file lama. Coba tutup dan buka lagi dari folder yang sama. |
| **C: Input dan tampilan** | Menu menampilkan total. Hasil cari berupa teks dan riwayat tidak menampilkan waktu masuk atau keluar. | Menu dan tabel memakai ASCII. Judul dan kapasitas rata tengah. | Hasil cari dan daftar memakai `cetak_daftar_kendaraan`. Coba ubah satu label menu dan periksa bahwa bingkai tetap sejajar. |
| **D: Denah, cari, dan urut** | Ada 8 petak di satu lantai. Daftar hanya bisa diurutkan berdasarkan plat. | Ada 24 petak di dua lantai. Daftar bisa diurutkan berdasarkan plat, waktu masuk, atau petak. | Array tetap menyimpan plat per petak. `urutkan_petak` mengurutkan indeks tanpa memindahkan kendaraan. Waktu yang tidak diketahui tampil `-` dan diurutkan terakhir. |
| **E: Tarif** | Operator memasukkan durasi hingga 1.440 menit. | Durasi dihitung dari waktu masuk dan keluar. Tarif per jenis dan minimum satu jam tetap. | Detik dibulatkan ke menit ke atas sebelum `hitung_tarif`. Bandingkan 60 menit dengan 60 menit 1 detik untuk melihat batas pembulatan. |

Perapian terakhir tidak menambah tugas atau file C baru. Komentar menjelaskan aturan yang sulit terlihat dari kode, seperti cara membatalkan transaksi saat gagal simpan. Pengecekan area berhenti pada lantai pertama yang masih punya petak sesuai jenis kendaraan. Hitungan di denah tetap mencakup semua lantai.

Tampilan terminal hanya memakai ASCII: `+`, `-`, dan `|` untuk bingkai. Tidak ada pengaturan mode tampilan.

**Belum diterapkan:** alokasi otomatis/acak, booking, dan denda.

### Cara membaca kode bingkai UI

Menu memakai `puts(garis_menu)` untuk garis horizontal. `cetak_baris_menu("PARKIT", 1)` meratakan judul ke tengah; `cetak_baris_menu("1. Masuk", 0)` meratakan pilihan ke kiri.

Tabel memakai `printf` atau `fprintf` dengan pemisah `|` langsung di format. Contoh: `"| %-10s |"` meratakan plat ke kiri dalam bidang minimum 10 karakter. Dengan dua spasi di sisi dalam, segmen garisnya perlu 12 tanda `-`.

Jika mengubah kolom, sesuaikan **judul, lebar format baris, dan panjang garis** bersama-sama. Coba menu `3` dan `6` untuk tabel kendaraan, lalu lakukan checkout dan pilih `5` untuk memeriksa riwayat.

### Verifikasi di Windows

```powershell
.\test.bat C
.\test.bat all
```

Ganti `C` dengan huruf tugasmu. `all` menjalankan latihan A sampai E dan mencoba membuka lalu menutup menu. Runner memakai direktori sementara. Gunakan demo berikut untuk memeriksa transaksi.

### Skenario demo

1. Masukkan `Z 1234 ABC` di A11, lalu `B 1234 ABC` di A21. Keduanya otomatis dikenali sebagai mobil.
2. Pilih `6` lalu `1`: B tampil sebelum Z. Pilih `3` dan cari B: tabel menunjukkan B tetap di A21.
3. Pilih `7` dan masukkan `61` menit. Pilih `2` untuk B, lalu jawab `0` saat konfirmasi: biaya Rp10.000 ditampilkan tetapi A21 tetap terisi.
4. Ulangi checkout dengan jawaban `1`, lalu pilih `5`: riwayat memuat B, A21, durasi otomatis, biaya, dan waktu masuk/keluar.
5. Tutup lalu jalankan lagi dari direktori yang sama. Jam tetap maju, Z masih di A11, dan checkout B masih ada di riwayat.

Jalankan demo di folder sementara agar tidak mengubah `parkit.dat` milikmu.

Kedua lantai tampil pada denah. Lantai ditentukan dari kelompok indeks pada array `daftar[JUMLAH_PETAK][UKURAN_PLAT]`, bukan dari array tambahan.

Denah menampilkan jumlah petak kosong per area. Jika area jenis kendaraan penuh, proses masuk berhenti sebelum meminta kode petak. Sebelum konfirmasi keluar, periksa plat, jenis, petak, durasi, dan biaya.

Saat masuk, ParkIt memakai angka plat untuk menentukan area: 1–2999 dan 8000–8999 untuk mobil penumpang, 3000–6999 untuk motor. Bus (7000–7999), kendaraan barang/khusus (9000–9999), serta nomor 0000 ditolak. Ini aturan simulasi, bukan verifikasi registrasi kendaraan.

## Contoh UI (tidak wajib ditiru)

Contoh kode petak lantai 2:

```text
HASIL PENCARIAN
+------------+-------+-------+---------------------+
| Plat       | Jenis | Petak | Waktu masuk         |
+------------+-------+-------+---------------------+
| B 1234 ABC | Mobil | A21   | 2026-12-04 10:01:02 |
+------------+-------+-------+---------------------+

Checkout: B 1234 ABC | Mobil | Petak A21 | 61 menit
```

## Git singkat

```sh
git clone https://github.com/Renzie2161/parkit.git
cd parkit
git pull --ff-only
git switch -c feat/c-ui
```

Ganti `feat/c-ui` dengan branch tugasmu. Setelah edit dan tes, contoh untuk C:

```sh
git status
git add parkit.c
git diff --staged
git commit -m "feat(ui): lengkapi input menu"
git push -u origin feat/c-ui
```

Buka Pull Request ke branch utama. Sertakan hasil tes dan dependensi yang belum siap. Jangan push langsung ke branch utama atau ikutkan `build/`, `data/`, dan `project_jadi/`.
