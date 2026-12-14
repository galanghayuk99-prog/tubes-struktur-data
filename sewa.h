// sewa.h - Menu Bayar & Mulai Main, Kelola Sewa
// Alur: bayar dulu -> baru main. Pakai MLL + Queue + Stack + Array
#pragma once
#include "paket.h"
#include "konsol.h"
#include "antrian.h"
#include "riwayat.h"

// Pilih paket khusus seri tertentu, return pointer paket (NULL kalau salah)
Paket* pilihPaket(string seri) {
    cout << "Paket " << seri << ":\n";
    lihatPaket(seri);
    int no;
    cout << "Pilih paket: "; cin >> no;
    if (no < 1 || no > jmlPaket || paket[no - 1].seri != seri) { cout << "Paket salah.\n"; return NULL; }
    return paket + (no - 1);
}

bool konfirmasiBayar(int biaya) {
    char c;
    cout << "Biaya: " << biaya << "\nBayar? (y/n): "; cin >> c;
    if (c != 'y') { cout << "Dibatalkan.\n"; return false; }
    cout << "Lunas.\n";
    return true;
}

// Cek unit kosong dulu -> baru minta bayar
void bayarMulai() {
    if (!depan) { cout << "Antrian kosong.\n"; return; }
    Unit* u = cariUnitKosong(depan->seri);
    if (!u) { cout << depan->seri << " penuh. Tunggu.\n"; return; }
    cout << "Antrian depan: " << depan->nama << " (" << depan->seri << ") -> unit " << u->id << endl;
    Paket* p = pilihPaket(depan->seri);
    if (!p || !konfirmasiBayar(p->harga)) return;
    u->status = "Dipakai";
    u->penyewa = depan->nama;
    u->sisa = p->durasi;
    push(depan->nama, u->id, depan->seri, p->durasi, p->harga);
    dequeue();
    cout << "Selamat main " << u->penyewa << " @ " << u->id << " (" << u->sisa << " jam)\n";
}

void lihatSewa() {
    bool ada = false;
    for (Seri* s = headSeri; s; s = s->next)
        for (Unit* u = s->child; u; u = u->next)
            if (u->status == "Dipakai") {
                cout << u->id << " | " << u->penyewa << " | " << s->nama << " | sisa " << u->sisa << " jam\n";
                ada = true;
            }
    if (!ada) cout << "Tidak ada sewa aktif.\n";
}

// Tambah durasi = bayar lagi, transaksi terpisah
void tambahDurasi(string id) {
    Unit* u = cariUnit(id);
    if (!u) { cout << "Unit tidak ada.\n"; return; }
    if (u->status != "Dipakai") { cout << "Unit tidak sedang dipakai.\n"; return; }
    string namaSeri;
    for (Seri* s = headSeri; s; s = s->next)
        for (Unit* x = s->child; x; x = x->next)
            if (x == u) namaSeri = s->nama;
    Paket* p = pilihPaket(namaSeri);
    if (!p || !konfirmasiBayar(p->harga)) return;
    u->sisa += p->durasi;
    push(u->penyewa, u->id, namaSeri, p->durasi, p->harga);
    cout << "Sisa durasi " << u->id << ": " << u->sisa << " jam\n";
}

void selesaiMain(string id) {
    Unit* u = cariUnit(id);
    if (!u) { cout << "Unit tidak ada.\n"; return; }
    if (u->status != "Dipakai") { cout << "Unit tidak sedang dipakai.\n"; return; }
    cout << u->penyewa << " selesai main.\n";
    u->status = "Kosong";
    u->penyewa = "";
    u->sisa = 0;
}
