# Flowchart dan pseudocode ParkIt

Acuan: `parkit.c` di root proyek. Dokumen ini tidak mencakup prototipe lokal. Gunakan diagram utama di badan laporan, diagram proses A–E pada subbab implementasi, dan pseudocode fungsi pembantu di lampiran. Nomor bagian mengikuti tanggung jawab kelompok, bukan urutan definisi dalam file C.

**Simbol:** terminator membulat untuk mulai/selesai, persegi panjang untuk proses, belah ketupat untuk keputusan, jajar genjang untuk masukan/keluaran, dan persegi panjang bergaris ganda untuk pemanggilan subproses. Panah menunjukkan urutan. Cabang keputusan diberi label.

**Notasi:** `START` dan `END` membatasi fungsi. `RETURN` mengakhiri fungsi lebih awal. `<-` memberi nilai. `FOR ... TO` menyertakan batas akhir. `DIV` adalah pembagian bulat, `MOD` adalah sisa bagi, dan `CEIL` membulatkan ke atas. Gunakan `WHILE ... END WHILE` untuk kondisi yang diperiksa sebelum iterasi dan `DO ... WHILE` jika kondisi diperiksa sesudahnya.

## 1. Program utama (`main`)

```mermaid
flowchart TD
    S([Mulai]) --> I[Siapkan petak kosong, waktu masuk nol, riwayat kosong, dan offset nol]
    I --> L[[muat_parkir]]
    L --> Q{Berhasil?}
    Q -->|Tidak| E[/Tampilkan pesan gagal memuat/]
    E --> F([Selesai dengan status 1])
    Q -->|Ya| M[[tampilkan_menu]]
    M --> P[[baca_pilihan]]
    P --> D{Pilihan?}
    D -->|0 atau EOF| X([Selesai dengan status 0])
    D -->|-1| N[/Tampilkan pesan input salah/]
    D -->|1 atau 2| T[[proses_transaksi]]
    D -->|3| C[[cari_kendaraan]]
    D -->|4| A[[tampilkan_denah]]
    D -->|5| R[[cetak_riwayat]]
    D -->|6| U[[tampilkan_daftar_urut]]
    D -->|7| W[[proses_waktu]]
    N --> M
    T --> M
    C --> M
    A --> M
    R --> M
    U --> M
    W --> M
```

```text
START main
    INIT daftar, masuk, riwayat, jumlah, offset
    IF NOT muat_parkir(...) THEN
        OUTPUT "Gagal memuat parkit.dat"
        RETURN 1
    END IF
    WHILE TRUE
        CALL tampilkan_menu(daftar, offset)
        pilihan <- baca_pilihan()
        CASE pilihan OF
            0: RETURN 0
           -1: OUTPUT "Masukkan satu angka 0-7"
         1, 2: jumlah <- proses_transaksi(...)
            3: CALL cari_kendaraan(daftar, masuk)
            4: CALL tampilkan_denah(daftar)
            5: CALL cetak_riwayat(layar, riwayat, jumlah)
            6: CALL tampilkan_daftar_urut(daftar, masuk)
            7: offset <- proses_waktu(...)
        END CASE
    END WHILE
END main
```

## 2. A: Kendaraan masuk dan keluar

### 2.1 `kendaraan_masuk`

```mermaid
flowchart TD
    S([Mulai]) --> P[[baca_plat]]
    P --> V{Plat diterima?}
    V -->|Tidak| X([Kembali tanpa perubahan])
    V -->|Ya| D{Plat sudah aktif atau angka plat tidak didukung?}
    D -->|Ya| E[/Tampilkan alasan penolakan/]
    E --> X
    D -->|Tidak| M[Turunkan jenis kendaraan dari angka plat]
    M --> F[[tampilkan_denah]]
    F --> K{Ada area sesuai jenis yang masih kosong?}
    K -->|Tidak| G[/Tampilkan area penuh/]
    G --> X
    K -->|Ya| I[/Baca kode petak/]
    I --> B{Batal atau EOF?}
    B -->|Ya| X
    B -->|Tidak| A{Kode sah, jenis cocok, dan petak kosong?}
    A -->|Tidak| R[/Tampilkan alasan penolakan/]
    R --> I
    A -->|Ya| T[Simpan plat pada petak di salinan daftar]
    T --> O[/Tampilkan petak yang dipilih/]
    O --> Y([Kembali ke proses transaksi])
```

