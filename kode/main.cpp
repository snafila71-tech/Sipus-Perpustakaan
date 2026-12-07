// Program Utama SiPus: Integrasi antarmuka konsol dan seluruh modul struktur data
#include <iostream>
#include "sipus.h"

// Mencetak tanggal dalam format DD/MM/YYYY
static void cetakTanggal(const Tanggal& t) {
    cout << t.hari << "/" << t.bulan << "/" << t.tahun;
}

// Membaca input field buku baru dari pengguna
static Buku bacaBuku(const string& kode) {
    Buku x;
    x.kode = kode;
    x.judul = bacaTeks("Judul: ");
    x.penulis = bacaTeks("Penulis: ");
    for (int i = 0; i < JML_KATEGORI; i++) cout << i << "=" << NAMA_KATEGORI[i] << "  ";
    x.kategori = bacaAngka("\nKategori: ", 0, JML_KATEGORI - 1);
    x.tahun = bacaAngka("Tahun terbit: ", 1000, 2100);
    x.stok = bacaAngka("Stok: ", 0, 1000);
    x.totalDipinjam = 0;
    return x;
}

// Sub-menu pengelolaan buku (F1)
static void menuBuku(DaftarBuku& b, const DaftarTransaksi& t) {
    int p;
    do {
        cout << "\n--- KELOLA BUKU ---\n1. Tambah  2. Ubah  3. Hapus  0. Kembali\n";
        p = bacaAngka("Pilihan: ", 0, 3);
        if (p == 1) {
            string kode = bacaTeks("Kode buku (BK-001): ");
            Buku x = bacaBuku(kode);
            cout << (tambahBuku(b, x) ? ">> Buku ditambahkan.\n"
                                      : ">> Gagal: kode salah format atau sudah dipakai.\n");
        } else if (p == 2) {
            string kode = bacaTeks("Kode buku yang diubah: ");
            if (cariKode(b, kode) == nullptr) { cout << ">> Buku tidak ditemukan.\n"; continue; }
            Buku x = bacaBuku(kode);
            cout << (ubahBuku(b, kode, x) ? ">> Buku diubah.\n" : ">> Gagal mengubah.\n");
        } else if (p == 3) {
            string kode = bacaTeks("Kode buku yang dihapus: ");
            if (bukuSedangDipinjam(t, kode)) cout << ">> Ditolak: buku masih dipinjam.\n";
            else cout << (hapusBuku(b, kode) ? ">> Buku dihapus.\n" : ">> Buku tidak ditemukan.\n");
        }
    } while (p != 0);
}

// Sub-menu pengelolaan anggota (F2)
static void menuAnggota(DaftarAnggota& a) {
    int p;
    do {
        cout << "\n--- KELOLA ANGGOTA ---\n1. Tambah  2. Ubah  3. Tampil  0. Kembali\n";
        p = bacaAngka("Pilihan: ", 0, 3);
        if (p == 1) {
            Anggota x;
            x.id = bacaTeks("ID anggota (AG-001): ");
            x.nama = bacaTeks("Nama: ");
            x.prodi = bacaTeks("Prodi: ");
            x.sedangPinjam = 0;
            cout << (tambahAnggota(a, x) ? ">> Anggota ditambahkan.\n"
                                         : ">> Gagal: ID salah format atau sudah dipakai.\n");
        } else if (p == 2) {
            string id = bacaTeks("ID anggota yang diubah: ");
            if (cariAnggota(a, id) == nullptr) { cout << ">> Anggota tidak ditemukan.\n"; continue; }
            string nama = bacaTeks("Nama baru: ");
            string prodi = bacaTeks("Prodi baru: ");
            ubahAnggota(a, id, nama, prodi);
            cout << ">> Anggota diubah.\n";
        } else if (p == 3) tampilkanSemuaAnggota(a);
    } while (p != 0);
}

// Sub-menu tampilan & pengurutan daftar buku (F6 + Fitur Tambahan B: Merge Sort)
static void menuDaftarBuku(DaftarBuku& b) {
    int u = bacaAngka("Urutkan: 0.Tanpa urut 1.Kode 2.Judul 3.Terbanyak 4.Bandingkan Merge vs Selection Sort: ", 0, 4);
    if (u == 1) urutkanKode(b);
    else if (u == 2) urutkanJudul(b);
    else if (u == 3) urutkanDipinjam(b);
    else if (u == 4) {
        if (b.n == 0) { cout << ">> Daftar buku masih kosong.\n"; return; }
        // Salin sementara array buku untuk menguji Selection Sort vs Merge Sort pada data identik
        DaftarBuku salinan;
        inisialisasi(salinan, b.kapasitas);
        for (int i = 0; i < b.n; i++) salinan.data[i] = b.data[i];
        salinan.n = b.n;

        int cmpSelection = 0, cmpMerge = 0;
        selectionSortJudul(salinan, cmpSelection);
        mergeSortJudul(b, cmpMerge);
        bebaskan(salinan);

        cout << ">> Hasil Pengurutan Judul (" << b.n << " buku):\n"
             << "   - Selection Sort : " << cmpSelection << " operasi perbandingan\n"
             << "   - Merge Sort     : " << cmpMerge << " operasi perbandingan\n";
    }
    tampilkanSemuaBuku(b);
}

