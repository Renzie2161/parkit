#include <stdio.h>
#include <string.h>

/* Tukar indeks, bukan data plat: kode petak tetap mengikuti plat aslinya. */
void urutkan_petak(char plat[][11], int urutan[], int jumlah)
{
    for (int putaran = 0; putaran < jumlah - 1; putaran++) 
    {
        for (int posisi = 0; posisi < jumlah - 1 - putaran; posisi++) 
        {
            int kiri = urutan[posisi];
            int kanan = urutan[posisi + 1];
            if (strcmp(plat[kiri], plat[kanan]) > 0)
            {
                urutan[posisi] = kanan;
                urutan[posisi + 1] = kiri;
            }
        }
    }
}

int main(void)
{
    char plat[3][11] = {"Z 1234 ABC", "", "D 1111 AAA"};
    int urutan[3] = {0, 1, 2};
    int jumlah_terisi = 0;

    
    for (int i = 0; i < 3; i++) 
    {
        if (plat[i][0] != '\0') 
        {
            urutan[jumlah_terisi] = i;
            jumlah_terisi++;
        }
    }

    urutkan_petak(plat, urutan, jumlah_terisi);

    for(int posisi = 0; posisi < jumlah_terisi; posisi ++)
    {
        int petak = urutan[posisi];
        printf("%s | A%d\n", plat[petak], petak + 1);
    }
    return 0;
}

/* Hasil awal: B di A2, D di A3, Z di A1. Coba kosongkan plat A2.
   Jangan masukkan indeks petak kosong ke urutan. Hasil baru: D lalu Z.
   Di parkit.c, boleh memakai bubble sort ini atau algoritma urut lain. */
