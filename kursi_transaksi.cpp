#include "bioskop.h"
#include <iostream>

using namespace std;

void tampilkanDenahKursi(FilmNode* film) {
    cout << "\n  Film: " << CLR_CYAN << CLR_BOLD << film->judul << CLR_RESET
         << " (" << film->kode << ") | Jam: " << film->jamTayang
         << " | Harga: " << CLR_YELLOW << formatRupiah(film->harga) << CLR_RESET << "\n\n";

    cout << "             +-----------------------------------------+\n";
    cout << "             |              " << CLR_BOLD << "LAYAR BIOSKOP" << CLR_RESET << "              |\n";
    cout << "             +-----------------------------------------+\n\n";

    // Nomor kolom
    cout << "       ";
    for (int c = 1; c <= KOLOM_KURSI; c++) {
        cout << CLR_BOLD << "  " << c << "   " << CLR_RESET;
    }
    cout << "\n";

    // Baris kursi A - E
    for (int r = 0; r < BARIS_KURSI; r++) {
        char hurufBaris = 'A' + r;
        cout << "   " << CLR_BOLD << hurufBaris << CLR_RESET << "   ";
        for (int c = 0; c < KOLOM_KURSI; c++) {
            if (film->kursi[r][c] == true) {
                cout << CLR_RED << "[ X ] " << CLR_RESET;
            } else {
                cout << CLR_GREEN << "[" << hurufBaris << (c + 1) << " ] " << CLR_RESET;
            }
        }
        cout << "\n";
    }

    cout << "\n  Keterangan: " << CLR_GREEN << "[A1 ] = Kosong" << CLR_RESET
         << "   |   " << CLR_RED << "[ X ] = Terisi" << CLR_RESET
         << "   |   Sisa: " << CLR_BOLD << hitungSisaKursiFilm(film) << "/" << TOTAL_KURSI_PER_FILM << CLR_RESET << "\n";
}

bool parseKodeKursi(string input, int& baris, int& kolom, string& kodeRapi) {
    string s = keHurufBesar(trim(input));
    if (s.length() != 2) return false;

    char huruf = s[0];
    char angka = s[1];
    if (huruf < 'A' || huruf > 'E') return false;
    if (angka < '1' || angka > '8') return false;

    baris = huruf - 'A'; 
    kolom = angka - '1'; 
    kodeRapi = s;
    return true;
}

void menuLihatDenahKursi(ListFilm& daftar) {
    bersihkanLayar();
    cetakHeader("MENU 4 : LIHAT DENAH KURSI");
    tampilkanDaftarFilm(daftar);
    if (daftar.head == nullptr) {
        jeda();
        return;
    }

    string kode = bacaTeksWajib("\n  Masukkan Kode Film untuk melihat denah: ");
    FilmNode* film = cariFilmByKode(daftar, kode);
    if (film == nullptr) {
        cout << CLR_RED << "  [X] Film dengan kode '" << keHurufBesar(kode) << "' tidak ditemukan." << CLR_RESET << "\n";
    } else {
        tampilkanDenahKursi(film);
    }
    jeda();
}

