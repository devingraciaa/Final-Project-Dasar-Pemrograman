# Inventory Toko Bangunan (Final Project Dasar Pemrograman)
Devine Gracia Margareth - 5025261166

## Deskripsi Singkat Aplikasi
Program CLI sederhana menggunakan bahasa C di Windows buat mengatur stok toko bangunan. Datanya dibagi ke 5 kelompok (`semen`, `cat`, `keramik`, `sanitasi`, `elektronik`) dan disimpan ke file teks biar tidak hilang waktu program ditutup.

## Daftar File, Fungsi, dan Format Data
- `main.c` — kode utama program: nyimpan `struct Item`, baca/tulis file teks, bikin menu panah/shortcut, dan ngurus tambah, ubah, hapus, serta tampilkan data.
- `inventory.txt` — file data inventori dalam bentuk teks (dibuat/diupdate otomatis waktu program jalan).
- `README.md` — catatan singkat tentang proyek dan cara pakainya.

### Format tiap baris di `inventory.txt`:
```text
kelompok|nama|deskripsi|harga

## Cara Memakai Aplikasi

### Kompilasi & Jalankan
1. Buka proyek (main.c) di Code::Blocks (GNU GCC MinGW), lalu tekan  F9 atau Build and Run.
2. Alternatif lewat CMD di folder proyek: `gcc main.c -o app.exe`, lalu jalankan `app.exe`.
3. Pastikan `inventory.txt` berada di folder kerja yang sama saat program dijalankan.

### Navigasi & Command Menuo
Pilih menu dengan Panah Atas / Bawah + Enter, atau tekan huruf shortcut-nya:
- `T` untuk (T)ambah Data: menambah 1 item ke salah satu dari 5 kelompok (`semen`, `cat`, `keramik`, `sanitasi`, `elektronik`).
- `U` untuk (U)bah Data: mengubah nama, deskripsi, atau harga item (kosongkan lalu Enter jika tidak ingin diubah).
- `H` untuk (H)apus Data: menghapus 1 item dengan konfirmasi `y/n`.
- `I` untuk Tampi(I)kan Data: menampilkan seluruh item per kelompok (pastikan ke asisten jika di kelas memakai `L`).
- `K` untuk (K)eluar: keluar dari aplikasi dan menyimpan perubahan ke `inventory.txt`.

