// konsol.h - Menu Seri & Unit (Multiple Linked List)
// Parent: Seri PS -> Child: Unit konsol
#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Unit {
    string id;
    string status;    // "Kosong" / "Dipakai"
    string penyewa;   // nama penyewa, kosong kalau status Kosong
    int sisa;         // sisa durasi (jam)
    Unit* next;
};

struct Seri {
    string nama;
    int tarif;        // tarif per jam
    Unit* child;      // head list unit
    Seri* next;
};

Seri* headSeri = NULL;

Seri* cariSeri(string nama) {
    for (Seri* s = headSeri; s; s = s->next)
        if (s->nama == nama) return s;
    return NULL;
}

Unit* cariUnit(string id) {
    for (Seri* s = headSeri; s; s = s->next)
        for (Unit* u = s->child; u; u = u->next)
            if (u->id == id) return u;
    return NULL;
}

// Cari unit kosong pertama di seri tertentu
Unit* cariUnitKosong(string namaSeri) {
    Seri* s = cariSeri(namaSeri);
    if (!s) return NULL;
    for (Unit* u = s->child; u; u = u->next)
        if (u->status == "Kosong") return u;
    return NULL;
}

void tambahSeri(string nama, int tarif) {
    if (cariSeri(nama)) { cout << "Seri sudah ada.\n"; return; }
    Seri* baru = new Seri{nama, tarif, NULL, NULL};
    if (!headSeri) headSeri = baru;
    else { Seri* b = headSeri; while (b->next) b = b->next; b->next = baru; }
    cout << "Seri " << nama << " ditambah.\n";
}

void tambahUnit(string namaSeri, string id) {
    Seri* s = cariSeri(namaSeri);
    if (!s) { cout << "Seri tidak ada. Ditolak.\n"; return; }
    if (cariUnit(id)) { cout << "ID unit sudah ada.\n"; return; }
    Unit* baru = new Unit{id, "Kosong", "", 0, NULL};
    if (!s->child) s->child = baru;
    else { Unit* b = s->child; while (b->next) b = b->next; b->next = baru; }
    cout << "Unit " << id << " masuk " << namaSeri << endl;
}

int hitungKosong(Seri* s) {
    int n = 0;
    for (Unit* u = s->child; u; u = u->next) if (u->status == "Kosong") n++;
    return n;
}

int hitungUnit(Seri* s) {
    int n = 0;
    for (Unit* u = s->child; u; u = u->next) n++;
    return n;
}

// Traverse parent -> child
void lihatKonsol() {
    if (!headSeri) { cout << "Belum ada seri.\n"; return; }
    for (Seri* s = headSeri; s; s = s->next) {
        cout << s->nama << " (" << s->tarif << "/jam) Kosong: " << hitungKosong(s) << "/" << hitungUnit(s) << endl;
        for (Unit* u = s->child; u; u = u->next) {
            cout << "  " << u->id << " " << u->status;
            if (u->status == "Dipakai") cout << " (" << u->penyewa << ", sisa " << u->sisa << " jam)";
            cout << endl;
        }
    }
}

void lihatUnitKosong() {
    int total = 0;
    for (Seri* s = headSeri; s; s = s->next)
        for (Unit* u = s->child; u; u = u->next)
            if (u->status == "Kosong") { cout << u->id << " (" << s->nama << ")\n"; total++; }
    cout << "Total kosong: " << total << endl;
}

void cariSeriMenu(string nama) {
    Seri* s = cariSeri(nama);
    if (!s) { cout << "Seri tidak ada.\n"; return; }
    cout << s->nama << " | " << s->tarif << "/jam | Kosong " << hitungKosong(s) << "/" << hitungUnit(s) << endl;
}

void ubahTarif(string nama, int tarif) {
    Seri* s = cariSeri(nama);
    if (!s) { cout << "Seri tidak ada.\n"; return; }
    s->tarif = tarif;
    cout << "Tarif " << nama << " jadi " << tarif << endl;
}

void hapusUnit(string id) {
    for (Seri* s = headSeri; s; s = s->next) {
        Unit* prev = NULL;
        for (Unit* u = s->child; u; prev = u, u = u->next) {
            if (u->id != id) continue;
            if (u->status == "Dipakai") { cout << "Unit sedang dipakai. Ditolak.\n"; return; }
            if (prev) prev->next = u->next; else s->child = u->next;
            delete u;
            cout << "Unit dihapus.\n";
            return;
        }
    }
    cout << "Unit tidak ada.\n";
}

// Hapus seri: free semua child dulu
void hapusSeri(string nama) {
    Seri* prev = NULL;
    for (Seri* s = headSeri; s; prev = s, s = s->next) {
        if (s->nama != nama) continue;
        for (Unit* u = s->child; u; u = u->next)
            if (u->status == "Dipakai") { cout << "Ada unit dipakai. Ditolak.\n"; return; }
        while (s->child) { Unit* t = s->child; s->child = t->next; delete t; }
        if (prev) prev->next = s->next; else headSeri = s->next;
        delete s;
        cout << "Seri dihapus.\n";
        return;
    }
    cout << "Seri tidak ada.\n";
}
