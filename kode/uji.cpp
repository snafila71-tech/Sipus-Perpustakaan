#include <iostream>
#include <sstream>
#include <cstdio>
#include "sipus.h"

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

void bagian(const string& judul) {
    cout << "\n== " << judul << " ==\n";
}

int cariJudulSenyap(const DaftarBuku& d, const string& kata) {
    ostringstream sampah;
    streambuf* asli = cout.rdbuf(sampah.rdbuf());
    int hasil = cariJudul(d, kata);
    cout.rdbuf(asli);
    return hasil;
}
int riwayatSenyap(const Transaksi arr[], int n, const string& id) {
    ostringstream sampah;
    streambuf* asli = cout.rdbuf(sampah.rdbuf());
    int hasil = riwayatRekursif(arr, n, id);
    cout.rdbuf(asli);
    return hasil;
}

void hapusFileSementara() {
    remove("uji_tmp_anggota.txt");
    remove("uji_tmp_buku.txt");
    remove("uji_tmp_transaksi.txt");
}

int main() {
    hapusFileSementara();
    DaftarBuku d;
    DaftarAnggota a;
    DaftarTransaksi t;
    inisialisasi(d, 2);
    inisialisasi(a, 2);
    inisialisasi(t, 2);

    bagian("F1 - Kelola Buku");
    tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 2, 0});
    tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 3, 0});
    tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});   // memicu pembesaran
    tambahBuku(d, {"BK-004", "Jaringan", "Rina", 2, 2021, 1, 0});
    cek(d.n == 4 && d.kapasitas >= 4, "F1 array buku membesar");
    cek(!tambahBuku(d, {"BK-001", "X", "Y", 0, 2020, 1, 0}), "F1 kode ganda ditolak");
    cek(!tambahBuku(d, {"B-1", "X", "Y", 0, 2020, 1, 0}), "F1 format kode salah ditolak");
    cek(!tambahBuku(d, {"BK-009", "X", "Y", 7, 2020, 1, 0}), "F1 kategori di luar rentang ditolak");
    cek(ubahBuku(d, "BK-004", {"BK-004", "Jaringan Komputer", "Rina", 2, 2021, 5, 0}) &&
        cariKode(d, "BK-004")->stok == 5, "F1 ubah buku");
    cek(!ubahBuku(d, "BK-999", {"BK-999", "X", "Y", 0, 2020, 1, 0}), "F1 ubah buku tak ada ditolak");
    cariKode(d, "BK-004")->stok = 1;
    tambahBuku(d, {"BK-005", "Sementara", "Z", 4, 2020, 1, 0});
    cek(hapusBuku(d, "BK-005") && d.n == 4, "F1 hapus buku");
    cek(!hapusBuku(d, "BK-999"), "F1 hapus buku tak ada ditolak");

    bagian("F2 - Kelola Anggota");
    tambahAnggota(a, {"AG-001", "Ani", "IF", 0});
    tambahAnggota(a, {"AG-002", "Budi", "SI", 0});
    tambahAnggota(a, {"AG-003", "Citra", "IF", 0});
    cek(a.n == 3 && a.kapasitas >= 3, "F2 array anggota membesar");
    cek(!tambahAnggota(a, {"AG-001", "Lain", "IF", 0}), "F2 ID ganda ditolak");
    cek(ubahAnggota(a, "AG-003", "Citra D", "TI") && cariAnggota(a, "AG-003")->prodi == "TI", "F2 ubah anggota");

    bagian("F3 - Peminjaman");
    cek(pinjamBuku(t, d, a, "AG-001", "BK-001", {1, 11, 2026}), "F3 pinjam berhasil");
    cek(cariKode(d, "BK-001")->stok == 2 && cariAnggota(a, "AG-001")->sedangPinjam == 1 && t.n == 1,
        "F3 stok, jumlah pinjam, transaksi terbarui");
    pinjamBuku(t, d, a, "AG-001", "BK-002", {1, 11, 2026});
    pinjamBuku(t, d, a, "AG-001", "BK-003", {1, 11, 2026});
    cek(t.n == 3 && t.kapasitas >= 3, "F3 array transaksi membesar");
    cek(!pinjamBuku(t, d, a, "AG-001", "BK-004", {1, 11, 2026}), "F3 buku ke-4 ditolak");
    cek(pinjamBuku(t, d, a, "AG-002", "BK-004", {5, 12, 2026}), "F3 pinjam buku stok terakhir");
    string alasan;
    cek(!pinjamBuku(t, d, a, "AG-003", "BK-004", {5, 12, 2026}, &alasan) && alasan == "Stok buku habis.",
        "F3 stok 0 ditolak");
    cek(!pinjamBuku(t, d, a, "AG-999", "BK-001", {1, 11, 2026}), "F3 anggota tak ada ditolak");
    cek(!pinjamBuku(t, d, a, "AG-003", "BK-999", {1, 11, 2026}), "F3 buku tak ada ditolak");
    cek(bukuSedangDipinjam(t, "BK-003"), "F3 buku yang dipinjam terdeteksi");

    bagian("F4 - Pengembalian dan Denda");
    cek(kembalikanBuku(t, d, a, 1, {8, 11, 2026}) && t.data[0].denda == 0, "F4 tepat waktu (hari ke-7) denda 0");
    cek(kembalikanBuku(t, d, a, 2, {11, 11, 2026}) && t.data[1].denda == 3000, "F4 terlambat 3 hari = Rp3000");
    cek(!kembalikanBuku(t, d, a, 2, {12, 11, 2026}), "F4 kembali dua kali ditolak");
    cek(!kembalikanBuku(t, d, a, 3, {30, 10, 2026}), "F4 tanggal kembali sebelum pinjam ditolak");
    cek(!kembalikanBuku(t, d, a, 99, {12, 11, 2026}), "F4 nomor transaksi tak ada ditolak");
    cek(cariKode(d, "BK-001")->stok == 3 && cariAnggota(a, "AG-001")->sedangPinjam == 1, "F4 stok dan jumlah pinjam pulih");
    int telat, denda;
    hitungDenda({25, 2, 2028}, {8, 3, 2028}, telat, denda);
    cek(telat == 5 && denda == 5000, "F4 denda lintas bulan, tahun kabisat");
    cek(selisihHari({30, 12, 2026}, {2, 1, 2027}) == 3, "F4 selisih hari lintas tahun");
    cek(tambahHari({30, 12, 2026}, 7).tahun == 2027 && tambahHari({30, 12, 2026}, 7).hari == 6, "F4 tambah hari lintas tahun");
    cek(!tanggalValid({31, 4, 2026}) && tanggalValid({29, 2, 2028}), "validasi tanggal");

    bagian("F5 - Pencarian");
    urutkanKode(d);
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-003") == 2, "F5 binary search rekursif ketemu");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-999") == -1, "F5 kode tidak ada");
    cek(cariKode(d, "BK-999") == nullptr, "F5 cariKode tidak ada = nullptr");
    cek(cariJudulSenyap(d, "STRUKTUR") == 1, "F5 cari judul tidak peka huruf");
    cek(cariJudulSenyap(d, "tidak-ada-xyz") == 0, "F5 cari judul tidak cocok");

    bagian("F6 - Pengurutan");
    urutkanJudul(d);
    cek(d.data[0].judul == "Algoritma" && d.data[3].judul == "Struktur Data", "F6 urut judul");
    urutkanDipinjam(d);
    cek(d.data[0].totalDipinjam >= d.data[1].totalDipinjam && d.data[1].totalDipinjam >= d.data[3].totalDipinjam,
        "F6 urut jumlah dipinjam");
    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[3].kode == "BK-004", "F6 urut kode (record utuh tertukar)");

    bagian("F7 - Rekap Kategori x Bulan");
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, d, rekap, 2026);
    cek(rekap[0][10] == 2 && rekap[1][10] == 1 && rekap[2][11] == 1, "F7 isi rekap kategori x bulan");
    isiRekap(t, d, rekap, 2025);
    cek(rekap[0][10] == 0, "F7 tahun lain kosong");
    isiRekap(t, d, rekap);
    int semua = 0;
    for (int k = 0; k < JML_KATEGORI; k++)
        for (int m = 0; m < JML_BULAN; m++) semua += rekap[k][m];
    cek(semua == t.n, "F7 total seluruh sel = jumlah transaksi");

    bagian("F8 - Total Denda dan Riwayat (Rekursif)");
    cek(totalDendaRekursif(t.data, t.n) == 3000, "F8 total denda rekursif");
    cek(totalDendaRekursif(t.data, 0) == 0, "F8 total denda array kosong");
    cek(riwayatSenyap(t.data, t.n, "AG-001") == 3, "F8 riwayat anggota (3 transaksi)");
    cek(riwayatSenyap(t.data, t.n, "AG-003") == 0, "F8 riwayat anggota tanpa transaksi");

    bagian("Fitur Tambahan A - Penyimpanan Berkas (<fstream>)");
    cek(simpanSemuaData(d, a, t, "uji_tmp"), "FT-A simpan data ke berkas berhasil");
    DaftarBuku dMuat; DaftarAnggota aMuat; DaftarTransaksi tMuat;
    inisialisasi(dMuat, 2); inisialisasi(aMuat, 2); inisialisasi(tMuat, 2);
    cek(muatSemuaData(dMuat, aMuat, tMuat, "uji_tmp"), "FT-A muat data dari berkas berhasil");
    cek(dMuat.n == d.n && aMuat.n == a.n && tMuat.n == t.n, "FT-A jumlah record hasil muat sesuai");
    bebaskan(dMuat); bebaskan(aMuat); bebaskan(tMuat);

    bagian("Fitur Tambahan B - Merge Sort Rekursif");
    DaftarBuku dMerge;
    inisialisasi(dMerge, 4);
    tambahBuku(dMerge, {"BK-004", "Jaringan", "Rina", 2, 2021, 1, 0});
    tambahBuku(dMerge, {"BK-002", "Struktur Data", "Wati", 0, 2024, 2, 0});
    tambahBuku(dMerge, {"BK-001", "Algoritma", "Budi", 0, 2023, 3, 0});
    tambahBuku(dMerge, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
    int cmpMerge = 0;
    mergeSortJudul(dMerge, cmpMerge);
    cek(dMerge.data[0].judul == "Algoritma" && dMerge.data[3].judul == "Struktur Data" && cmpMerge > 0,
        "FT-B merge sort mengurutkan judul dengan benar");
    bebaskan(dMerge);

    bagian("Fitur Tambahan C - Antrean Reservasi (Linked List)");
    AntreanReservasi q;
    inisialisasi(q);
    string alRes;
    cek(!tambahReservasi(q, d, a, "AG-001", "BK-001", {6, 12, 2026}, &alRes),
        "FT-C reservasi buku berstok > 0 ditolak");
    cek(tambahReservasi(q, d, a, "AG-003", "BK-004", {6, 12, 2026}, &alRes) && q.jumlah == 1,
        "FT-C reservasi buku stok 0 berhasil masuk linked list");
    cek(!tambahReservasi(q, d, a, "AG-003", "BK-004", {6, 12, 2026}, &alRes),
        "FT-C reservasi ganda ditolak");
    string idTerpilih;
    cek(prosesReservasiBerikutnya(q, "BK-004", idTerpilih) && idTerpilih == "AG-003" && q.jumlah == 0,
        "FT-C dequeue reservasi berikutnya berhasil");
    bebaskan(q);

    bagian("Fitur Tambahan D - Undo Transaksi Terakhir (Stack)");
    StackUndo sUndo;
    inisialisasi(sUndo);
    string infoUndo;
    int stokAwal = cariKode(d, "BK-001")->stok;
    cek(pinjamBuku(t, d, a, "AG-002", "BK-001", {7, 12, 2026}, nullptr, &sUndo),
        "FT-D pinjam dengan pencatatan stack undo");
    cek(undoTransaksiTerakhir(sUndo, t, d, a, infoUndo) && cariKode(d, "BK-001")->stok == stokAwal,
        "FT-D undo transaksi peminjaman terakhir memulihkan stok");
    cek(!undoTransaksiTerakhir(sUndo, t, d, a, infoUndo),
        "FT-D undo pada stack kosong ditolak");
    bebaskan(sUndo);

    bagian("Memori");
    bebaskan(d);
    bebaskan(a);
    bebaskan(t);
    cek(d.data == nullptr && a.data == nullptr && t.data == nullptr && q.head == nullptr && sUndo.top == nullptr,
        "memori dinamis dan node pointer dibebaskan");

    hapusFileSementara();        
    cout << "\n" << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}