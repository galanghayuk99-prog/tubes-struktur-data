// riwayat.h - Menu Riwayat / Laporan Transaksi (Stack, LIFO)
#pragma once
#include "konsol.h"

struct Trx {
    string id;
    string nama;
    string unit;
    string seri;
    int durasi;
    int biaya;
    Trx* next;
};

Trx* topTrx = NULL;
int jmlTrx = 0;
int noTrx = 0;   // counter ID

// Push: transaksi baru jadi top
void push(string nama, string unit, string seri, int durasi, int biaya) {
    Trx* t = new Trx{"T" + to_string(++noTrx), nama, unit, seri, durasi, biaya, topTrx};
    topTrx = t;
    jmlTrx++;
}

void cetakTrx(Trx* t) {
    cout << t->id << " | " << t->nama << " | " << t->unit << " " << t->seri
         << " | " << t->durasi << " jam | " << t->biaya << " | Lunas\n";
}

void lihatTerakhir() {
    if (!topTrx) { cout << "Belum ada transaksi.\n"; return; }
    cetakTrx(topTrx);
}

void lihatRiwayat() {
    if (!topTrx) { cout << "Belum ada transaksi.\n"; return; }
    for (Trx* t = topTrx; t; t = t->next) cetakTrx(t);
}

void cariRiwayat(string nama) {
    bool ada = false;
    for (Trx* t = topTrx; t; t = t->next)
        if (t->nama == nama) { cetakTrx(t); ada = true; }
    if (!ada) cout << "Riwayat tidak ada.\n";
}

// Pop: refund transaksi terakhir, durasi unit ikut dikurangi
void refund() {
    if (!topTrx) { cout << "Belum ada transaksi.\n"; return; }
    Trx* t = topTrx;
    Unit* u = cariUnit(t->unit);
    if (u && u->status == "Dipakai" && u->penyewa == t->nama) {
        u->sisa -= t->durasi;
        if (u->sisa <= 0) { u->sisa = 0; u->status = "Kosong"; u->penyewa = ""; }
    }
    cout << t->id << " dibatalkan. Refund " << t->biaya << endl;
    topTrx = t->next;
    delete t;
    jmlTrx--;
}
