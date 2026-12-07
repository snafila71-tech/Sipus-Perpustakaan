// Modul Transaksi & Laporan (F3, F4, F7, F8, Fitur Tambahan C: Reservasi, Fitur Tambahan D: Undo)
#include <iostream>
#include <iomanip>
#include "sipus.h"

// Mengalokasikan array dinamis transaksi dengan kapasitas awal tertentu
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// Membebaskan memori array dinamis transaksi dan mereset pointer ke nullptr
void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Fungsi bantu untuk mengisi pesan kegagalan validasi secara aman
static bool gagal(string* alasan, const string& pesan) {
    if (alasan != nullptr) *alasan = pesan;
    return false;
}

// F3: Memproses peminjaman buku dan memperbarui data buku, anggota, serta transaksi sekaligus
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl,
                string* alasan, StackUndo* undoStack) {
    Anggota* ang = cariAnggota(a, idAg);
    Buku* buku = cariKode(b, kodeBk);
    if (ang == nullptr) return gagal(alasan, "Anggota tidak ditemukan.");
    if (buku == nullptr) return gagal(alasan, "Buku tidak ditemukan.");
    if (buku->stok <= 0) return gagal(alasan, "Stok buku habis.");
    if (ang->sedangPinjam >= MAKS_PINJAM) return gagal(alasan, "Anggota sudah meminjam batas maksimum buku.");

    buku->stok--;
    buku->totalDipinjam++;
    ang->sedangPinjam++;
    if (t.n == t.kapasitas) perbesar(t.data, t.n, t.kapasitas);
    int nomorBaru = (t.n == 0) ? 1 : t.data[t.n - 1].nomor + 1;
    t.data[t.n] = {nomorBaru, idAg, kodeBk, tgl, {0, 0, 0}, false, 0};
    if (undoStack != nullptr) pushUndo(*undoStack, "PINJAM", t.data[t.n]);
    t.n++;
    return true;
}

// F4: Menghitung jumlah hari keterlambatan dan total denda melalui parameter reference
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali, int& hariTelat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTelat = (lama > LAMA_PINJAM) ? lama - LAMA_PINJAM : 0;
    denda = hariTelat * DENDA_HARIAN;
}

// Mencari record transaksi berdasarkan nomor transaksi
Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].nomor == nomor) return &t.data[i];
    return nullptr;
}

// F4: Memproses pengembalian buku, menghitung denda, dan memulihkan stok serta kuota pinjam
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string* alasan, StackUndo* undoStack) {
    Transaksi* x = cariTransaksi(t, nomor);
    if (x == nullptr) return gagal(alasan, "Nomor transaksi tidak ditemukan.");
    if (x->selesai) return gagal(alasan, "Buku pada transaksi ini sudah dikembalikan.");
    if (selisihHari(x->tglPinjam, tgl) < 0) return gagal(alasan, "Tanggal kembali sebelum tanggal pinjam.");

    Transaksi snapshotSebelum = *x;
    int hariTelat;
    hitungDenda(x->tglPinjam, tgl, hariTelat, x->denda);
    x->tglKembali = tgl;
    x->selesai = true;
    Buku* buku = cariKode(b, x->kodeBuku);
    Anggota* ang = cariAnggota(a, x->idAnggota);
    if (buku != nullptr) buku->stok++;
    if (ang != nullptr) ang->sedangPinjam--;
    if (undoStack != nullptr) pushUndo(*undoStack, "KEMBALIKAN", snapshotSebelum);
    return true;
}

// Memeriksa apakah suatu buku masih memiliki transaksi peminjaman yang aktif
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kodeBuku) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].kodeBuku == kodeBuku && !t.data[i].selesai) return true;
    return false;
}

static string teksTanggal(const Tanggal& t) {
    return to_string(t.hari) + "/" + to_string(t.bulan) + "/" + to_string(t.tahun);
}

// Menampilkan daftar transaksi aktif atau keseluruhan transaksi dalam bentuk tabel
void tampilkanTransaksi(const DaftarTransaksi& t, bool hanyaAktif) {
    cout << left << setw(5) << "No" << setw(8) << "Anggota" << setw(8) << "Buku"
         << setw(12) << "Pinjam" << setw(12) << "Kembali" << "Denda\n";
    int tampil = 0;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        if (hanyaAktif && x.selesai) continue;
        cout << left << setw(5) << x.nomor << setw(8) << x.idAnggota << setw(8) << x.kodeBuku;
        cout << setw(12) << teksTanggal(x.tglPinjam);
        if (x.selesai) cout << setw(12) << teksTanggal(x.tglKembali) << "Rp" << x.denda;
        else cout << "(belum kembali)";
        cout << "\n";
        tampil++;
    }
    if (tampil == 0) cout << "(tidak ada data)\n";
}

// F8: Menghitung total denda seluruh transaksi secara rekursif
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n == 0) return 0;                                  // kondisi basis
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