```text
START kendaraan_masuk(daftar)
    IF NOT baca_plat(plat) THEN
        RETURN
    END IF
    IF plat sudah aktif OR angka plat tidak didukung THEN
        OUTPUT alasan penolakan
        RETURN
    END IF
    area <- B untuk 3000–6999, selain itu A
    CALL tampilkan_denah(daftar)
    IF semua lantai penuh untuk area ini THEN
        OUTPUT "Area penuh di semua lantai"
        RETURN
    END IF
    WHILE TRUE
        INPUT kode petak
        IF kode = 0 OR EOF THEN
            RETURN
        END IF
        IF kode tidak sah untuk area dan lantai THEN
            OUTPUT pesan kode tidak sah
        ELSE
            petak <- indeks dari kode
            IF daftar[petak] kosong THEN
                daftar[petak] <- plat
                OUTPUT petak yang dipilih
                RETURN
            END IF
            OUTPUT "Petak sudah terisi"
        END IF
    END WHILE
END kendaraan_masuk
```

### 2.2 `kendaraan_keluar`

```mermaid
flowchart TD
    S([Mulai]) --> B[[baca_plat dan cari_plat]]
    B --> Q{Plat diterima dan ditemukan?}
    Q -->|Tidak| X([Kembalikan jumlah lama])
    Q -->|Ya| W[[Ambil waktu simulasi]]
    W --> V{Waktu keluar sah dan tidak lebih awal?}
    V -->|Tidak| X
    V -->|Ya| L{Waktu masuk diketahui?}
    L -->|Tidak| M[/Baca durasi manual 0 sampai 1440 menit/]
    L -->|Ya| D[Hitung selisih detik dan bulatkan ke menit]
    M --> A{Durasi dapat digunakan?}
    D --> A
    A -->|Tidak| X
    A -->|Ya| T[[hitung_tarif]]
    T --> F{Biaya valid?}
    F -->|Tidak| X
    F -->|Ya| C[/Tampilkan rincian dan baca konfirmasi/]
    C --> U{Jawaban tepat 1?}
    U -->|Tidak| X
    U -->|Ya| R{Riwayat penuh?}
    R -->|Ya| H[Geser catatan dan buang catatan tertua]
    R -->|Tidak| N[Tambahkan catatan dan kosongkan petak]
    H --> N
    N --> Y([Kembalikan jumlah baru])
```

```text
START kendaraan_keluar(daftar, masuk, riwayat, jumlah, offset)
    IF NOT baca_plat(plat) THEN
        RETURN jumlah
    END IF
    petak <- cari_plat(daftar, plat, 0)
    IF petak < 0 THEN
        OUTPUT "Plat tidak ditemukan"
        RETURN jumlah
    END IF
    keluar <- waktu_simulasi(offset)
    IF keluar = 0 OR keluar < masuk[petak] THEN
        RETURN jumlah
    END IF
    IF masuk[petak] = 0 THEN
        INPUT menit
        IF menit tidak sah atau di luar 0–1440 THEN
            RETURN jumlah
        END IF
    ELSE
        menit <- CEIL((keluar - masuk[petak]) / 60)
        IF menit > INT_MAX THEN
            RETURN jumlah
        END IF
    END IF
    biaya <- hitung_tarif(menit, tarif sesuai jenis petak)
    IF biaya < 0 THEN
        RETURN jumlah
    END IF
    OUTPUT waktu, rincian dan biaya
    INPUT konfirmasi
    IF konfirmasi bukan "1" THEN
        RETURN jumlah
    END IF
    IF jumlah = 20 THEN
        geser catatan dan buang catatan tertua
        jumlah <- jumlah - 1
    END IF
    riwayat[jumlah] <- plat, petak, menit, biaya, masuk[petak], keluar
    daftar[petak] <- ""
    masuk[petak] <- 0
    RETURN jumlah + 1
END kendaraan_keluar
```

### 2.3 Input plat

