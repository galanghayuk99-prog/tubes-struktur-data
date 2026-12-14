// statistik.h - Menu Statistik: count, min, max, avg, sum
#pragma once
#include "paket.h"
#include "konsol.h"
#include "antrian.h"
#include "riwayat.h"

void statistik() {
    int total = 0, kosong = 0, minT = 0, maxT = 0;
    bool first = true;
    for (Seri* s = headSeri; s; s = s->next) {
        if (first || s->tarif < minT) minT = s->tarif;
        if (first || s->tarif > maxT) maxT = s->tarif;
        first = false;
        total += hitungUnit(s);
        kosong += hitungKosong(s);
    }
    cout << "Total unit        : " << total << endl;
    cout << "Kosong / Dipakai  : " << kosong << " / " << total - kosong << endl;
    cout << "Tarif min / max   : " << minT << " / " << maxT << endl;
    cout << "Jumlah antrian    : " << jmlAntri << endl;

    int sum = 0, minB = 0, maxB = 0;
    first = true;
    for (Trx* t = topTrx; t; t = t->next) {
        sum += t->biaya;
        if (first || t->biaya < minB) minB = t->biaya;
        if (first || t->biaya > maxB) maxB = t->biaya;
        first = false;
    }
    cout << "Total transaksi   : " << jmlTrx << endl;
    cout << "Biaya min / max   : " << minB << " / " << maxB << endl;
    cout << "Rata-rata biaya   : " << (jmlTrx ? sum / jmlTrx : 0) << endl;
    cout << "Total pendapatan  : " << sum << endl;

    for (Seri* s = headSeri; s; s = s->next) {
        int pend = 0;
        for (Trx* t = topTrx; t; t = t->next) if (t->seri == s->nama) pend += t->biaya;
        cout << "Pendapatan " << s->nama << "    : " << pend << endl;
    }
}