void menuLayaniPembeli(ListFilm& daftar, QueueAntrian& antrian, StackTransaksi& stack) {
    bersihkanLayar();
    cetakHeader("MENU 3 : LAYANI PEMBELI");

    // Aturan: antrian kosong tidak bisa dilayani
    if (antrianKosong(antrian)) {
        cout << CLR_RED << "  [X] Antrian loket kosong! Tidak ada pembeli yang bisa dilayani." << CLR_RESET << "\n";
        cout << CLR_YELLOW << "  [!] Daftarkan pembeli terlebih dahulu di Menu 2 (Antrian Loket)." << CLR_RESET << "\n";
        jeda();
        return;
    }

    if (daftar.head == nullptr) {
        cout << CLR_RED << "  [X] Belum ada film yang tersedia untuk dipesan." << CLR_RESET << "\n";
        jeda();
        return;
    }

    string namaPembeli = lihatDepanAntrian(antrian);
    cout << "  Pembeli berikutnya : " << CLR_GREEN << CLR_BOLD << namaPembeli << CLR_RESET
         << " (Sisa antrian: " << antrian.jumlah << " orang)\n\n";

    // Langkah 1: pilih film
    tampilkanDaftarFilm(daftar);
    string kodeFilm = bacaTeksWajib("\n  Pilih Kode Film (atau ketik 0 untuk batal): ");
    if (kodeFilm == "0") {
        cout << CLR_YELLOW << "  [i] Layanan dibatalkan. Pembeli tetap berada di antrian.\n" << CLR_RESET;
        jeda();
        return;
    }

    FilmNode* film = cariFilmByKode(daftar, kodeFilm);
    if (film == nullptr) {
        cout << CLR_RED << "  [X] Film tidak ditemukan. Layanan dibatalkan.\n" << CLR_RESET;
        jeda();
        return;
    }

    if (hitungSisaKursiFilm(film) == 0) {
        cout << CLR_RED << "  [X] Maaf, semua kursi untuk film '" << film->judul << "' sudah penuh!\n" << CLR_RESET;
        jeda();
        return;
    }

    // Langkah 2: lihat denah & pilih kursi
    tampilkanDenahKursi(film);

    int r = -1;
    int c = -1;
    string kodeKursi;
    while (true) {
        string inputKursi = bacaTeksWajib("\n  Pilih Kursi (A1-E8, atau 0 untuk batal): ");
        if (inputKursi == "0") {
            cout << CLR_YELLOW << "  [i] Pemesanan dibatalkan. Pembeli tetap di antrian.\n" << CLR_RESET;
            jeda();
            return;
        }
        if (parseKodeKursi(inputKursi, r, c, kodeKursi) == false) {
            cout << CLR_RED << "  [!] Format kursi tidak valid. Gunakan baris A-E dan kolom 1-8 (contoh: B4)." << CLR_RESET << "\n";
            continue;
        }
        // Aturan: kursi terisi tidak bisa dipesan lagi
        if (film->kursi[r][c] == true) {
            cout << CLR_RED << "  [X] Kursi " << kodeKursi << " sudah terisi! Silakan pilih kursi lain." << CLR_RESET << "\n";
            continue;
        }
        break;
    }

    // Langkah 3: pembayaran
    cout << "\n" << CLR_CYAN << "  --- RINGKASAN PEMBAYARAN ---" << CLR_RESET << "\n";
    cout << "  Pembeli   : " << namaPembeli << "\n";
    cout << "  Film      : " << film->judul << " (" << film->kode << " - " << film->jamTayang << ")\n";
    cout << "  Kursi     : " << kodeKursi << "\n";
    cout << "  Total     : " << CLR_YELLOW << CLR_BOLD << formatRupiah(film->harga) << CLR_RESET << "\n";

    string konfirmasi = keHurufBesar(bacaTeksWajib("  Proses pembayaran sekarang? (y/n): "));
    if (konfirmasi != "Y") {
        cout << CLR_YELLOW << "  [i] Pembayaran dibatalkan. Pembeli tetap berada di antrian.\n" << CLR_RESET;
        jeda();
        return;
    }

    long long uangBayar = 0;
    while (true) {
        uangBayar = bacaHarga("  Masukkan jumlah uang dibayar (Rp): ");
        if (uangBayar < film->harga) {
            cout << CLR_RED << "  [!] Uang kurang " << formatRupiah(film->harga - uangBayar) << ". Silakan masukkan lagi." << CLR_RESET << "\n";
        } else {
            break;
        }
    }

    dequeueAntrian(antrian);
    film->kursi[r][c] = true;
    film->tiketTerjual++;
    pushTransaksi(stack, namaPembeli, film->kode, film->judul, kodeKursi, film->harga);

    cout << CLR_GREEN << CLR_BOLD << "\n  [OK] PEMBAYARAN BERHASIL! TIKET TERBIT" << CLR_RESET << "\n";
    cout << "  Kembalian : " << CLR_GREEN << formatRupiah(uangBayar - film->harga) << CLR_RESET << "\n";
    cout << "  Kursi " << kodeKursi << " untuk '" << film->judul << "' kini berstatus TERISI.\n";
    jeda();
}