```mermaid
flowchart TD
    S([Mulai baca_plat]) --> B[[baca_baris]]
    B --> C{EOF atau 0?}
    C -->|Ya| X([Kembalikan 0])
    C -->|Tidak| F{Panjang dan posisi spasi benar?}
    F -->|Tidak| E[/Tampilkan pesan format salah/]
    F -->|Ya| U[[Kapitalisasi dan periksa tiap posisi]]
    U --> V{Semua posisi sah?}
    V -->|Tidak| E
    E --> X
    V -->|Ya| T[Salin plat yang sudah dinormalisasi]
    T --> Y([Kembalikan 1])
```

```text
START huruf_besar(karakter)
    IF karakter dalam a–z THEN
        RETURN huruf kapital yang sesuai
    END IF
    RETURN karakter
END huruf_besar

START baca_plat(plat)
    INPUT baris melalui baca_baris
    IF EOF OR baris = "0" THEN
        RETURN 0
    END IF
    IF pembacaan gagal atau panjang dan posisi spasi salah THEN
        OUTPUT pesan format salah
        RETURN 0
    END IF
    FOR posisi <- 0 TO UKURAN_PLAT - 2
        IF posisi bukan posisi spasi THEN
            karakter <- huruf_besar(baris[posisi])
            IF karakter tidak cocok dengan jenis posisi THEN
                OUTPUT pesan format salah
                RETURN 0
            END IF
            baris[posisi] <- karakter
        END IF
    END FOR
    plat <- baris
    RETURN 1
END baca_plat
```

## 3. B: Simpan, muat, dan jam simulasi

### 3.1 `proses_transaksi`

```mermaid
flowchart TD
    S([Mulai]) --> K[Salin daftar, waktu masuk, dan riwayat]
    K --> T{Pilihan masuk?}
    T -->|Ya| M[[kendaraan_masuk]]
    T -->|Tidak| H[[kendaraan_keluar]]
    M --> N{Petak baru terisi?}
    N -->|Ya| A[Ambil waktu masuk simulasi]
    A --> V{Waktu dapat ditampilkan?}
    V -->|Tidak| X([Kembalikan jumlah lama])
    V -->|Ya| D{Daftar berubah?}
    N -->|Tidak| D
    H --> D
    D -->|Tidak| X
    D -->|Ya| P[[simpan_parkir dengan data sementara]]
    P --> Q{Berhasil?}
    Q -->|Tidak| E[/Tampilkan gagal simpan/]
    E --> X
    Q -->|Ya| C[Terapkan salinan ke data aktif]
    C --> O[/Tampilkan perubahan tersimpan/]
    O --> Y([Kembalikan jumlah baru])
```

```text
START proses_transaksi(pilihan, daftar, masuk, riwayat, jumlah, offset)
    data_kerja <- salinan data aktif
    jumlah_baru <- jumlah
    IF pilihan = 1 THEN
        CALL kendaraan_masuk pada salinan daftar
        FOR petak <- 0 TO JUMLAH_PETAK - 1
            IF petak berubah dari kosong menjadi terisi THEN
                waktu_masuk <- waktu_simulasi(offset)
                IF waktu_masuk tidak dapat ditampilkan THEN
                    RETURN jumlah
                END IF
                catat waktu_masuk pada salinan
                BREAK
            END IF
        END FOR
    ELSE
        jumlah_baru <- kendaraan_keluar pada data kerja
    END IF
    IF daftar tidak berubah THEN
        RETURN jumlah
    END IF
    IF NOT simpan_parkir(data_kerja) THEN
        OUTPUT pesan gagal simpan
        RETURN jumlah
    END IF
    data_aktif <- data_kerja
    OUTPUT "Perubahan tersimpan"
    RETURN jumlah_baru
END proses_transaksi
```

### 3.2 `simpan_parkir`

```mermaid
flowchart TD
    S([Mulai]) --> A[/Buka parkit.dat.tmp/]
    A --> B{Bisa dibuka?}
    B -->|Tidak| X([Kembalikan 0])
    B -->|Ya| W[/Tulis offset, data petak, riwayat, dan END/]
    W --> C[Tutup file dan periksa hasil tulis]
    C --> D{Tulis dan tutup berhasil?}
    D -->|Ya| R[Coba ganti parkit.dat dengan file sementara]
    R --> V{Berhasil?}
    V -->|Ya| Y([Kembalikan 1])
    V -->|Tidak| K[Hapus file sementara]
    D -->|Tidak| K
    K --> X
```

