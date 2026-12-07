// Modul Utilitas: Validasi masukan, perhitungan tanggal kalender, dan penyimpanan berkas (<fstream>)
#include <iostream>
#include <sstream>
#include <fstream>
#include <cstdlib>
#include "sipus.h"

// Mengubah seluruh karakter ASCII pada string menjadi huruf kecil
string keHurufKecil(string s) {
    for (char& c : s) c = tolower((unsigned char)c);
    return s;
}

// Menghitung jumlah hari dalam suatu bulan dengan memperhitungkan tahun kabisat Gregorian
static int hariDalamBulan(int b, int y) {
    int h[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool kabisat = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    return (b == 2 && kabisat) ? 29 : h[b - 1];
}

// Memeriksa validitas tanggal kalender
bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1900 || t.tahun > 2100 || t.bulan < 1 || t.bulan > 12 || t.hari < 1)
        return false;
    return t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

// Menambahkan sejumlah hari pada suatu tanggal (mendukung lintas bulan & lintas tahun)
Tanggal tambahHari(Tanggal t, int hari) {
    for (int i = 0; i < hari; i++) {
        t.hari++;
        if (t.hari > hariDalamBulan(t.bulan, t.tahun)) {
            t.hari = 1;
            t.bulan++;
            if (t.bulan > 12) { t.bulan = 1; t.tahun++; }
        }
    }
    return t;
}

// Mengubah tanggal menjadi nomor hari serial untuk menghitung selisih hari secara akurat
static int nomorHari(const Tanggal& t) {
    int y = t.tahun, m = t.bulan;
    if (m < 3) { y--; m += 12; }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * (m - 3) + 2) / 5 + t.hari;
}

// Menghitung selisih hari antara tanggal awal dan tanggal akhir
int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return nomorHari(akhir) - nomorHari(awal);
}

// Memvalidasi format kode 6 karakter dengan awalan 3 huruf diikuti 3 digit angka
bool formatKode(const string& k, const string& awalan) {
    if (k.size() != 6 || k.substr(0, 3) != awalan) return false;
    for (int i = 3; i < 6; i++)
        if (!isdigit((unsigned char)k[i])) return false;
    return true;
}

// Membaca satu baris input dari pengguna secara aman
static string bacaBaris(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput habis, program berhenti.\n"; exit(0); }
    return s;
}

// Membaca bilangan bulat dalam rentang [lo, hi] dengan validasi berulang
int bacaAngka(const string& prompt, int lo, int hi) {
    while (true) {
        istringstream in(bacaBaris(prompt));
        int x; char sisa;
        if ((in >> x) && !(in >> sisa) && x >= lo && x <= hi) return x;
        cout << "Masukan tidak valid. Isi angka " << lo << " - " << hi << ".\n";
    }
}

// Membaca string teks yang tidak boleh kosong
string bacaTeks(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (!s.empty()) return s;
        cout << "Tidak boleh kosong.\n";
    }
}

// Membaca dan memvalidasi tanggal dalam format "hari bulan tahun"
Tanggal bacaTanggal(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt + "(hari bulan tahun, mis. 3 11 2026): ");
        for (char& c : s) if (c == '/') c = ' ';
        istringstream in(s);
        Tanggal t; char sisa;
        if ((in >> t.hari >> t.bulan >> t.tahun) && !(in >> sisa) && tanggalValid(t)) return t;
        cout << "Tanggal tidak valid.\n";
    }
}

// Fitur Tambahan A: Penyimpanan dan Pemuatan Data Berkas Teks (<fstream>)

bool simpanSemuaData(const DaftarBuku& b, const DaftarAnggota& a, const DaftarTransaksi& t,
                     const string& awalanBerkas) {
    ofstream fb(awalanBerkas + "_buku.txt");
    ofstream fa(awalanBerkas + "_anggota.txt");
    ofstream ft(awalanBerkas + "_transaksi.txt");
    if (!fb || !fa || !ft) return false;

    fb << b.n << "\n";
    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        fb << x.kode << "|" << x.judul << "|" << x.penulis << "|"
           << x.kategori << "|" << x.tahun << "|" << x.stok << "|" << x.totalDipinjam << "\n";
    }

    fa << a.n << "\n";
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        fa << x.id << "|" << x.nama << "|" << x.prodi << "|" << x.sedangPinjam << "\n";
    }

    ft << t.n << "\n";
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        ft << x.nomor << "|" << x.idAnggota << "|" << x.kodeBuku << "|"
           << x.tglPinjam.hari << "|" << x.tglPinjam.bulan << "|" << x.tglPinjam.tahun << "|"
           << x.tglKembali.hari << "|" << x.tglKembali.bulan << "|" << x.tglKembali.tahun << "|"
           << (x.selesai ? 1 : 0) << "|" << x.denda << "\n";
    }
    return true;
}

