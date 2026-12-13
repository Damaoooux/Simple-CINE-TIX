#include "bioskop.h"
#include <iostream>

using namespace std;

void inisialisasiStack(StackTransaksi& s) {
    s.top = nullptr;
    s.jumlah = 0;
}

bool stackKosong(StackTransaksi& s) {
    return s.top == nullptr;
}


void pushTransaksi(StackTransaksi& stack, string nama, string kodeFilm, string judulFilm, string kodeKursi, long long harga) {
    TransaksiNode* baru = new TransaksiNode;
    baru->namaPembeli = nama;
    baru->kodeFilm    = kodeFilm;
    baru->judulFilm   = judulFilm;
    baru->kodeKursi   = kodeKursi;
    baru->harga       = harga;
    baru->next        = stack.top;
    stack.top         = baru;
    stack.jumlah++;
}

void menuUndoTransaksi(ListFilm& daftar, StackTransaksi& stack) {
    bersihkanLayar();
    cetakHeader("MENU 5 : UNDO TRANSAKSI TERAKHIR");

    if (stackKosong(stack)) {
        cout << CLR_YELLOW << "  [i] Belum ada transaksi yang bisa di-undo." << CLR_RESET << "\n";
        jeda();
        return;
    }

    TransaksiNode* terakhir = stack.top;
    cout << "  Transaksi terakhir yang akan dibatalkan:\n";
    cout << "  - Pembeli : " << terakhir->namaPembeli << "\n";
    cout << "  - Film    : " << terakhir->judulFilm << " (" << terakhir->kodeFilm << ")\n";
    cout << "  - Kursi   : " << terakhir->kodeKursi << "\n";
    cout << "  - Harga   : " << formatRupiah(terakhir->harga) << "\n\n";

    string konfirmasi = keHurufBesar(bacaTeksWajib("  Yakin ingin membatalkan (Undo) transaksi ini? (y/n): "));
    if (konfirmasi != "Y") {
        cout << CLR_YELLOW << "  [i] Undo dibatalkan.\n" << CLR_RESET;
        jeda();
        return;
    }

    stack.top = terakhir->next;
    stack.jumlah--;
    FilmNode* film = cariFilmByKode(daftar, terakhir->kodeFilm);
    if (film != nullptr) {
        int r;
        int c;
        string kodeRapi;
        if (parseKodeKursi(terakhir->kodeKursi, r, c, kodeRapi)) {
            film->kursi[r][c] = false;
        }
        if (film->tiketTerjual > 0) {
            film->tiketTerjual--;
        }
    }

    cout << CLR_GREEN << "\n  [OK] Transaksi atas nama '" << terakhir->namaPembeli
         << "' berhasil dibatalkan!" << CLR_RESET << "\n";
    cout << "  Kursi " << terakhir->kodeKursi << " pada film " << terakhir->kodeFilm
         << " kini kembali KOSONG.\n";

    delete terakhir;
    jeda();
}

void menuStatistik(ListFilm& daftar, StackTransaksi& stack) {
    bersihkanLayar();
    cetakHeader("MENU 6 : STATISTIK PENJUALAN & KURSI");

    if (daftar.head == nullptr) {
        cout << CLR_YELLOW << "  [i] Belum ada data film untuk dihitung statistiknya.\n" << CLR_RESET;
        jeda();
        return;
    }

    int totalTiket = 0;
    long long totalPendapatan = 0;
    int totalSisaKursi = 0;
    int jumlahFilm = 0;

    FilmNode* terlaris = daftar.head;
    FilmNode* palingSepi = daftar.head;

    FilmNode* curr = daftar.head;
    while (curr != nullptr) {
        totalTiket += curr->tiketTerjual;
        totalPendapatan += (long long)curr->tiketTerjual * curr->harga;
        totalSisaKursi += hitungSisaKursiFilm(curr);
        jumlahFilm++;

        if (curr->tiketTerjual > terlaris->tiketTerjual) {
            terlaris = curr;
        }
        if (curr->tiketTerjual < palingSepi->tiketTerjual) {
            palingSepi = curr;
        }
        curr = curr->next;
    }

    long long rataPerTiket = 0;
    if (totalTiket > 0) {
        rataPerTiket = totalPendapatan / totalTiket;
    }
    long long rataPerFilm = totalPendapatan / jumlahFilm;

    cout << CLR_BOLD << "  RINGKASAN UMUM" << CLR_RESET << "\n";
    cout << "  Total Film Terdaftar        : " << jumlahFilm << " film\n";
    cout << "  Total Tiket Terjual         : " << CLR_CYAN << totalTiket << " tiket" << CLR_RESET
         << " (Transaksi aktif di stack: " << stack.jumlah << ")\n";
    cout << "  Total Pendapatan            : " << CLR_GREEN << CLR_BOLD << formatRupiah(totalPendapatan) << CLR_RESET << "\n";
    cout << "  Rata-rata Pendapatan/Tiket  : " << formatRupiah(rataPerTiket) << "\n";
    cout << "  Rata-rata Pendapatan/Film   : " << formatRupiah(rataPerFilm) << "\n";
    cout << "  Total Sisa Kursi (Semua)    : " << CLR_YELLOW << totalSisaKursi
         << " / " << (jumlahFilm * TOTAL_KURSI_PER_FILM) << " kursi" << CLR_RESET << "\n\n";

    cout << CLR_BOLD << "  PERFORMA FILM" << CLR_RESET << "\n";
    if (totalTiket == 0) {
        cout << "  Film Terlaris               : " << CLR_DIM << "Belum ada tiket terjual" << CLR_RESET << "\n";
        cout << "  Film Paling Sepi            : " << CLR_DIM << "Belum ada tiket terjual" << CLR_RESET << "\n";
    } else {
        cout << "  Film Terlaris               : " << CLR_GREEN << terlaris->judul << " (" << terlaris->kode << ")"
             << CLR_RESET << " - " << terlaris->tiketTerjual << " tiket\n";
        cout << "  Film Paling Sepi            : " << CLR_RED << palingSepi->judul << " (" << palingSepi->kode << ")"
             << CLR_RESET << " - " << palingSepi->tiketTerjual << " tiket\n";
    }

    cout << "\n" << CLR_BOLD << "  RINCIAN SISA KURSI PER FILM" << CLR_RESET << "\n";
    cout << CLR_DIM << "  " << garis(62) << CLR_RESET << "\n";
    curr = daftar.head;
    while (curr != nullptr) {
        int sisa = hitungSisaKursiFilm(curr);
        cout << "  " << CLR_CYAN << rataKiri(curr->kode, 8) << CLR_RESET
             << rataKiri(curr->judul, 26)
             << "Terjual: " << rataKiri(to_string(curr->tiketTerjual), 6)
             << "Sisa: " << CLR_GREEN << sisa << "/" << TOTAL_KURSI_PER_FILM << CLR_RESET << "\n";
        curr = curr->next;
    }

    jeda();
}

void hapusSemuaStack(StackTransaksi& s) {
    while (!stackKosong(s)) {
        TransaksiNode* temp = s.top;
        s.top = s.top->next;
        delete temp;
    }
    s.jumlah = 0;
}