```text
START simpan_parkir(daftar, masuk, riwayat, jumlah, offset)
    OPEN file sementara untuk ditulis
    IF file gagal dibuka THEN
        RETURN 0
    END IF
    WRITE offset
    FOR petak <- 0 TO JUMLAH_PETAK - 1
        IF petak kosong THEN
            WRITE "-"
        ELSE
            WRITE plat dan waktu masuk
        END IF
    END FOR
    FOR catatan <- 0 TO jumlah - 1
        WRITE plat, petak, menit, biaya, waktu masuk, waktu keluar
    END FOR
    WRITE "END"
    CLOSE file
    IF tulis dan tutup berhasil THEN
        IF file utama berhasil diganti dengan file sementara THEN
            RETURN 1
        END IF
    END IF
    hapus file sementara
    RETURN 0
END simpan_parkir
```

### 3.3 `muat_parkir`

```mermaid
flowchart TD
    S([Mulai]) --> A[/Buka parkit.dat/]
    A --> B{Terbuka?}
    B -->|Tidak| M{File tidak ada?}
    M -->|Ya| Y([Kembalikan 1])
    M -->|Tidak| N([Kembalikan 0])
    B -->|Ya| F[/Baca record pertama/]
    F --> O{Format PARKIT-1?}
    O -->|Ya| P[/Baca dan validasi semua slot/]
    O -->|Tidak| T[/Lewati PARKIT-2 bila ada, lalu validasi offset/]
    T --> Q{Offset sah?}
    Q -->|Ya| P
    Q -->|Tidak| X[Tutup file]
    P --> K{Semua slot sah?}
    K -->|Tidak| X
    K -->|Ya| R[/Baca catatan berikutnya/]
    R --> E{Record END?}
    E -->|Tidak| H{Catatan sah dan kuota masih ada?}
    H -->|Ya| C[Tambahkan catatan]
    C --> R
    H -->|Tidak| X
    E -->|Ya| L{Tidak ada record tambahan?}
    L -->|Tidak| X
    L -->|Ya| Z{File berhasil ditutup?}
    Z -->|Ya| Y
    Z -->|Tidak| N
    X --> N
```

```text
START muat_parkir(daftar, masuk, riwayat, jumlah, offset)
    OPEN file utama untuk dibaca
    IF file gagal dibuka THEN
        RETURN kode error berarti file tidak ada
    END IF
    sah <- baca_record berhasil
    lama <- sah AND record pertama = "PARKIT-1"
    IF sah AND NOT lama THEN
        IF record pertama = "PARKIT-2" THEN
            sah <- baca_record berhasil
        END IF
        sah <- sah AND offset valid dan menghasilkan jam yang dapat ditampilkan
    END IF
    FOR petak <- 0 TO JUMLAH_PETAK - 1
        IF NOT sah THEN
            BREAK
        END IF
        sah <- baca dan validasi record slot
        IF sah AND record bukan "-" THEN
            IF NOT lama THEN
                sah <- waktu masuk berupa nol atau timestamp yang dapat ditampilkan
            END IF
            sah <- sah AND plat sesuai jenis petak dan tidak ganda
            IF sah THEN
                daftar[petak] <- plat
            END IF
        END IF
    END FOR
    WHILE sah AND baca_record berhasil
        IF record = "END" THEN
            BREAK
        END IF
        sah <- jumlah < 20 AND detail catatan valid
        IF sah THEN
            simpan catatan dan tambah jumlah
        END IF
    END WHILE
    sah <- sah AND record "END" ditemukan AND tidak ada data tambahan
    CLOSE file
    RETURN sah AND file berhasil ditutup
END muat_parkir
```

### 3.4 Jam dan pembaca file

```mermaid
flowchart TD
    S([Mulai proses_waktu]) --> M[[majukan_waktu]]
    M --> Q{Offset berubah?}
    Q -->|Tidak| X([Kembalikan offset lama])
    Q -->|Ya| P[[simpan_parkir]]
    P --> B{Berhasil?}
    B -->|Ya| Y([Kembalikan offset baru])
    B -->|Tidak| E[/Tampilkan gagal menyimpan jam/]
    E --> X
```