bool muatSemuaData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
                   const string& awalanBerkas) {
    ifstream fb(awalanBerkas + "_buku.txt");
    ifstream fa(awalanBerkas + "_anggota.txt");
    ifstream ft(awalanBerkas + "_transaksi.txt");
    if (!fb || !fa || !ft) return false;

    string baris;
    // Muat data buku
    if (!getline(fb, baris)) return false;
    int jumlahBuku = 0;
    { istringstream in(baris); if (!(in >> jumlahBuku) || jumlahBuku < 0) return false; }
    b.n = 0;
    for (int i = 0; i < jumlahBuku; i++) {
        if (!getline(fb, baris)) return false;
        istringstream ss(baris);
        Buku x; string kat, thn, stk, dip;
        if (!getline(ss, x.kode, '|') || !getline(ss, x.judul, '|') ||
            !getline(ss, x.penulis, '|') || !getline(ss, kat, '|') ||
            !getline(ss, thn, '|') || !getline(ss, stk, '|') || !getline(ss, dip))
            return false;
        istringstream(kat) >> x.kategori;
        istringstream(thn) >> x.tahun;
        istringstream(stk) >> x.stok;
        istringstream(dip) >> x.totalDipinjam;
        if (b.n == b.kapasitas) perbesar(b.data, b.n, b.kapasitas);
        b.data[b.n++] = x;
    }

    // Muat data anggota
    if (!getline(fa, baris)) return false;
    int jumlahAnggota = 0;
    { istringstream in(baris); if (!(in >> jumlahAnggota) || jumlahAnggota < 0) return false; }
    a.n = 0;
    for (int i = 0; i < jumlahAnggota; i++) {
        if (!getline(fa, baris)) return false;
        istringstream ss(baris);
        Anggota x; string pinjam;
        if (!getline(ss, x.id, '|') || !getline(ss, x.nama, '|') ||
            !getline(ss, x.prodi, '|') || !getline(ss, pinjam))
            return false;
        istringstream(pinjam) >> x.sedangPinjam;
        if (a.n == a.kapasitas) perbesar(a.data, a.n, a.kapasitas);
        a.data[a.n++] = x;
    }

    // Muat data transaksi
    if (!getline(ft, baris)) return false;
    int jumlahTransaksi = 0;
    { istringstream in(baris); if (!(in >> jumlahTransaksi) || jumlahTransaksi < 0) return false; }
    t.n = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (!getline(ft, baris)) return false;
        istringstream ss(baris);
        Transaksi x; string sNo, ph, pb, pt, kh, kb, kt, sSel, sDen;
        int selesaiInt = 0;
        if (!getline(ss, sNo, '|') || !getline(ss, x.idAnggota, '|') ||
            !getline(ss, x.kodeBuku, '|') || !getline(ss, ph, '|') ||
            !getline(ss, pb, '|') || !getline(ss, pt, '|') ||
            !getline(ss, kh, '|') || !getline(ss, kb, '|') ||
            !getline(ss, kt, '|') || !getline(ss, sSel, '|') || !getline(ss, sDen))
            return false;
        istringstream(sNo) >> x.nomor;
        istringstream(ph) >> x.tglPinjam.hari;
        istringstream(pb) >> x.tglPinjam.bulan;
        istringstream(pt) >> x.tglPinjam.tahun;
        istringstream(kh) >> x.tglKembali.hari;
        istringstream(kb) >> x.tglKembali.bulan;
        istringstream(kt) >> x.tglKembali.tahun;
        istringstream(sSel) >> selesaiInt;
        x.selesai = (selesaiInt != 0);
        istringstream(sDen) >> x.denda;
        if (t.n == t.kapasitas) perbesar(t.data, t.n, t.kapasitas);
        t.data[t.n++] = x;
    }
    return true;
}
