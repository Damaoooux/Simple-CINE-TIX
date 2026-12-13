#include "bioskop.h"
#include <iostream>

using namespace std;

void inisialisasiAntrian(QueueAntrian& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.jumlah = 0;
}

bool antrianKosong(QueueAntrian& q) {
    return q.front == nullptr;
}

void enqueueAntrian(QueueAntrian& q, string nama) {
    AntrianNode* baru = new AntrianNode;
    baru->namaPembeli = nama;
    baru->next = nullptr;

    if (antrianKosong(q)) {
        q.front = baru;
        q.rear = baru;
    } else {
        q.rear->next = baru;
        q.rear = baru;
    }
    q.jumlah++;
}

string dequeueAntrian(QueueAntrian& q) {
    if (antrianKosong(q)) {
        return "";
    }
    AntrianNode* temp = q.front;
    string nama = temp->namaPembeli;
    q.front = q.front->next;
    if (q.front == nullptr) {
        q.rear = nullptr;
    }
    delete temp;
    q.jumlah--;
    return nama;
}

string lihatDepanAntrian(QueueAntrian& q) {
    if (antrianKosong(q)) {
        return "";
    }
    return q.front->namaPembeli;
}

void tampilkanAntrian(QueueAntrian& q) {
    if (antrianKosong(q)) {
        cout << CLR_YELLOW << "  [i] Antrian loket saat ini kosong." << CLR_RESET << "\n";
        return;
    }
    cout << "  Total pengantri: " << CLR_BOLD << q.jumlah << " orang" << CLR_RESET << "\n\n";
    AntrianNode* curr = q.front;
    int nomor = 1;
    while (curr != nullptr) {
        cout << "  " << rataKiri(to_string(nomor) + ".", 5) << curr->namaPembeli;
        if (nomor == 1) {
            cout << CLR_GREEN << "  <-- (Sedang giliran)" << CLR_RESET;
        }
        cout << "\n";
        curr = curr->next;
        nomor++;
    }
}

void menuAntrianLoket(QueueAntrian& q) {
    while (true) {
        bersihkanLayar();
        cetakHeader("MENU 2 : ANTRIAN LOKET");
        cout << "  Antrian saat ini: " << CLR_CYAN << q.jumlah << " orang" << CLR_RESET << "\n\n";
        cout << "  1. Daftar Antrian Baru (Enqueue)\n";
        cout << "  2. Lihat Daftar Antrian\n";
        cout << "  0. Kembali ke Menu Utama\n";
        cout << CLR_DIM << garis(72) << CLR_RESET << "\n";

        int pilih = bacaAngka("  Pilih sub-menu [0-2]: ", 0, 2);
        if (pilih == 1) {
            string nama = bacaTeksWajib("\n  Masukkan Nama Pembeli : ");
            enqueueAntrian(q, nama);
            cout << CLR_GREEN << "  [OK] '" << nama << "' masuk ke antrian nomor " << q.jumlah << "." << CLR_RESET << "\n";
            jeda();
        } else if (pilih == 2) {
            bersihkanLayar();
            cetakHeader("ANTRIAN LOKET > DAFTAR PENGANTRI");
            tampilkanAntrian(q);
            jeda();
        } else {
            return;
        }
    }
}

void hapusSemuaAntrian(QueueAntrian& q) {
    while (!antrianKosong(q)) {
        dequeueAntrian(q);
    }
}