```text
START baca_angka(awal, pemisah, nilai)
    IF karakter pertama bukan digit THEN
        RETURN 0
    END IF
    angka <- konversi desimal dengan strtoll
    IF overflow OR pemisah salah THEN
        RETURN 0
    END IF
    nilai <- angka
    majukan posisi baca jika pemisah bukan akhir string
    RETURN 1
END baca_angka

START baca_record(file, teks, kapasitas)
    READ teks dengan fgets
    IF pembacaan gagal THEN
        IF EOF tanpa error THEN
            RETURN 0
        END IF
        RETURN -1
    END IF
    IF tidak ada newline THEN
        RETURN -1
    END IF
    ganti newline dengan akhir string
    RETURN 1
END baca_record

START plat_snapshot_sah(plat, petak)
    IF panjang, spasi, digit atau huruf kapital tidak sah THEN
        RETURN FALSE
    END IF
    angka <- angka pada plat
    RETURN angka didukung AND jenis angka cocok dengan petak
END plat_snapshot_sah

START majukan_waktu(offset)
    INPUT menit dengan baca_baris dan baca_angka
    IF pembacaan gagal OR offset baru terlalu besar OR jam baru tidak dapat ditampilkan THEN
        RETURN offset
    END IF
    RETURN offset + menit * 60
END majukan_waktu

START proses_waktu(daftar, masuk, riwayat, jumlah, offset)
    calon <- majukan_waktu(offset)
    IF calon = offset THEN
        RETURN offset
    END IF
    IF simpan_parkir(..., calon) THEN
        RETURN calon
    END IF
    OUTPUT pesan gagal simpan
    RETURN offset
END proses_waktu
```

## 4. C: Menu, input, dan tabel

```mermaid
flowchart TD
    S([Mulai tampilkan_daftar_urut]) --> K{Daftar kosong?}
    K -->|Ya| E[/Tampilkan belum ada kendaraan/]
    E --> X([Kembali])
    K -->|Tidak| M[/Tampilkan submenu urut/]
    M --> R[[baca_baris]]
    R --> B{0 atau EOF?}
    B -->|Ya| X
    B -->|Tidak| Q{Pilihan 1 sampai 3?}
    Q -->|Tidak| P[/Tampilkan pesan input salah/]
    P --> R
    Q -->|Ya| U[[urutkan_petak]]
    U --> T[[cetak_daftar_kendaraan]]
    T --> X
```

```text
START format_waktu(nilai, teks)
    IF nilai positif, muat dalam time_t, dan dapat diformat sebagai jam lokal THEN
        teks <- waktu berformat YYYY-MM-DD HH:MM:SS
        RETURN 1
    END IF
    teks <- "-"
    RETURN 0
END format_waktu

START waktu_simulasi(offset)
    sekarang <- waktu sistem
    IF sekarang tidak sah OR penjumlahan melampaui batas THEN
        RETURN 0
    END IF
    RETURN sekarang + offset
END waktu_simulasi

START cetak_baris_menu(teks, rata_tengah)
    sisa <- lebar teks menu - panjang teks
    kiri <- 0
    IF rata_tengah AND sisa > 0 THEN
        kiri <- sisa DIV 2
    END IF
    OUTPUT teks dengan spasi kiri dan kanan di dalam bingkai
END cetak_baris_menu

START tampilkan_menu(daftar, offset)
    hitung petak kosong dan terisi total
    OUTPUT judul, kapasitas, baris kosong dan jam simulasi
    FOR lantai <- 0 TO JUMLAH_LANTAI - 1
        hitung keterisian mobil dan motor
        OUTPUT ringkasan lantai
    END FOR
    OUTPUT pilihan 0–7 dan penutup panel
END tampilkan_menu

START baca_baris(teks, kapasitas)
    READ karakter
    WHILE karakter bukan newline dan bukan EOF
        IF karakter NUL OR buffer penuh THEN
            tandai input tidak sah
        ELSE
            tambahkan karakter ke buffer
        END IF
        READ karakter
    END WHILE
    IF EOF AND (buffer kosong OR terjadi error) THEN
        RETURN 0
    END IF
    hapus CR penutup jika ada dan akhiri string
    IF input sah THEN
        RETURN 1
    END IF
    RETURN -1
END baca_baris

START baca_pilihan()
    OUTPUT prompt
    hasil <- baca_baris(masukan)
    IF hasil = 0 THEN
        RETURN 0
    END IF
    IF hasil = 1 AND masukan satu digit 0–7 THEN
        RETURN nilai angka
    END IF
    RETURN -1
END baca_pilihan

START cetak_daftar_kendaraan(judul, daftar, masuk, urutan, jumlah)
    OUTPUT judul, bingkai dan kepala tabel
    FOR baris <- 0 TO jumlah - 1
        petak <- urutan[baris]
        OUTPUT plat, jenis, kode petak dan waktu masuk lokal
    END FOR
    OUTPUT penutup tabel
END cetak_daftar_kendaraan

START tampilkan_daftar_urut(daftar, masuk)
    IF semua petak kosong THEN
        OUTPUT pesan daftar kosong
        RETURN
    END IF
    OUTPUT pilihan urut
    WHILE TRUE
        INPUT pilihan melalui baca_baris
        IF pilihan = 0 OR EOF THEN
            RETURN
        END IF
        IF pilihan sah dalam 1–3 THEN
            CALL urutkan_petak
            CALL cetak_daftar_kendaraan
            RETURN
        END IF
        OUTPUT pesan input salah
    END WHILE
END tampilkan_daftar_urut

START cetak_riwayat(tujuan, riwayat, jumlah)
    IF jumlah = 0 THEN
        OUTPUT pesan riwayat kosong
        RETURN
    END IF
    OUTPUT kepala tabel
    FOR catatan <- 0 TO jumlah - 1
        format waktu masuk dan keluar
        OUTPUT satu baris riwayat ke tujuan
    END FOR
    OUTPUT penutup tabel
END cetak_riwayat
```

