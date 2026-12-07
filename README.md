# Nusantara Tour & Travel — Aplikasi Sistem Pariwisata & Travel

Proyek Ujian Akhir Semester (UAS) Praktikum Struktur Data Semester Ganjil T.A. 2026/2027 — Program Studi Ilmu Komputer, Fakultas Ilmu Komputer dan Teknologi Informasi, Universitas Sumatera Utara.

## Identitas Kelompok
* **Nama Kelompok:** Mindfulness ala maudy
* **Versi Soal:** Versi B (Sistem Pariwisata & Travel)

### Anggota Kelompok
| No | Nama Lengkap | NIM |
| :---: | :--- | :---: |
| 1 | Arie Ardinata Kusuma | 251401046 |
| 2 | Tora Eleazar Tarigan | 251401037 |
| 3 | Athallah Muhammad Maajid | 251401040 |
| 4 | Yuvensius Motifasi Daeli | 251401025 |
| 5 | Natanael Marbun Lumbangaol | 251401022 |

---

## Deskripsi Program
**Nusantara Tour & Travel** adalah aplikasi berbasis terminal (*Command Line Interface / CLI*) yang dirancang untuk membantu wisatawan dan admin agen perjalanan dalam mengelola paket wisata, menyusun rencana perjalanan (*itinerary*), menghitung estimasi biaya transportasi, serta merancang rute operasional *shuttle bus* antardestinasi secara efisien.

Aplikasi ini mengelola **20 dataset paket wisata** (kategori *Alam, Kuliner, Sejarah,* dan *Hiburan*) serta merepresentasikan **10 titik lokasi wisata** (`Titik 0` hingga `Titik 9`) dalam bentuk graf berbobot dengan tarif transportasi **Rp 3.500/km**.

### Fitur Utama & Implementasi Struktur Data
1. **Pengurutan Paket Wisata (*Sorting*)**
   Mengurutkan daftar paket wisata berdasarkan kategori maupun harga tiket dari termurah ke termahal (*ascending*) dan sebaliknya (*descending*).
2. **Pencarian Paket Berdasarkan ID (*Hash Table*)**
   Menyimpan seluruh data paket wisata ke dalam struktur *Hash Table* berdasarkan ID Paket (`201`–`220`) untuk pencarian detail paket secara cepat.
3. **Pencarian Paket Berdasarkan Nama Destinasi & Harga (*Searching*)**
   Mencari paket wisata berdasarkan kata kunci nama destinasi menggunakan *Linear Search* serta filter kisaran harga tiket menggunakan *Binary Search*.
4. **Manajemen Keranjang Booking & Riwayat Pemesanan (*Array & Hash Table*)**
   Menambahkan dan menghapus paket wisata ke dalam daftar *itinerary* sementara menggunakan *Array*, melakukan konfirmasi pemesanan (*checkout*), serta melacak detail riwayat pemesanan menggunakan *Hash Table* berdasarkan `ID Booking`.
5. **Simulasi Rekomendasi Urutan Kunjungan Wisata (*Graph Traversal — BFS & DFS*)**
   Menampilkan urutan penelusuran seluruh titik wisata yang terhubung mulai dari Bandara/Terminal Pusat (`Titik 0`) menggunakan metode *Breadth-First Search* (jangkauan terdekat) dan *Depth-First Search* (eksplorasi jalur mendalam).
6. **Perhitungan Rute Terpendek & Biaya Transportasi (*Shortest Path — Dijkstra*)**
   Menghitung lintasan rute terpendek dan estimasi biaya transportasi (tarif Rp 3.500/km) dari `Titik 0` menuju titik wisata tujuan pilihan pengguna.
7. **Perencanaan Jalur Shuttle Bus Wisata (*Minimum Spanning Tree*)**
   Menentukan jalur koneksi minimum yang menghubungkan seluruh titik wisata (`Titik 0` sampai `Titik 9`) agar operasional *shuttle bus* keliling memiliki total jarak tempuh seminimal mungkin.

---

## Link Video Presentasi YouTube
* **Judul Video:** `UAS StrukturData_Nusantara Tour & Travel_Mindfulness ala maudy`
* **Link YouTube:** [Masukkan Link Video YouTube di Sini]