// F8: Menampilkan riwayat peminjaman seorang anggota secara rekursif dari lama ke baru
int riwayatRekursif(const Transaksi arr[], int n, const string& idAnggota) {
    if (n == 0) return 0;                                  // kondisi basis
    int jumlah = riwayatRekursif(arr, n - 1, idAnggota);
    const Transaksi& x = arr[n - 1];
    if (x.idAnggota != idAnggota) return jumlah;
    cout << "#" << x.nomor << "  " << x.kodeBuku << "  pinjam ";
    cout << teksTanggal(x.tglPinjam);
    if (x.selesai) cout << "  kembali " << teksTanggal(x.tglKembali) << "  denda Rp" << x.denda << "\n";
    else cout << "  (belum kembali)\n";
    return jumlah + 1;
}

// F7: Mengisi matriks 2D rekap[kategori][bulan] berdasarkan transaksi pada tahun tertentu
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN], int tahun) {
    for (int k = 0; k < JML_KATEGORI; k++)
        for (int m = 0; m < JML_BULAN; m++) rekap[k][m] = 0;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        if (tahun != 0 && x.tglPinjam.tahun != tahun) continue;
        for (int j = 0; j < b.n; j++)                      // cari kategori buku
            if (b.data[j].kode == x.kodeBuku) {
                rekap[b.data[j].kategori][x.tglPinjam.bulan - 1]++;
                break;
            }
    }
}

