// paket.h - Menu Paket Tarif per Seri PS (Array + Pointer)
#pragma once
#include <iostream>
#include <string>
#include "konsol.h"
using namespace std;

struct Paket { string seri; string nama; int durasi; int harga; };

const int MAX_PAKET = 30;
Paket paket[MAX_PAKET] = {
    {"PS3", "SMURF", 1, 6000},  {"PS3", "REGULER", 3, 16000}, {"PS3", "PSTHON", 5, 25000},
    {"PS4", "SMURF", 1, 12000}, {"PS4", "REGULER", 3, 33000}, {"PS4", "PSTHON", 5, 52000},
    {"PS5", "SMURF", 1, 20000}, {"PS5", "REGULER", 3, 55000}, {"PS5", "PSTHON", 5, 85000}
};
int jmlPaket = 9;

// Tampil paket, loop pakai pointer. seri kosong = semua seri.
// Nomor = index array asli, jadi ubahHarga/hapusPaket tetap cocok.
void lihatPaket(string seri = "") {
    bool ada = false;
    Paket* p = paket;
    for (int i = 0; i < jmlPaket; i++, p++)
        if (seri == "" || p->seri == seri) {
            cout << i + 1 << ". " << p->seri << " " << p->nama << " | " << p->durasi << " jam | " << p->harga << endl;
            ada = true;
        }
    if (!ada) cout << "Tidak ada paket.\n";
}

// Cari paket by durasi di satu seri
void cariPaket(string seri, int durasi) {
    bool ada = false;
    for (Paket* p = paket; p < paket + jmlPaket; p++)
        if (p->seri == seri && p->durasi == durasi) {
            cout << p->seri << " " << p->nama << " | " << p->durasi << " jam | " << p->harga << endl;
            ada = true;
        }
    if (!ada) cout << "Paket tidak ada.\n";
}

// Tambah paket di akhir array
void tambahPaket(string seri, string nama, int durasi, int harga) {
    if (!cariSeri(seri)) { cout << "Seri tidak ada.\n"; return; }
    if (jmlPaket >= MAX_PAKET) { cout << "Array penuh.\n"; return; }
    for (Paket* p = paket; p < paket + jmlPaket; p++)
        if (p->seri == seri && p->nama == nama) { cout << "Nama paket sudah ada di " << seri << ".\n"; return; }
    paket[jmlPaket++] = {seri, nama, durasi, harga};
    cout << "Paket ditambah.\n";
}

// Ubah harga via pointer
void ubahHarga(int no, int harga) {
    if (no < 1 || no > jmlPaket) { cout << "No paket salah.\n"; return; }
    Paket* p = paket + (no - 1);
    p->harga = harga;
    cout << "Harga " << p->seri << " " << p->nama << " jadi " << harga << endl;
}

// Hapus paket, elemen sesudahnya digeser
void hapusPaket(int no) {
    if (no < 1 || no > jmlPaket) { cout << "No paket salah.\n"; return; }
    for (int i = no - 1; i < jmlPaket - 1; i++) paket[i] = paket[i + 1];
    jmlPaket--;
    cout << "Paket dihapus.\n";
}

// Statistik: paket termurah & termahal di satu seri
void minMaxPaket(string seri) {
    Paket* mn = NULL; Paket* mx = NULL;
    for (Paket* p = paket; p < paket + jmlPaket; p++) {
        if (p->seri != seri) continue;
        if (!mn || p->harga < mn->harga) mn = p;
        if (!mx || p->harga > mx->harga) mx = p;
    }
    if (!mn) { cout << "Tidak ada paket.\n"; return; }
    cout << "Termurah: " << mn->nama << " " << mn->harga << endl;
    cout << "Termahal: " << mx->nama << " " << mx->harga << endl;
}
