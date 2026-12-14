// antrian.h - Menu Antrian (Queue, FIFO)
#pragma once
#include "konsol.h"

struct Antri {
    string nama;
    string seri;
    Antri* next;
};

Antri* depan = NULL;
Antri* belakang = NULL;
int jmlAntri = 0;

// Enqueue: tambah di belakang
void enqueue(string nama, string seri) {
    if (!cariSeri(seri)) { cout << "Seri tidak ada.\n"; return; }
    Antri* a = new Antri{nama, seri, NULL};
    if (!belakang) depan = belakang = a;
    else { belakang->next = a; belakang = a; }
    jmlAntri++;
    cout << nama << " masuk antrian no " << jmlAntri << endl;
}

// Dequeue: keluarkan dari depan
void dequeue() {
    if (!depan) return;
    Antri* t = depan;
    depan = depan->next;
    if (!depan) belakang = NULL;
    delete t;
    jmlAntri--;
}

void lihatAntrian() {
    if (!depan) { cout << "Antrian kosong.\n"; return; }
    cout << "Front";
    for (Antri* a = depan; a; a = a->next) cout << " -> [" << a->nama << " " << a->seri << "]";
    cout << " <- Rear\nJumlah antrian: " << jmlAntri << endl;
}

// Hapus dari mana saja (batal / no-show)
void hapusAntri(string nama) {
    Antri* prev = NULL;
    for (Antri* a = depan; a; prev = a, a = a->next) {
        if (a->nama != nama) continue;
        if (prev) prev->next = a->next; else depan = a->next;
        if (a == belakang) belakang = prev;
        delete a;
        jmlAntri--;
        cout << nama << " keluar dari antrian.\n";
        return;
    }
    cout << "Nama tidak ada di antrian.\n";
}
