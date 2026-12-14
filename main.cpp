// main.cpp - Rental PS (Owner POV)
// Compile: g++ main.cpp -o rentalps   (C++11 ke atas)
#include "paket.h"
#include "konsol.h"
#include "antrian.h"
#include "riwayat.h"
#include "sewa.h"
#include "statistik.h"

void dataAwal() {
    tambahSeri("PS3", 8000);
    tambahSeri("PS4", 15000);
    tambahSeri("PS5", 25000);
    string id[] = {"U01", "U02", "U03", "U04", "U05", "U06"};
    string seri[] = {"PS3", "PS3", "PS4", "PS4", "PS5", "PS5"};
    for (int i = 0; i < 6; i++) tambahUnit(seri[i], id[i]);
}

int baca(string label) { int x; cout << label; cin >> x; return x; }
string bacaS(string label) { string x; cout << label; cin >> x; return x; }

// ===== OWNER =====
void menuOwner() {
    int m;
    do {
        cout << "\n=== RENTAL PS (OWNER) ===\n"
                "1. Kelola Seri & Unit\n"
                "2. Kelola Paket Tarif\n"
                "3. Kelola Antrian\n"
                "4. Kelola Sewa & Pembayaran\n"
                "5. Laporan Transaksi\n"
                "6. Statistik\n"
                "0. Keluar\n";
        m = baca("Pilih: ");
        int s;
        switch (m) {
        case 1:
            cout << "1. Lihat semua  2. Cari seri  3. Unit kosong  4. Tambah seri\n"
                    "5. Tambah unit  6. Ubah tarif  7. Hapus unit  8. Hapus seri\n";
            s = baca("Pilih: ");
            if (s == 1) lihatKonsol();
            else if (s == 2) cariSeriMenu(bacaS("Seri: "));
            else if (s == 3) lihatUnitKosong();
            else if (s == 4) { string n = bacaS("Seri: "); tambahSeri(n, baca("Tarif: ")); }
            else if (s == 5) { string n = bacaS("Seri: "); tambahUnit(n, bacaS("ID unit: ")); }
            else if (s == 6) { string n = bacaS("Seri: "); ubahTarif(n, baca("Tarif baru: ")); }
            else if (s == 7) hapusUnit(bacaS("ID unit: "));
            else if (s == 8) hapusSeri(bacaS("Seri: "));
            break;
        case 2:
            cout << "1. Lihat semua  2. Cari durasi (per seri)  3. Termurah/Termahal (per seri)\n"
                    "4. Tambah paket  5. Ubah harga  6. Hapus paket\n";
            s = baca("Pilih: ");
            if (s == 1) lihatPaket();
            else if (s == 2) { string sr = bacaS("Seri: "); cariPaket(sr, baca("Durasi: ")); }
            else if (s == 3) minMaxPaket(bacaS("Seri: "));
            else if (s == 4) { string sr = bacaS("Seri: "); string n = bacaS("Nama: "); int d = baca("Durasi: "); tambahPaket(sr, n, d, baca("Harga: ")); }
            else if (s == 5) { int n = baca("No paket: "); ubahHarga(n, baca("Harga baru: ")); }
            else if (s == 6) hapusPaket(baca("No paket: "));
            break;
        case 3:
            cout << "1. Tambah antrian  2. Lihat antrian  3. Hapus antrian (batal/no-show)\n";
            s = baca("Pilih: ");
            if (s == 1) { string n = bacaS("Nama: "); enqueue(n, bacaS("Seri: ")); }
            else if (s == 2) lihatAntrian();
            else if (s == 3) hapusAntri(bacaS("Nama: "));
            break;
        case 4:
            cout << "1. Bayar & mulai main  2. Lihat sewa aktif  3. Tambah durasi  4. Selesaikan sewa\n";
            s = baca("Pilih: ");
            if (s == 1) bayarMulai();
            else if (s == 2) lihatSewa();
            else if (s == 3) tambahDurasi(bacaS("ID unit: "));
            else if (s == 4) selesaiMain(bacaS("ID unit: "));
            break;
        case 5:
            cout << "1. Transaksi terakhir  2. Semua transaksi  3. Cari nama  4. Refund terakhir\n";
            s = baca("Pilih: ");
            if (s == 1) lihatTerakhir();
            else if (s == 2) lihatRiwayat();
            else if (s == 3) cariRiwayat(bacaS("Nama: "));
            else if (s == 4) refund();
            break;
        case 6: statistik(); break;
        }
    } while (m != 0);
}

int main() {
    dataAwal();
    menuOwner();
    cout << "Terima kasih.\n";
    return 0;
}
