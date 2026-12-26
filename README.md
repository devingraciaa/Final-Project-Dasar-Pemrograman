# Final Project Dasar Pemrograman (C) — Inventory Toko Bangunan
 Devine Gracia Margareth - 5025261166

## Deskripsi Singkat Aplikasi
Aplikasi CLI (Command Line Interface) berbasis bahasa C untuk Windows yang digunakan mengelola stok barang toko bangunan. Data barang dibagi ke dalam 5 kelompok utama dan disimpan ke file teks (`inventory.txt`) agar perubahan tidak hilang setelah program ditutup.

## Daftar File, Fungsi, dan Format Data

| File | Fungsi Utama |
| :--- | :--- |
| `main.c` | Kode sumber utama: mendefinisikan struktur data item (`struct Item`), membaca dan menulis file teks, menangani navigasi menu (panah dan shortcut huruf), serta menjalankan fitur tambah, ubah, hapus, dan tampilkan data. |
| `inventory.txt` | File penyimpanan data inventori berbasis teks yang dibaca saat program mulai dan diperbarui saat data berubah atau aplikasi ditutup. |
| `README.md` | Dokumentasi proyek yang memuat deskripsi, struktur file, format data, cara kompilasi, dan panduan penggunaan. |

### Kelompok Data
Aplikasi mengelompokkan barang ke dalam 5 kategori berikut:

| No | Kelompok (`kelompok`) | Contoh Barang |
| :---: | :--- | :--- |
| 1 | `semen` | Semen Portland 40kg |
| 2 | `cat` | Cat Tembok 5L |
| 3 | `keramik` | Keramik Lantai 40x40 |
| 4 | `sanitasi` | Kran Air Stainless |
| 5 | `elektronik` | Lampu LED 12W |

### Format Isi `inventory.txt`
Setiap baris merepresentasikan satu item dengan format:

```text
kelompok|nama|deskripsi|harga
```

- `kelompok`: salah satu nama kategori (`semen`, `cat`, `keramik`, `sanitasi`, `elektronik`).
- `nama`: nama barang.
- `deskripsi`: keterangan singkat barang.
- `harga`: angka bulat tanpa titik atau awalan `Rp`.

Contoh isi awal (minimal 1 item per kelompok):

```text
semen|Semen Portland 40kg|Semen abu serbaguna|64000
cat|Cat Tembok 5L|Cat matte putih tulang|185000
keramik|Keramik Lantai 40x40|Keramik motif marmer putih|75000
sanitasi|Kran Air Stainless|Kran taman ukuran setengah inci|45000
elektronik|Lampu LED 12W|Lampu hemat energi cahaya putih|32000
```

## Cara Penggunaan Aplikasi

### 1. Kompilasi Program
Buka CMD atau Terminal di folder proyek, lalu kompilasi menggunakan GCC:

```bat
gcc main.c -o app.exe
```

*(Alternatif di Code::Blocks dengan MinGW: buka proyek atau file lalu tekan `F9` untuk Build & Run.)*

### 2. Menjalankan Aplikasi
Pastikan `inventory.txt` berada di folder yang sama dengan `app.exe`, lalu jalankan:

```bat
app.exe
```

### 3. Navigasi & Command Menu
Pilihan menu dapat digeser menggunakan **Panah Atas / Bawah + Enter**, atau langsung menekan huruf shortcut:
- `T` — **Tambah Data**: menambahkan 1 item baru ke kelompok yang dipilih.
- `U` — **Ubah Data**: mengubah nama, deskripsi, atau harga item (kosongkan lalu tekan Enter jika bagian tertentu tidak ingin diubah).
- `H` — **Hapus Data**: menghapus item terpilih setelah konfirmasi `y/n`.
- `I` — **Tampilkan Data**: menampilkan seluruh daftar barang per kelompok di terminal.
- `K` — **Keluar**: keluar dari aplikasi dan menyimpan status data terakhir ke `inventory.txt`.

### 4. Alur Penggunaan Singkat
1. **Cek data awal:** buka `inventory.txt` untuk memastikan data setiap kelompok.
2. **Tambah data:** pilih `T`, tentukan kelompok, isi nama, deskripsi, dan harga, lalu cek kembali tampilan lewat `I` dan isi `inventory.txt`.
3. **Ubah data:** pilih `U`, pilih item yang akan diperbarui, masukkan nilai baru (atau kosongkan field yang tetap), lalu verifikasi hasilnya.
4. **Hapus data:** pilih `H`, pilih item, konfirmasi penghapusan, lalu pastikan item sudah hilang di terminal maupun `inventory.txt`.
5. **Simpan & uji ulang:** keluar lewat `K`, tutup/buka ulang `inventory.txt` di Notepad jika sedang terbuka, lalu jalankan ulang `app.exe` dan tekan `I` untuk memastikan perubahan bertahan.