## 5. D: Denah, cari, dan urut

### 5.1 Denah dan pencarian

```mermaid
flowchart TD
    S([Mulai tampilkan_denah]) --> I[Mulai dari lantai 1]
    I --> Q{Masih ada lantai?}
    Q -->|Tidak| K[/Tampilkan indikator status/]
    K --> X([Kembali])
    Q -->|Ya| H[/Cetak judul dan jalur atas/]
    H --> A[[tampilkan_area mobil]]
    A --> R[/Cetak arah menuju lantai lain/]
    R --> B[[tampilkan_area motor]]
    B --> F{Lantai 1?}
    F -->|Ya| E[/Cetak jalan keluar/]
    F -->|Tidak| T[/Cetak jalur kembali/]
    E --> L[Lanjut ke lantai berikutnya]
    T --> L
    L --> Q
```

```mermaid
flowchart TD
    S([Mulai cari_kendaraan]) --> P[[baca_plat]]
    P --> Q{Plat diterima?}
    Q -->|Tidak| X([Kembali])
    Q -->|Ya| C[[cari_plat mulai dari indeks 0]]
    C --> F{Indeks ditemukan?}
    F -->|Ya| T[[cetak_daftar_kendaraan dengan satu baris]]
    F -->|Tidak| E[/Tampilkan tidak ditemukan/]
    T --> X
    E --> X
```

