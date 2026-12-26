#include "bioskop.h"
#include <iostream>
#include <iomanip>

using namespace std;

void inisialisasiFilm(ListFilm& daftar) {
    daftar.head = nullptr;
}

void inisialisasiKursi(FilmNode* film) {
    for (int i = 0; i < BARIS_KURSI; ++i) {
        for (int j = 0; j < KOLOM_KURSI; ++j) {
            film->kursi[i][j] = false;
        }
    }
}

int hitungSisaKursiFilm(FilmNode* film) {
    int kosong = 0;
    for (int i = 0; i < BARIS_KURSI; ++i) {
        for (int j = 0; j < KOLOM_KURSI; ++j) {
            if (!film->kursi[i][j]) kosong++;
        }
    }
    return kosong;
}

FilmNode* cariFilmByKode(ListFilm& daftar, string kode) {
    string target = keHurufBesar(trim(kode));
    FilmNode* curr = daftar.head;
    while (curr != nullptr) {
        if (keHurufBesar(curr->kode) == target) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool tambahFilmDirect(ListFilm& daftar, string kode, string judul, string genre, string jamTayang, long long harga) {
    string kodeUnik = keHurufBesar(trim(kode));
    if (cariFilmByKode(daftar, kodeUnik) != nullptr) {
        return false; // Aturan: Kode film tidak boleh sama
    }

    FilmNode* baru = new FilmNode;
    baru->kode = kodeUnik;
    baru->judul = judul;
    baru->genre = genre;
    baru->jamTayang = jamTayang;
    baru->harga = harga;
    baru->tiketTerjual = 0;
    inisialisasiKursi(baru);
    baru->next = nullptr;

    if (daftar.head == nullptr) {
        daftar.head = baru;
    } else {
        FilmNode* curr = daftar.head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = baru;
    }
    return true;
}

void tampilkanDaftarFilm(ListFilm& daftar) {
    if (daftar.head == nullptr) {
        cout << CLR_YELLOW << "  [i] Belum ada data film yang tersedia.\n" << CLR_RESET;
        return;
    }

    cout << CLR_BOLD << left
         << setw(8)  << "Kode"
         << setw(24) << "Judul Film"
         << setw(14) << "Genre"
         << setw(10) << "Jam"
         << setw(13) << "Harga"
         << setw(10) << "Terjual"
         << setw(6)  << "Sisa" << "\n" << CLR_RESET;
    cout << CLR_DIM << string(85, '-') << CLR_RESET << "\n";

    FilmNode* curr = daftar.head;
    while (curr != nullptr) {
        string judulTampil = curr->judul;
        if (judulTampil.length() > 22) judulTampil = judulTampil.substr(0, 19) + "...";
        string genreTampil = curr->genre;
        if (genreTampil.length() > 12) genreTampil = genreTampil.substr(0, 9) + "...";

        cout << left
             << CLR_CYAN << setw(8) << curr->kode << CLR_RESET
             << setw(24) << judulTampil
             << setw(14) << genreTampil
             << setw(10) << curr->jamTayang
             << setw(13) << formatRupiah(curr->harga)
             << setw(10) << curr->tiketTerjual
             << CLR_GREEN << setw(6) << hitungSisaKursiFilm(curr) << CLR_RESET << "\n";
        curr = curr->next;
    }
}

void menuTambahFilm(ListFilm& daftar) {
    bersihkanLayar();
    cetakHeader("KELOLA FILM > TAMBAH FILM BARU");

    string kode = keHurufBesar(bacaTeksWajib("  Kode Film (unik, misal F04) : "));
    if (cariFilmByKode(daftar, kode) != nullptr) {
        cout << CLR_RED << "\n  [X] Gagal! Kode film '" << kode << "' sudah terdaftar." << CLR_RESET << "\n";
        jeda();
        return;
    }

    string judul     = bacaTeksWajib("  Judul Film                  : ");
    string genre     = bacaTeksWajib("  Genre                       : ");
    string jamTayang = bacaTeksWajib("  Jam Tayang (misal 19:30)    : ");
    long long harga  = bacaHarga    ("  Harga Tiket (Rp)            : ");

    if (tambahFilmDirect(daftar, kode, judul, genre, jamTayang, harga)) {
        cout << CLR_GREEN << "\n  [OK] Film '" << judul << "' (" << kode << ") berhasil ditambahkan!" << CLR_RESET << "\n";
    } else {
        cout << CLR_RED << "\n  [X] Gagal menambahkan film." << CLR_RESET << "\n";
    }
    jeda();
}

void menuUbahFilm(ListFilm& daftar) {
    bersihkanLayar();
    cetakHeader("KELOLA FILM > UBAH DATA FILM");
    tampilkanDaftarFilm(daftar);
    if (daftar.head == nullptr) {
        jeda();
        return;
    }

    string kode = bacaTeksWajib("\n  Masukkan Kode Film yang ingin diubah: ");
    FilmNode* target = cariFilmByKode(daftar, kode);
    if (target == nullptr) {
        cout << CLR_RED << "  [X] Film dengan kode '" << keHurufBesar(kode) << "' tidak ditemukan." << CLR_RESET << "\n";
        jeda();
        return;
    }

    cout << "\n  Data saat ini untuk " << CLR_CYAN << target->kode << CLR_RESET << ":\n";
    cout << "  Judul      : " << target->judul << "\n";
    cout << "  Genre      : " << target->genre << "\n";
    cout << "  Jam Tayang : " << target->jamTayang << "\n";
    cout << "  Harga      : " << formatRupiah(target->harga) << "\n\n";
    cout << CLR_DIM << "  (Tekan Enter tanpa mengetik jika tidak ingin mengubah field teks)\n" << CLR_RESET;

    string input;
    cout << "  Judul Baru [" << target->judul << "] : ";
    getline(cin, input);
    if (!trim(input).empty()) target->judul = trim(input);

    cout << "  Genre Baru [" << target->genre << "] : ";
    getline(cin, input);
    if (!trim(input).empty()) target->genre = trim(input);

    cout << "  Jam Tayang Baru [" << target->jamTayang << "] : ";
    getline(cin, input);
    if (!trim(input).empty()) target->jamTayang = trim(input);

    cout << "  Apakah ingin mengubah harga? (y/n): ";
    getline(cin, input);
    if (!input.empty() && (input[0] == 'y' || input[0] == 'Y')) {
        target->harga = bacaHarga("  Harga Baru (Rp) : ");
    }

    cout << CLR_GREEN << "\n  [OK] Data film '" << target->kode << "' berhasil diperbarui!" << CLR_RESET << "\n";
    jeda();
}

void menuHapusFilm(ListFilm& daftar) {
    bersihkanLayar();
    cetakHeader("KELOLA FILM > HAPUS FILM");
    tampilkanDaftarFilm(daftar);
    if (daftar.head == nullptr) {
        jeda();
        return;
    }

    string kode = keHurufBesar(bacaTeksWajib("\n  Masukkan Kode Film yang ingin dihapus: "));
    FilmNode* curr = daftar.head;
    FilmNode* prev = nullptr;

    while (curr != nullptr && keHurufBesar(curr->kode) != kode) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << CLR_RED << "  [X] Film dengan kode '" << kode << "' tidak ditemukan." << CLR_RESET << "\n";
        jeda();
        return;
    }

    if (curr->tiketTerjual > 0) {
        cout << CLR_RED << "\n  [X] Ditolak! Film '" << curr->judul << "' (" << curr->kode << ") sudah memiliki "
             << curr->tiketTerjual << " tiket terjual." << CLR_RESET << "\n";
        cout << CLR_YELLOW << "  [!] Film tidak dapat dihapus agar data transaksi tetap cocok." << CLR_RESET << "\n";
        jeda();
        return;
    }

    if (prev == nullptr) {
        daftar.head = curr->next;
    } else {
        prev->next = curr->next;
    }
    string judulTerhapus = curr->judul;
    delete curr;

    cout << CLR_GREEN << "\n  [OK] Film '" << judulTerhapus << "' (" << kode << ") berhasil dihapus." << CLR_RESET << "\n";
    jeda();
}

void menuCariFilm(ListFilm& daftar) {
    bersihkanLayar();
    cetakHeader("KELOLA FILM > CARI FILM");
    if (daftar.head == nullptr) {
        cout << CLR_YELLOW << "  [i] Belum ada data film.\n" << CLR_RESET;
        jeda();
        return;
    }

    string kataKunci = keHurufBesar(bacaTeksWajib("  Masukkan Kode / Judul / Genre yang dicari: "));
    FilmNode* curr = daftar.head;
    int ditemukan = 0;

    cout << "\n";
    while (curr != nullptr) {
        string kKode  = keHurufBesar(curr->kode);
        string kJudul = keHurufBesar(curr->judul);
        string kGenre = keHurufBesar(curr->genre);

        if (kKode.find(kataKunci) != string::npos ||
            kJudul.find(kataKunci) != string::npos ||
            kGenre.find(kataKunci) != string::npos) {
            if (ditemukan == 0) {
                cout << CLR_BOLD << left
                     << setw(8)  << "Kode"
                     << setw(24) << "Judul Film"
                     << setw(14) << "Genre"
                     << setw(10) << "Jam"
                     << setw(13) << "Harga"
                     << setw(10) << "Terjual"
                     << setw(6)  << "Sisa" << "\n" << CLR_RESET;
                cout << CLR_DIM << string(85, '-') << CLR_RESET << "\n";
            }
            cout << left
                 << CLR_CYAN << setw(8) << curr->kode << CLR_RESET
                 << setw(24) << curr->judul.substr(0, 22)
                 << setw(14) << curr->genre.substr(0, 12)
                 << setw(10) << curr->jamTayang
                 << setw(13) << formatRupiah(curr->harga)
                 << setw(10) << curr->tiketTerjual
                 << CLR_GREEN << setw(6) << hitungSisaKursiFilm(curr) << CLR_RESET << "\n";
            ditemukan++;
        }
        curr = curr->next;
    }

    if (ditemukan == 0) {
        cout << CLR_YELLOW << "  [i] Tidak ada film yang cocok dengan '" << kataKunci << "'." << CLR_RESET << "\n";
    } else {
        cout << CLR_GREEN << "\n  [OK] Ditemukan " << ditemukan << " film yang cocok." << CLR_RESET << "\n";
    }
    jeda();
}

void menuKelolaFilm(ListFilm& daftar) {
    while (true) {
        bersihkanLayar();
        cetakHeader("MENU 1 : KELOLA FILM");
        cout << "  1. Tambah Film\n";
        cout << "  2. Lihat Daftar Film\n";
        cout << "  3. Ubah Data Film\n";
        cout << "  4. Hapus Film\n";
        cout << "  5. Cari Film\n";
        cout << "  0. Kembali ke Menu Utama\n";
        cout << CLR_DIM << "------------------------------------------------------------------------" << CLR_RESET << "\n";

        int pilih = bacaAngka("  Pilih sub-menu [0-5]: ", 0, 5);
        switch (pilih) {
            case 1: menuTambahFilm(daftar); break;
            case 2:
                bersihkanLayar();
                cetakHeader("KELOLA FILM > DAFTAR FILM");
                tampilkanDaftarFilm(daftar);
                jeda();
                break;
            case 3: menuUbahFilm(daftar); break;
            case 4: menuHapusFilm(daftar); break;
            case 5: menuCariFilm(daftar); break;
            case 0: return;
        }
    }
}

void hapusSemuaFilm(ListFilm& daftar) {
    while (daftar.head != nullptr) {
        FilmNode* temp = daftar.head;
        daftar.head = daftar.head->next;
        delete temp;
    }
}
