// Modul Anggota (F2: Kelola data anggota perpustakaan dengan array dinamis)
#include <iostream>
#include <iomanip>
#include "sipus.h"

// Mengalokasikan array dinamis anggota dengan kapasitas awal tertentu
void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// Membebaskan memori array dinamis anggota dan mereset pointer ke nullptr
void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Mencari record anggota berdasarkan ID; mengembalikan pointer ke record atau nullptr
Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

// F2: Menambahkan anggota baru setelah memvalidasi format ID "AG-xxx" dan keunikan ID
bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!formatKode(a.id, "AG-") || cariAnggota(d, a.id) != nullptr) return false;
    if (d.n == d.kapasitas) perbesar(d.data, d.n, d.kapasitas);
    d.data[d.n++] = a;
    return true;
}

// F2: Memperbarui nama dan program studi anggota tanpa mengubah ID maupun jumlah pinjaman aktif
bool ubahAnggota(DaftarAnggota& d, const string& id, const string& nama, const string& prodi) {
    Anggota* p = cariAnggota(d, id);
    if (p == nullptr) return false;
    p->nama = nama;
    p->prodi = prodi;
    return true;
}

// F2: Menampilkan seluruh daftar anggota perpustakaan dalam format tabel
void tampilkanSemuaAnggota(const DaftarAnggota& d) {
    cout << left << setw(8) << "ID" << setw(22) << "Nama" << setw(20) << "Prodi"
         << right << setw(10) << "Dipinjam" << "\n";
    for (int i = 0; i < d.n; i++)
        cout << left << setw(8) << d.data[i].id << setw(22) << d.data[i].nama
             << setw(20) << d.data[i].prodi << right << setw(10) << d.data[i].sedangPinjam << "\n";
    cout << "Jumlah: " << d.n << " anggota (kapasitas array: " << d.kapasitas << ")\n";
}