// Sub-menu pencarian buku berdasarkan judul maupun kode (F5)
static void menuCari(DaftarBuku& b) {
    int p = bacaAngka("Cari berdasarkan 1.Potongan judul 2.Kode: ", 1, 2);
    if (p == 1) {
        if (cariJudul(b, bacaTeks("Potongan judul: ")) == 0) cout << ">> Tidak ada judul yang cocok.\n";
    } else {
        urutkanKode(b);                                    // prasyarat binary search: data terurut
        string kode = bacaTeks("Kode buku: ");
        int i = binarySearchKode(b.data, 0, b.n - 1, kode);
        if (i < 0) cout << ">> Kode tidak ditemukan.\n";
        else cout << ">> Ditemukan: " << b.data[i].judul << " (stok " << b.data[i].stok << ")\n";
    }
}

// Sub-menu peminjaman buku (F3) + opsi masuk antrean reservasi jika stok habis (Fitur Tambahan C)
static void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                       AntreanReservasi& q, StackUndo& undoStack) {
    string id = bacaTeks("ID anggota : ");
    string kode = bacaTeks("Kode buku  : ");
    Tanggal tgl = bacaTanggal("Tanggal     ");
    string alasan;
    if (pinjamBuku(t, b, a, id, kode, tgl, &alasan, &undoStack)) {
        cout << ">> Berhasil. Nomor transaksi: " << t.data[t.n - 1].nomor << "\n>> Batas kembali: ";
        cetakTanggal(tambahHari(tgl, LAMA_PINJAM));
        cout << " (" << LAMA_PINJAM << " hari)\n";
    } else {
        cout << ">> Gagal: " << alasan << "\n";
        if (alasan == "Stok buku habis.") {
            int pilih = bacaAngka("Masukkan anggota ke antrean reservasi buku ini? (1=Ya, 0=Tidak): ", 0, 1);
            if (pilih == 1) {
                string alasanRes;
                if (tambahReservasi(q, b, a, id, kode, tgl, &alasanRes))
                    cout << ">> Berhasil masuk antrean reservasi (posisi ke-" << q.jumlah << ").\n";
                else
                    cout << ">> Gagal reservasi: " << alasanRes << "\n";
            }
        }
    }
}

// Sub-menu pengembalian buku (F4) + pemberitahuan antrean reservasi berikutnya
static void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                        AntreanReservasi& q, StackUndo& undoStack) {
    cout << "Peminjaman yang belum dikembalikan:\n";
    tampilkanTransaksi(t, true);
    int nomor = bacaAngka("Nomor transaksi: ", 1, 1000000);
    Tanggal tgl = bacaTanggal("Tanggal kembali ");
    string alasan;
    if (kembalikanBuku(t, b, a, nomor, tgl, &alasan, &undoStack)) {
        Transaksi* tr = cariTransaksi(t, nomor);
        int denda = tr->denda;
        cout << ">> Berhasil dikembalikan. Terlambat " << denda / DENDA_HARIAN
             << " hari, denda Rp" << denda << "\n";
        string idBerikutnya;
        if (prosesReservasiBerikutnya(q, tr->kodeBuku, idBerikutnya)) {
            cout << ">> [NOTIFIKASI RESERVASI] Buku " << tr->kodeBuku
                 << " dialokasikan untuk antrean berikutnya: " << idBerikutnya << "\n";
        }
    } else cout << ">> Gagal: " << alasan << "\n";
}