```text
START kode_huruf_petak(petak)
    IF petak MOD 12 < 8 THEN
        RETURN "A"
    END IF
    RETURN "B"
END kode_huruf_petak

START kode_nomor_petak(petak)
    posisi <- petak MOD 12
    IF kode_huruf_petak(petak) = "B" THEN
        posisi <- posisi - 8
    END IF
    RETURN 10 * (petak DIV 12 + 1) + posisi + 1
END kode_nomor_petak

START jenis_petak(petak)
    IF kode_huruf_petak(petak) = "A" THEN
        RETURN "Mobil"
    END IF
    RETURN "Motor"
END jenis_petak

START cari_plat(daftar, plat, petak)
    IF petak >= JUMLAH_PETAK THEN
        RETURN -1
    END IF
    IF daftar[petak] tidak kosong AND daftar[petak] = plat THEN
        RETURN petak
    END IF
    RETURN cari_plat(daftar, plat, petak + 1)
END cari_plat

START hitung_petak_kosong(daftar, awal, jumlah)
    kosong <- 0
    FOR petak <- awal TO awal + jumlah - 1
        IF daftar[petak] kosong THEN
            kosong <- kosong + 1
        END IF
    END FOR
    RETURN kosong
END hitung_petak_kosong

START tampilkan_baris_petak(daftar, awal, jumlah)
    FOR baris <- 0 TO 3
        OUTPUT sisi kiri
        FOR petak <- awal TO awal + jumlah - 1
            OUTPUT garis atas atau bawah, kode petak, atau status sesuai baris
        END FOR
        OUTPUT sisi kanan
    END FOR
END tampilkan_baris_petak

START tampilkan_jalur(judul, ujung, arah)
    OUTPUT sisi kiri dan garis sebelum judul
    OUTPUT judul
    OUTPUT garis berikutnya dengan penanda arah jika judul kosong
    OUTPUT ujung jalur
END tampilkan_jalur

START tampilkan_area(daftar, awal, jumlah)
    hitung petak kosong dan cetak label
    FOR posisi <- 0 TO jumlah - 1 STEP 4
        IF posisi > 0 THEN
            CALL tampilkan_jalur untuk pemisah
        END IF
        CALL tampilkan_baris_petak untuk maksimal empat petak
    END FOR
END tampilkan_area

START tampilkan_denah(daftar)
    FOR lantai <- 1 TO JUMLAH_LANTAI
        OUTPUT judul dan jalur atas
        CALL tampilkan_area untuk mobil
        OUTPUT penanda antar lantai
        CALL tampilkan_area untuk motor
        IF lantai = 1 THEN
            OUTPUT jalan keluar
        ELSE
            OUTPUT jalur kembali
        END IF
    END FOR
    OUTPUT indikator kosong dan terisi
END tampilkan_denah

START cari_kendaraan(daftar, masuk)
    IF NOT baca_plat(plat) THEN
        RETURN
    END IF
    petak <- cari_plat(daftar, plat, 0)
    IF petak >= 0 THEN
        CALL cetak_daftar_kendaraan untuk satu baris
    ELSE
        OUTPUT pesan tidak ditemukan
    END IF
END cari_kendaraan
```

### 5.2 `urutkan_petak`

```mermaid
flowchart TD
    S([Mulai]) --> I[Siapkan jumlah nol dan mulai indeks petak pertama]
    I --> Q{Masih ada petak?}
    Q -->|Tidak| X([Kembalikan jumlah])
    Q -->|Ya| A{Petak terisi?}
    A -->|Tidak| L[Lanjut ke petak berikutnya]
    A -->|Ya| B{Urut petak?}
    B -->|Ya| O[Tambahkan indeks di akhir]
    B -->|Tidak| C[Tentukan posisi dengan menggeser indeks yang harus muncul setelahnya]
    C --> T[Sisipkan indeks pada posisi tersebut]
    O --> J[Tambah jumlah]
    T --> J
    J --> L
    L --> Q
```

```text
START urutkan_petak(daftar, masuk, pilihan, urutan)
    jumlah <- 0
    FOR petak <- 0 TO JUMLAH_PETAK - 1
        IF daftar[petak] tidak kosong THEN
            posisi <- jumlah
            WHILE pilihan bukan urut petak AND posisi > 0
                sebelumnya <- urutan[posisi - 1]
                IF urut waktu AND waktu kedua petak berbeda THEN
                    pindah <- waktu saat ini diketahui AND
                              (waktu sebelumnya tidak diketahui OR waktu sebelumnya lebih baru)
                ELSE
                    pindah <- plat sebelumnya lebih besar dari plat saat ini
                END IF
                IF NOT pindah THEN
                    BREAK
                END IF
                urutan[posisi] <- sebelumnya
                posisi <- posisi - 1
            END WHILE
            urutan[posisi] <- petak
            jumlah <- jumlah + 1
        END IF
    END FOR
    RETURN jumlah
END urutkan_petak
```

## 6. E: `hitung_tarif`

```mermaid
flowchart TD
    S([Mulai]) --> Q{Menit nonnegatif dan tarif 2000 atau 5000?}
    Q -->|Tidak| X([Kembalikan -1])
    Q -->|Ya| H[Hitung jam dengan pembagian bulat]
    H --> R{Ada sisa menit?}
    R -->|Ya| J[Tambah satu jam]
    R -->|Tidak| M{Jam masih nol?}
    J --> M
    M -->|Ya| O[Gunakan satu jam]
    M -->|Tidak| V{Perkalian muat dalam int?}
    O --> V
    V -->|Tidak| X
    V -->|Ya| Y([Kembalikan jam dikali tarif])
```

