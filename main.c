#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define MAX_ITEM 200
#define JUMLAH_KELOMPOK 5
#define FILE_DATA "inventory.txt"

typedef struct {
    char kelompok[32];
    char nama[100];
    char deskripsi[256];
    long long harga;
} Item;

const char *KELOMPOK[JUMLAH_KELOMPOK] = {
    "semen",
    "cat",
    "keramik",
    "sanitasi",
    "elektronik"
};

const char *MENU_LABEL[5] = {
    "(T)ambah Data",
    "(U)bah Data",
    "(H)apus Data",
    "Tampi(I)kan Data",
    "(K)eluar"
};

Item daftar[MAX_ITEM];
int jumlah_item = 0;

void bersihkan_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

void buang_sisa_baris(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void baca_baris_aman(char *buf, size_t ukuran) {
    if (fgets(buf, (int)ukuran, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    bersihkan_newline(buf);
}

int indeks_kelompok(const char *nama_kelompok) {
    for (int i = 0; i < JUMLAH_KELOMPOK; i++) {
        if (strcmp(KELOMPOK[i], nama_kelompok) == 0) {
            return i;
        }
    }
    return -1;
}

void muat_data(void) {
    FILE *fp = fopen(FILE_DATA, "r");
    if (fp == NULL) {
        jumlah_item = 0;
        return;
    }

    char baris[600];
    jumlah_item = 0;

    while (jumlah_item < MAX_ITEM && fgets(baris, sizeof(baris), fp) != NULL) {
        bersihkan_newline(baris);
        if (strlen(baris) == 0) continue;

        char *k = strtok(baris, "|");
        char *n = strtok(NULL, "|");
        char *d = strtok(NULL, "|");
        char *h = strtok(NULL, "|");

        if (k && n && d && h && indeks_kelompok(k) != -1) {
            strncpy(daftar[jumlah_item].kelompok, k, sizeof(daftar[jumlah_item].kelompok) - 1);
            daftar[jumlah_item].kelompok[sizeof(daftar[jumlah_item].kelompok) - 1] = '\0';

            strncpy(daftar[jumlah_item].nama, n, sizeof(daftar[jumlah_item].nama) - 1);
            daftar[jumlah_item].nama[sizeof(daftar[jumlah_item].nama) - 1] = '\0';

            strncpy(daftar[jumlah_item].deskripsi, d, sizeof(daftar[jumlah_item].deskripsi) - 1);
            daftar[jumlah_item].deskripsi[sizeof(daftar[jumlah_item].deskripsi) - 1] = '\0';

            daftar[jumlah_item].harga = atoll(h);
            jumlah_item++;
        }
    }

    fclose(fp);
}

void simpan_data(void) {
    FILE *fp = fopen(FILE_DATA, "w");
    if (fp == NULL) {
        printf("Gagal menyimpan ke %s\n", FILE_DATA);
        return;
    }

    for (int i = 0; i < jumlah_item; i++) {
        fprintf(fp, "%s|%s|%s|%lld\n",
                daftar[i].kelompok,
                daftar[i].nama,
                daftar[i].deskripsi,
                daftar[i].harga);
    }

    fclose(fp);
}

void jeda_konsol(void) {
    printf("\nTekan tombol apa saja untuk kembali ke menu...");
    _getch();
}

void ganti_karakter_pipa(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '|') s[i] = '/';
    }
}

void tambah_data(void) {
    system("cls");
    printf("=== TAMBAH DATA BAHAN BANGUNAN ===\n");

    if (jumlah_item >= MAX_ITEM) {
        printf("Kapasitas data penuh (%d item).\n", MAX_ITEM);
        jeda_konsol();
        return;
    }

    printf("Pilih kelompok:\n");
    for (int i = 0; i < JUMLAH_KELOMPOK; i++) {
        printf("  %d. %s\n", i + 1, KELOMPOK[i]);
    }

    int pil = 0;
    do {
        printf("Masukkan nomor kelompok (1-%d): ", JUMLAH_KELOMPOK);
        if (scanf("%d", &pil) != 1) {
            buang_sisa_baris();
            pil = 0;
        } else {
            buang_sisa_baris();
        }
    } while (pil < 1 || pil > JUMLAH_KELOMPOK);

    Item baru;
    strcpy(baru.kelompok, KELOMPOK[pil - 1]);

    printf("Nama menu: ");
    baca_baris_aman(baru.nama, sizeof(baru.nama));
    ganti_karakter_pipa(baru.nama);

    printf("Deskripsi menu: ");
    baca_baris_aman(baru.deskripsi, sizeof(baru.deskripsi));
    ganti_karakter_pipa(baru.deskripsi);

    long long harga = -1;
    do {
        printf("Harga (angka saja): ");
        if (scanf("%lld", &harga) != 1 || harga < 0) {
            buang_sisa_baris();
            harga = -1;
            printf("Input harga tidak valid.\n");
        } else {
            buang_sisa_baris();
        }
    } while (harga < 0);
    baru.harga = harga;

    daftar[jumlah_item] = baru;
    jumlah_item++;
    simpan_data();

    printf("\nData berhasil ditambahkan dan disimpan ke %s.\n", FILE_DATA);
    jeda_konsol();
}

void tampilkan_daftar_bernNomor(void) {
    for (int i = 0; i < jumlah_item; i++) {
        printf("[%d] (%s) %s - Rp%lld\n    Deskripsi: %s\n",
               i + 1,
               daftar[i].kelompok,
               daftar[i].nama,
               daftar[i].harga,
               daftar[i].deskripsi);
    }
}

void ubah_data(void) {
    system("cls");
    printf("=== UBAH DATA BAHAN BANGUNAN ===\n");

    if (jumlah_item == 0) {
        printf("Belum ada data untuk diubah.\n");
        jeda_konsol();
        return;
    }

    tampilkan_daftar_bernNomor();

    int idx = 0;
    printf("\nPilih nomor item yang ingin diubah (0 untuk batal): ");
    if (scanf("%d", &idx) != 1) {
        buang_sisa_baris();
        printf("Input tidak valid.\n");
        jeda_konsol();
        return;
    }
    buang_sisa_baris();

    if (idx == 0) return;
    if (idx < 1 || idx > jumlah_item) {
        printf("Nomor item tidak ditemukan.\n");
        jeda_konsol();
        return;
    }

    Item *it = &daftar[idx - 1];
    char buffer[256];

    printf("\nKosongkan lalu tekan Enter jika tidak ingin mengubah field tersebut.\n");

    printf("Nama baru [%s]: ", it->nama);
    baca_baris_aman(buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        ganti_karakter_pipa(buffer);
        strncpy(it->nama, buffer, sizeof(it->nama) - 1);
        it->nama[sizeof(it->nama) - 1] = '\0';
    }

    printf("Deskripsi baru [%s]: ", it->deskripsi);
    baca_baris_aman(buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        ganti_karakter_pipa(buffer);
        strncpy(it->deskripsi, buffer, sizeof(it->deskripsi) - 1);
        it->deskripsi[sizeof(it->deskripsi) - 1] = '\0';
    }

    printf("Harga baru [%lld]: ", it->harga);
    baca_baris_aman(buffer, sizeof(buffer));
    if (strlen(buffer) > 0) {
        long long harga_baru = atoll(buffer);
        if (harga_baru >= 0) {
            it->harga = harga_baru;
        } else {
            printf("Harga tidak valid, harga lama dipertahankan.\n");
        }
    }

    simpan_data();
    printf("\nData berhasil diperbarui.\n");
    jeda_konsol();
}

void hapus_data(void) {
    system("cls");
    printf("=== HAPUS DATA BAHAN BANGUNAN ===\n");

    if (jumlah_item == 0) {
        printf("Belum ada data untuk dihapus.\n");
        jeda_konsol();
        return;
    }

    tampilkan_daftar_bernNomor();

    int idx = 0;
    printf("\nPilih nomor item yang ingin dihapus (0 untuk batal): ");
    if (scanf("%d", &idx) != 1) {
        buang_sisa_baris();
        printf("Input tidak valid.\n");
        jeda_konsol();
        return;
    }
    buang_sisa_baris();

    if (idx == 0) return;
    if (idx < 1 || idx > jumlah_item) {
        printf("Nomor item tidak ditemukan.\n");
        jeda_konsol();
        return;
    }

    printf("Yakin hapus \"%s\"? (y/n): ", daftar[idx - 1].nama);
    char konf = (char)getchar();
    buang_sisa_baris();

    if (tolower((unsigned char)konf) == 'y') {
        for (int i = idx - 1; i < jumlah_item - 1; i++) {
            daftar[i] = daftar[i + 1];
        }
        jumlah_item--;
        simpan_data();
        printf("Data berhasil dihapus.\n");
    } else {
        printf("Penghapusan dibatalkan.\n");
    }

    jeda_konsol();
}

void tampilkan_data(void) {
    system("cls");
    printf("=== DAFTAR INVENTORY PER KELOMPOK ===\n");

    for (int k = 0; k < JUMLAH_KELOMPOK; k++) {
        printf("\n--- Kelompok: %s ---\n", KELOMPOK[k]);
        int ada = 0;
        for (int i = 0; i < jumlah_item; i++) {
            if (strcmp(daftar[i].kelompok, KELOMPOK[k]) == 0) {
                printf("  * %s | Rp%lld\n    %s\n",
                       daftar[i].nama,
                       daftar[i].harga,
                       daftar[i].deskripsi);
                ada = 1;
            }
        }
        if (!ada) {
            printf("  (Belum ada item)\n");
        }
    }

    jeda_konsol();
}

void jalankan_aksi_menu(int pilihan, int *jalan) {
    switch (pilihan) {
        case 0: tambah_data(); break;
        case 1: ubah_data(); break;
        case 2: hapus_data(); break;
        case 3: tampilkan_data(); break;
        case 4: *jalan = 0; break;
        default: break;
    }
}

void gambar_menu(int terpilih) {
    system("cls");
    printf("========================================\n");
    printf("     INVENTORY TOKO BANGUNAN (FP C)     \n");
    printf("========================================\n");
    printf("Gunakan Panah Atas/Bawah + Enter,\n");
    printf("atau tekan huruf shortcut: T, U, H, I, K\n\n");

    for (int i = 0; i < 5; i++) {
        if (i == terpilih) {
            printf("  > [%s] <\n", MENU_LABEL[i]);
        } else {
            printf("    %s\n", MENU_LABEL[i]);
        }
    }
}

int main(void) {
    muat_data();

    int terpilih = 0;
    int jalan = 1;

    while (jalan) {
        gambar_menu(terpilih);
        int ch = _getch();

        if (ch == 0 || ch == 224) {
            int panah = _getch();
            if (panah == 72) {
                terpilih = (terpilih - 1 + 5) % 5;
            } else if (panah == 80) {
                terpilih = (terpilih + 1) % 5;
            }
        } else if (ch == 13) {
            jalankan_aksi_menu(terpilih, &jalan);
        } else {
            char huruf = (char)tolower((unsigned char)ch);
            if (huruf == 't') jalankan_aksi_menu(0, &jalan);
            else if (huruf == 'u') jalankan_aksi_menu(1, &jalan);
            else if (huruf == 'h') jalankan_aksi_menu(2, &jalan);
            else if (huruf == 'i' || huruf == 'l') jalankan_aksi_menu(3, &jalan);
            else if (huruf == 'k') jalankan_aksi_menu(4, &jalan);
        }
    }

    simpan_data();
    printf("\nProgram selesai. Data tersimpan di %s.\n", FILE_DATA);
    return 0;
}