// F7: Menampilkan tabel rekap peminjaman beserta total baris, total kolom, dan kategori terpopuler
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[], int tahun) {
    const char* bln[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
                                  "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    if (tahun == 0) cout << "REKAP PEMINJAMAN (SEMUA TAHUN)\n";
    else cout << "REKAP PEMINJAMAN " << tahun << "\n";
    cout << left << setw(13) << "Kategori";
    for (int m = 0; m < JML_BULAN; m++) cout << right << setw(5) << bln[m];
    cout << right << setw(7) << "Total" << "\n";

    int totalKolom[JML_BULAN] = {0}, totalBaris[JML_KATEGORI] = {0};
    int semua = 0, terbanyak = 0;
    for (int k = 0; k < JML_KATEGORI; k++) {
        cout << left << setw(13) << namaKategori[k];
        for (int m = 0; m < JML_BULAN; m++) {
            cout << right << setw(5) << rekap[k][m];
            totalBaris[k] += rekap[k][m];
            totalKolom[m] += rekap[k][m];
        }
        cout << right << setw(7) << totalBaris[k] << "\n";
        semua += totalBaris[k];
        if (totalBaris[k] > terbanyak) terbanyak = totalBaris[k];
    }
    cout << left << setw(13) << "Total";
    for (int m = 0; m < JML_BULAN; m++) cout << right << setw(5) << totalKolom[m];
    cout << right << setw(7) << semua << "\n";

    if (terbanyak == 0) { cout << ">> Belum ada peminjaman.\n"; return; }
    cout << ">> Kategori terpopuler:";
    for (int k = 0; k < JML_KATEGORI; k++)                 // bila seri, tampilkan semua
        if (totalBaris[k] == terbanyak) cout << " " << namaKategori[k];
    cout << "\n";
}

// Fitur Tambahan C: Antrean Reservasi Buku Menggunakan Linked List Manual

void inisialisasi(AntreanReservasi& q) {
    q.head = nullptr;
    q.tail = nullptr;
    q.jumlah = 0;
}

void bebaskan(AntreanReservasi& q) {
    while (q.head != nullptr) {
        SimpulReservasi* hapus = q.head;
        q.head = q.head->next;
        delete hapus;
    }
    q.tail = nullptr;
    q.jumlah = 0;
}

bool tambahReservasi(AntreanReservasi& q, const DaftarBuku& b, const DaftarAnggota& a,
                     const string& idAg, const string& kodeBk, const Tanggal& tgl,
                     string* alasan) {
    // Validasi keberadaan anggota dan buku
    bool anggotaAda = false;
    for (int i = 0; i < a.n; i++)
        if (a.data[i].id == idAg) { anggotaAda = true; break; }
    if (!anggotaAda) return gagal(alasan, "Anggota tidak ditemukan.");

    const Buku* buku = nullptr;
    for (int i = 0; i < b.n; i++)
        if (b.data[i].kode == kodeBk) { buku = &b.data[i]; break; }
    if (buku == nullptr) return gagal(alasan, "Buku tidak ditemukan.");
    if (buku->stok > 0) return gagal(alasan, "Stok buku masih tersedia, silakan langsung pinjam.");

    // Cegah anggota yang sama mengantre dua kali untuk buku yang sama
    for (SimpulReservasi* curr = q.head; curr != nullptr; curr = curr->next)
        if (curr->idAnggota == idAg && curr->kodeBuku == kodeBk)
            return gagal(alasan, "Anggota sudah terdaftar dalam antrean reservasi buku ini.");

    SimpulReservasi* baru = new SimpulReservasi{idAg, kodeBk, tgl, nullptr};
    if (q.tail == nullptr) {
        q.head = q.tail = baru;
    } else {
        q.tail->next = baru;
        q.tail = baru;
    }
    q.jumlah++;
    return true;
}

bool prosesReservasiBerikutnya(AntreanReservasi& q, const string& kodeBk, string& idAnggotaTerpilih) {
    SimpulReservasi* prev = nullptr;
    SimpulReservasi* curr = q.head;
    while (curr != nullptr) {
        if (curr->kodeBuku == kodeBk) {
            idAnggotaTerpilih = curr->idAnggota;
            if (prev == nullptr) q.head = curr->next;
            else prev->next = curr->next;
            if (curr == q.tail) q.tail = prev;
            delete curr;
            q.jumlah--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void tampilkanReservasi(const AntreanReservasi& q) {
    if (q.head == nullptr) {
        cout << "(antrean reservasi kosong)\n";
        return;
    }
    cout << left << setw(6) << "No" << setw(10) << "Anggota" << setw(10) << "Buku" << "Tanggal Reservasi\n";
    int no = 1;
    for (SimpulReservasi* curr = q.head; curr != nullptr; curr = curr->next) {
        cout << left << setw(6) << no++ << setw(10) << curr->idAnggota
             << setw(10) << curr->kodeBuku << teksTanggal(curr->tglReservasi) << "\n";
    }
}

// Fitur Tambahan D: Fitur Undo Transaksi Terakhir Menggunakan Stack Manual

void inisialisasi(StackUndo& s) {
    s.top = nullptr;
    s.jumlah = 0;
}

void bebaskan(StackUndo& s) {
    while (s.top != nullptr) {
        SimpulUndo* hapus = s.top;
        s.top = s.top->next;
        delete hapus;
    }
    s.jumlah = 0;
}

void pushUndo(StackUndo& s, const string& jenisAksi, const Transaksi& snapshot) {
    SimpulUndo* baru = new SimpulUndo{jenisAksi, snapshot, s.top};
    s.top = baru;
    s.jumlah++;
}

bool undoTransaksiTerakhir(StackUndo& s, DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                           string& infoUndo) {
    if (s.top == nullptr) {
        infoUndo = "Tidak ada riwayat transaksi yang dapat dibatalkan.";
        return false;
    }
    SimpulUndo* puncak = s.top;
    string jenis = puncak->jenisAksi;
    Transaksi snap = puncak->snapshot;

    if (jenis == "PINJAM") {
        if (t.n == 0 || t.data[t.n - 1].nomor != snap.nomor || t.data[t.n - 1].selesai) {
            infoUndo = "Transaksi #" + to_string(snap.nomor) + " tidak dapat di-undo (sudah dikembalikan atau bukan yang terakhir).";
            return false;
        }
        Buku* buku = cariKode(b, snap.kodeBuku);
        Anggota* ang = cariAnggota(a, snap.idAnggota);
        if (buku != nullptr) {
            buku->stok++;
            if (buku->totalDipinjam > 0) buku->totalDipinjam--;
        }
        if (ang != nullptr && ang->sedangPinjam > 0) ang->sedangPinjam--;
        t.n--;
        infoUndo = "Undo PEMINJAMAN #" + to_string(snap.nomor) + " (" + snap.idAnggota + " - " + snap.kodeBuku + ") berhasil.";
    } else if (jenis == "KEMBALIKAN") {
        Transaksi* x = cariTransaksi(t, snap.nomor);
        if (x == nullptr || !x->selesai) {
            infoUndo = "Transaksi pengembalian #" + to_string(snap.nomor) + " tidak valid untuk di-undo.";
            return false;
        }
        Buku* buku = cariKode(b, snap.kodeBuku);
        Anggota* ang = cariAnggota(a, snap.idAnggota);
        if (buku != nullptr && buku->stok <= 0) {
            infoUndo = "Gagal undo pengembalian: stok buku sudah 0.";
            return false;
        }
        if (ang != nullptr && ang->sedangPinjam >= MAKS_PINJAM) {
            infoUndo = "Gagal undo pengembalian: anggota sudah mencapai batas pinjam.";
            return false;
        }
        *x = snap;
        if (buku != nullptr) buku->stok--;
        if (ang != nullptr) ang->sedangPinjam++;
        infoUndo = "Undo PENGEMBALIAN #" + to_string(snap.nomor) + " (" + snap.idAnggota + " - " + snap.kodeBuku + ") berhasil.";
    } else {
        infoUndo = "Jenis operasi undo tidak dikenali.";
        return false;
    }

    s.top = puncak->next;
    delete puncak;
    s.jumlah--;
    return true;
}