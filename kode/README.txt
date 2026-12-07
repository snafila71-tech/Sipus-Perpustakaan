SiPus - Sistem Peminjaman Perpustakaan Mini (Tugas Besar PSD)
Kelompok : 12
Anggota 1: Sarah Nafila Hawwa
NIM : 260530911100
Anggota 2: Ni Kadek Kesya Putri
NIM : 260530911089
Repositori: https://github.com/snafila71-tech/Sipus-Perpustakaan.git

Fitur Tambahan yang Diimplementasikan:
1. Penyimpanan & pemuatan berkas teks (<fstream>) ke sipus_buku.txt, sipus_anggota.txt, sipus_transaksi.txt
2. Merge sort rekursif untuk pengurutan judul buku beserta penghitung operasi perbandingan
3. Antrean reservasi buku stok 0 menggunakan singly linked list manual (new/delete)
4. Fitur undo transaksi peminjaman/pengembalian terakhir menggunakan stack manual

Kompilasi program utama:
  g++ -std=c++17 -Wall -o sipus main.cpp buku.cpp anggota.cpp transaksi.cpp util.cpp
Kompilasi pengujian:
  g++ -std=c++17 -Wall -o uji uji.cpp buku.cpp anggota.cpp transaksi.cpp util.cpp
  .\uji
Dengan Valgrind (Linux / Codespaces):
  sudo apt update && sudo apt install valgrind -y
  g++ -std=c++17 -g -o uji_vg uji.cpp buku.cpp anggota.cpp transaksi.cpp util.cpp
  valgrind --leak-check=full ./uji_vg