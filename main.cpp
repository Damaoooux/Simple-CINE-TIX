#include "bioskop.h"
#include <iostream>
#include <cstdlib> 

using namespace std;
void bersihkanLayar() {
    system("cls");
}

void jeda() {
    string tmp;
    cout << "\n" << CLR_DIM << "Tekan [Enter] untuk melanjutkan..." << CLR_RESET;
    getline(cin, tmp);
}

string keHurufBesar(string s) {
    for (int i = 0; i < s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 32; 
        }
    }
    return s;
}

bool adalahSpasi(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}
string trim(string s) {
    int awal = 0;
    int akhir = s.length() - 1;
    while (awal <= akhir && adalahSpasi(s[awal])) {
        awal++;
    }
    while (akhir >= awal && adalahSpasi(s[akhir])) {
        akhir--;
    }
    return s.substr(awal, akhir - awal + 1);
}

string formatRupiah(long long nominal) {
    string angka = to_string(nominal);
    string hasil = "";
    int hitung = 0;
    for (int i = angka.length() - 1; i >= 0; i--) {
        hasil = angka[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) {
            hasil = "." + hasil;
        }
    }
    return "Rp " + hasil;
}

string garis(int panjang) {
    string hasil = "";
    for (int i = 0; i < panjang; i++) {
        hasil = hasil + "-";
    }
    return hasil;
}

string rataKiri(string teks, int lebar) {
    int maksimal = lebar - 2;
    if (teks.length() > maksimal) {
        teks = teks.substr(0, maksimal - 3) + "...";
    }
    while (teks.length() < lebar) {
        teks = teks + " ";
    }
    return teks;
}

bool mengandung(string teks, string kata) {
    return teks.find(kata) != string::npos;
}

bool semuaAngka(string s) {
    if (s.length() == 0) return false;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

long long teksKeAngka(string s) {
    long long hasil = 0;
    for (int i = 0; i < s.length(); i++) {
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}

int bacaAngka(string prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string teks;
        getline(cin, teks);
        teks = trim(teks);

        if (!semuaAngka(teks) || teks.length() > 9) {
            cout << CLR_RED << "  [!] Input tidak valid. Harap masukkan angka." << CLR_RESET << "\n";
        } else {
            int nilai = teksKeAngka(teks);
            if (nilai >= minVal && nilai <= maxVal) {
                return nilai;
            }
            cout << CLR_RED << "  [!] Masukkan angka antara " << minVal << " sampai " << maxVal << "." << CLR_RESET << "\n";
        }
    }
}

long long bacaHarga(string prompt) {
    while (true) {
        cout << prompt;
        string teks;
        getline(cin, teks);
        teks = trim(teks);

        if (!semuaAngka(teks) || teks.length() > 12) {
            cout << CLR_RED << "  [!] Input tidak valid. Harap masukkan angka." << CLR_RESET << "\n";
        } else {
            long long nilai = teksKeAngka(teks);
            if (nilai > 0) {
                return nilai;
            }
            cout << CLR_RED << "  [!] Harga harus lebih dari 0." << CLR_RESET << "\n";
        }
    }
}

string bacaTeksWajib(string prompt) {
    while (true) {
        cout << prompt;
        string teks;
        getline(cin, teks);
        teks = trim(teks);
        if (teks != "") {
            return teks;
        }
        cout << CLR_RED << "  [!] Input tidak boleh kosong." << CLR_RESET << "\n";
    }
}

void cetakHeader(string subJudul) {
    cout << CLR_CYAN << CLR_BOLD;
    cout << "+======================================================================+\n";
    cout << "|         SISTEM INFORMASI PEMESANAN TIKET BIOSKOP (CINE-TIX)          |\n";
    cout << "+======================================================================+\n";
    cout << CLR_RESET;
    if (subJudul != "") {
        cout << CLR_YELLOW << CLR_BOLD << "  >> " << subJudul << CLR_RESET << "\n";
        cout << CLR_DIM << garis(72) << CLR_RESET << "\n";
    }
}

void muatDataAwal(ListFilm& daftar) {
    tambahFilmDirect(daftar, "F01", "Jumbo", "Animasi", "14:00", 45000);
    tambahFilmDirect(daftar, "F02", "Pabrik Gula", "Horor", "19:00", 50000);
    tambahFilmDirect(daftar, "F03", "Komang", "Drama", "16:30", 45000);
}

int main() {
    ListFilm daftarFilm;
    QueueAntrian antrian;
    StackTransaksi riwayatTransaksi;

    inisialisasiFilm(daftarFilm);
    inisialisasiAntrian(antrian);
    inisialisasiStack(riwayatTransaksi);
    muatDataAwal(daftarFilm);

    while (true) {
        bersihkanLayar();
        cetakHeader("MENU UTAMA");

        cout << "  Status Sistem: "
             << CLR_CYAN << "Antrian: " << antrian.jumlah << " orang" << CLR_RESET << "  |  "
             << CLR_GREEN << "Transaksi: " << riwayatTransaksi.jumlah << " tiket" << CLR_RESET << "\n\n";

        cout << "  1. Kelola Film (Tambah, Lihat, Ubah, Hapus, Cari)\n";
        cout << "  2. Antrian Loket (Daftar & Lihat Antrian)\n";
        cout << "  3. Layani Pembeli (Pilih Film -> Denah -> Kursi -> Bayar)\n";
        cout << "  4. Lihat Denah Kursi\n";
        cout << "  5. Undo Transaksi Terakhir\n";
        cout << "  6. Statistik Penjualan & Kursi\n";
        cout << "  0. Keluar\n";
        cout << CLR_DIM << garis(72) << CLR_RESET << "\n";

        int pilihan = bacaAngka("  Masukkan pilihan Anda [0-6]: ", 0, 6);

        if (pilihan == 1) {
            menuKelolaFilm(daftarFilm);
        } else if (pilihan == 2) {
            menuAntrianLoket(antrian);
        } else if (pilihan == 3) {
            menuLayaniPembeli(daftarFilm, antrian, riwayatTransaksi);
        } else if (pilihan == 4) {
            menuLihatDenahKursi(daftarFilm);
        } else if (pilihan == 5) {
            menuUndoTransaksi(daftarFilm, riwayatTransaksi);
        } else if (pilihan == 6) {
            menuStatistik(daftarFilm, riwayatTransaksi);
        } else {
            hapusSemuaFilm(daftarFilm);
            hapusSemuaAntrian(antrian);
            hapusSemuaStack(riwayatTransaksi);
            cout << CLR_GREEN << "\n  Terima kasih telah menggunakan Sistem Informasi Pemesanan Tiket Bioskop!\n" << CLR_RESET;
            return 0;
        }
    }
}