// Sub-menu laporan rekap bulanan, total denda rekursif, dan riwayat anggota (F7 & F8)
static void menuLaporan(DaftarTransaksi& t, const DaftarBuku& b, DaftarAnggota& a) {
    int p;
    do {
        cout << "\n--- LAPORAN ---\n1. Rekap kategori x bulan  2. Total denda  3. Riwayat anggota  4. Semua transaksi  0. Kembali\n";
        p = bacaAngka("Pilihan: ", 0, 4);
        if (p == 1) {
            int rekap[JML_KATEGORI][JML_BULAN];
            int tahun = bacaAngka("Tahun (0 = semua tahun): ", 0, 2100);
            isiRekap(t, b, rekap, tahun);
            tampilRekap(rekap, NAMA_KATEGORI, tahun);
        } else if (p == 2) {
            cout << ">> Total denda seluruh transaksi: Rp" << totalDendaRekursif(t.data, t.n) << "\n";
        } else if (p == 3) {
            string id = bacaTeks("ID anggota: ");
            Anggota* x = cariAnggota(a, id);
            if (x == nullptr) { cout << ">> Anggota tidak ditemukan.\n"; continue; }
            cout << "Riwayat " << x->nama << ":\n";
            if (riwayatRekursif(t.data, t.n, id) == 0) cout << "(belum ada transaksi)\n";
        } else if (p == 4) tampilkanTransaksi(t, false);
    } while (p != 0);
}

// Mengisi data contoh awal untuk mempercepat demonstrasi aplikasi
static void isiContoh(DaftarBuku& b, DaftarAnggota& a) {
    tambahBuku(b, {"BK-001", "Dasar Pemrograman C++", "Budi", 0, 2023, 3, 0});
    tambahBuku(b, {"BK-002", "Struktur Data", "Sari", 0, 2024, 2, 0});
    tambahBuku(b, {"BK-003", "Basis Data Relasional", "Andi", 1, 2022, 1, 0});
    tambahBuku(b, {"BK-004", "Jaringan Komputer", "Rina", 2, 2021, 2, 0});
    tambahBuku(b, {"BK-005", "Kalkulus Dasar", "Dewi", 3, 2020, 4, 0});
    tambahAnggota(a, {"AG-001", "Ani", "Informatika", 0});
    tambahAnggota(a, {"AG-002", "Budi", "Sistem Informasi", 0});
    cout << ">> Data contoh dimasukkan (5 buku, 2 anggota).\n";
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    AntreanReservasi reservasi;
    StackUndo undoStack;

    inisialisasi(buku, 4);          // kapasitas awal maksimal 4 agar pembesaran array teruji
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);
    inisialisasi(reservasi);
    inisialisasi(undoStack);

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku       7. Laporan Bulanan\n"
             << "2. Kelola Anggota    8. Isi Data Contoh (Demo)\n"
             << "3. Daftar Buku       9. Antrean Reservasi (Linked List)\n"
             << "4. Pinjam Buku      10. Undo Transaksi Terakhir (Stack)\n"
             << "5. Kembalikan Buku  11. Simpan Data ke Berkas\n"
             << "6. Cari Buku        12. Muat Data dari Berkas\n"
             << "0. Keluar\n";
        pilihan = bacaAngka("Pilihan: ", 0, 12);
        switch (pilihan) {
            case 1: menuBuku(buku, transaksi); break;
            case 2: menuAnggota(anggota); break;
            case 3: menuDaftarBuku(buku); break;
            case 4: menuPinjam(transaksi, buku, anggota, reservasi, undoStack); break;
            case 5: menuKembali(transaksi, buku, anggota, reservasi, undoStack); break;
            case 6: menuCari(buku); break;
            case 7: menuLaporan(transaksi, buku, anggota); break;
            case 8: isiContoh(buku, anggota); break;
            case 9:
                cout << "\n--- ANTREAN RESERVASI BUKU ---\n";
                tampilkanReservasi(reservasi);
                break;
            case 10: {
                string info;
                if (undoTransaksiTerakhir(undoStack, transaksi, buku, anggota, info))
                    cout << ">> " << info << "\n";
                else
                    cout << ">> Gagal: " << info << "\n";
                break;
            }
            case 11:
                cout << (simpanSemuaData(buku, anggota, transaksi)
                         ? ">> Data berhasil disimpan ke sipus_buku.txt, sipus_anggota.txt, sipus_transaksi.txt.\n"
                         : ">> Gagal menyimpan data ke berkas.\n");
                break;
            case 12:
                if (muatSemuaData(buku, anggota, transaksi)) {
                    bebaskan(undoStack); // reset stack undo agar sinkron dengan data yang dimuat
                    cout << ">> Data berhasil dimuat (" << buku.n << " buku, "
                         << anggota.n << " anggota, " << transaksi.n << " transaksi).\n";
                } else {
                    cout << ">> Berkas data tidak ditemukan atau rusak.\n";
                }
                break;
        }
    } while (pilihan != 0);

    // Bebaskan seluruh memori dinamis sebelum keluar
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    bebaskan(reservasi);
    bebaskan(undoStack);
    cout << "Sampai jumpa.\n";
    return 0;
}