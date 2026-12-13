#ifndef BIOSKOP_H
#define BIOSKOP_H

#include <string>
using namespace std;

// ============================================================================
// KONSTANTA & MACRO WARNA TERMINAL
// ============================================================================
const int BARIS_KURSI = 5; 
const int KOLOM_KURSI = 8; 
const int TOTAL_KURSI_PER_FILM = 40;

#define CLR_RESET   "\033[0m"
#define CLR_BOLD    "\033[1m"
#define CLR_DIM     "\033[2m"
#define CLR_RED     "\033[31m"
#define CLR_GREEN   "\033[32m"
#define CLR_YELLOW  "\033[33m"
#define CLR_BLUE    "\033[34m"
#define CLR_MAGENTA "\033[35m"
#define CLR_CYAN    "\033[36m"
#define CLR_WHITE   "\033[37m"


struct FilmNode {
    string kode;
    string judul;
    string genre;
    string jamTayang;
    long long harga;
    int tiketTerjual;
    bool kursi[BARIS_KURSI][KOLOM_KURSI]; 
    FilmNode* next;
};

struct ListFilm {
    FilmNode* head;
};

struct AntrianNode {
    string namaPembeli;
    AntrianNode* next;
};

struct QueueAntrian {
    AntrianNode* front;
    AntrianNode* rear;
    int jumlah;
};

struct TransaksiNode {
    string namaPembeli;
    string kodeFilm;
    string judulFilm;
    string kodeKursi;
    long long harga;
    TransaksiNode* next;
};

struct StackTransaksi {
    TransaksiNode* top;
    int jumlah;
};

void bersihkanLayar();
void jeda();
string keHurufBesar(string s);
string trim(string s);
string formatRupiah(long long nominal);
string garis(int panjang);              
string rataKiri(string teks, int lebar);   
bool mengandung(string teks, string kata); 
int bacaAngka(string prompt, int minVal, int maxVal);
long long bacaHarga(string prompt);
string bacaTeksWajib(string prompt);
void cetakHeader(string subJudul);

void inisialisasiFilm(ListFilm& daftar);
void inisialisasiKursi(FilmNode* film);
int hitungSisaKursiFilm(FilmNode* film);
FilmNode* cariFilmByKode(ListFilm& daftar, string kode);
bool tambahFilmDirect(ListFilm& daftar, string kode, string judul, string genre, string jamTayang, long long harga);
void tampilkanDaftarFilm(ListFilm& daftar);
void menuTambahFilm(ListFilm& daftar);
void menuUbahFilm(ListFilm& daftar);
void menuHapusFilm(ListFilm& daftar);
void menuCariFilm(ListFilm& daftar);
void menuKelolaFilm(ListFilm& daftar);
void hapusSemuaFilm(ListFilm& daftar);

void tampilkanDenahKursi(FilmNode* film);
bool parseKodeKursi(string input, int& baris, int& kolom, string& kodeRapi);
void menuLihatDenahKursi(ListFilm& daftar);
void menuLayaniPembeli(ListFilm& daftar, QueueAntrian& antrian, StackTransaksi& stack);

void inisialisasiAntrian(QueueAntrian& q);
bool antrianKosong(QueueAntrian& q);
void enqueueAntrian(QueueAntrian& q, string nama);
string dequeueAntrian(QueueAntrian& q);
string lihatDepanAntrian(QueueAntrian& q);
void tampilkanAntrian(QueueAntrian& q);
void menuAntrianLoket(QueueAntrian& q);
void hapusSemuaAntrian(QueueAntrian& q);

void inisialisasiStack(StackTransaksi& s);
bool stackKosong(StackTransaksi& s);
void pushTransaksi(StackTransaksi& stack, string nama, string kodeFilm, string judulFilm, string kodeKursi, long long harga);
void menuUndoTransaksi(ListFilm& daftar, StackTransaksi& stack);
void menuStatistik(ListFilm& daftar, StackTransaksi& stack);
void hapusSemuaStack(StackTransaksi& s);

#endif