```text
START hitung_tarif(menit, tarif_per_jam)
    IF menit < 0 OR tarif bukan 2000 atau 5000 THEN
        RETURN -1
    END IF
    jam <- menit DIV 60
    IF menit MOD 60 <> 0 THEN
        jam <- jam + 1
    END IF
    IF jam = 0 THEN
        jam <- 1
    END IF
    IF jam > INT_MAX DIV tarif_per_jam THEN
        RETURN -1
    END IF
    RETURN jam * tarif_per_jam
END hitung_tarif
```

## 7. Diagram fungsi pembantu

Diagram pada bagian ini bisa ditempatkan di lampiran. Fungsi keluaran yang hanya mencetak format tetap diringkas sebagai subproses di diagram pemanggil.

### 7.1 Pencarian rekursif (`cari_plat`)

```mermaid
flowchart TD
    S([Mulai dengan indeks petak]) --> Q{Indeks mencapai jumlah petak?}
    Q -->|Ya| N([Kembalikan -1])
    Q -->|Tidak| M{Petak terisi dan plat cocok?}
    M -->|Ya| I([Kembalikan indeks ini])
    M -->|Tidak| R[[cari_plat dengan indeks berikutnya]]
    R --> X([Kembalikan hasil rekursi])
```

### 7.2 Pembaca masukan (`baca_baris`)

```mermaid
flowchart TD
    S([Mulai]) --> I[Siapkan buffer dan tanda valid]
    I --> R[/Baca karakter/]
    R --> Q{Newline atau EOF?}
    Q -->|Tidak| B{Karakter NUL atau buffer penuh?}
    B -->|Ya| N[Tandai input tidak sah]
    B -->|Tidak| A[Tambahkan karakter ke buffer]
    N --> R
    A --> R
    Q -->|Ya| E{EOF dan buffer kosong atau terjadi error?}
    E -->|Ya| Z([Kembalikan 0])
    E -->|Tidak| T[Buang CR di akhir bila ada dan akhiri string]
    T --> V{Input sah?}
    V -->|Ya| Y([Kembalikan 1])
    V -->|Tidak| X([Kembalikan -1])
```

### 7.3 Pilihan menu (`baca_pilihan`)

```mermaid
flowchart TD
    S([Mulai]) --> P[/Tampilkan prompt 0 sampai 7/]
    P --> R[[baca_baris]]
    R --> E{Hasil 0?}
    E -->|Ya| Z([Kembalikan 0])
    E -->|Tidak| D{Hasil 1 dan tepat satu digit 0 sampai 7?}
    D -->|Ya| Y([Kembalikan nilai digit])
    D -->|Tidak| N([Kembalikan -1])
```

### 7.4 Usulan offset baru (`majukan_waktu`)

```mermaid
flowchart TD
    S([Mulai]) --> P[/Minta jumlah menit/]
    P --> R[[baca_baris]]
    R --> Q{Baris lengkap dan sah?}
    Q -->|Tidak| X([Kembalikan offset lama])
    Q -->|Ya| B[[baca_angka]]
    B --> A{Angka sah dan offset baru tidak melampaui batas?}
    A -->|Tidak| E[/Tampilkan jumlah menit tidak valid/]
    A -->|Ya| W[[Periksa jam baru dengan waktu_simulasi dan format_waktu]]
    W --> V{Jam dapat ditampilkan?}
    V -->|Ya| Y([Kembalikan offset ditambah menit dalam detik])
    V -->|Tidak| E
    E --> X
```

### 7.5 Riwayat (`cetak_riwayat`)

```mermaid
flowchart TD
    S([Mulai]) --> Q{Ada catatan?}
    Q -->|Tidak| K[/Tampilkan riwayat kosong/]
    K --> X([Kembali])
    Q -->|Ya| H[/Cetak kepala tabel/]
    H --> I[Mulai dari catatan pertama]
    I --> A{Masih ada catatan?}
    A -->|Ya| F[[format_waktu untuk masuk dan keluar]]
    F --> T[/Cetak satu baris ke tujuan/]
    T --> J[Lanjutkan ke catatan berikutnya]
    J --> A
    A -->|Tidak| B[/Cetak garis penutup/]
    B --> X
```
