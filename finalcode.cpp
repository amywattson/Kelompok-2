#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int jumlah_unit = 5;
const int maks = 3;
const int tarif = 10000;
const int satuan = 3600;

struct PS {
    string nama;
    bool dipakai;
    time_t selesai;
};

PS unit[jumlah_unit];
string antrean[jumlah_unit][maks];
int jumlah_antrean[jumlah_unit];

// Fungsi garis
void garis(char c = '=', int panjang = 46) {
    cout << string(panjang, c) << "\n";
}

// Fungsi ubah detik menjadi teks "JJ:MM:DD"
string jam(long detik) {
    if (detik < 0) detik = 0;
    int j = detik / 3600;
    int m = (detik % 3600) / 60;
    int d = detik % 60;

    return (j < 10 ? "0" : "") + to_string(j) + ":" +
           (m < 10 ? "0" : "") + to_string(m) + ":" +
           (d < 10 ? "0" : "") + to_string(d);
}

// Fungsi validasi angka
int bacaAngka(const string& prompt, int minimal, int maksimal) {
    while (true) {
        cout << prompt;
        string baris;
        getline(cin, baris);
        try {
            size_t pos;
            int nilai = stoi(baris, &pos);
            if (pos != baris.size()) throw invalid_argument("sisa");
            if (nilai < minimal || nilai > maksimal) {
                cout << "[!] Masukkan angka " << minimal << " - " << maksimal << ".\n";
                continue;
            }
            return nilai;
        } catch (...) {
            cout << "[!] Input tidak valid, masukkan angka.\n";
        }
    }
}

// Fungsi validasi nama kosong atau tidak
string bacaNama() {
    while (true) {
        cout << "Nama pelanggan: ";
        string nama;
        getline(cin, nama);
        if (!nama.empty() && nama.find_first_not_of(' ') != string::npos) return nama;
        cout << "[!] Nama tidak boleh kosong.\n";
    }
}

int pilihUnit(const string& aksi) {
    int n = bacaAngka("Pilih unit untuk " + aksi + "(1-5, 0 = batal): ", 0, jumlah_unit);
    return n - 1;
}

void tampilStatus() {
    cout << "\n";
    garis('=');
    cout << "Status Unit Rental PS\n";
    garis('=');

    for (int i = 0; i < jumlah_unit; i++) {
        cout << "Unit" << i + 1 << " : ";
        if (unit[i].dipakai) {
            long sisa = (long)(unit[i].selesai - time(0));
            cout << "Digunakan oleh " << unit[i].nama << " - ";
            if (sisa > 0) cout << jam(sisa);
            else cout << "Waktu Habis";
            cout << "\n";
        } else {
            cout << "Kosong\n";
        }

        cout << "Antrean(" << jumlah_antrean[i] << "/" << maks << "): ";
        if (jumlah_antrean[i] == 0) {
            cout << "-";
        } else {
            for (int j = 0; j < jumlah_antrean[i]; j++) {
                cout << j + 1 << "." << antrean[i][j];
                if (j != jumlah_antrean[i] - 1) cout << ", ";
            }
        }
        cout << "\n";
        garis('-');
    }
}

void tampilMenu() {
    cout << "\n";
    cout << "Menu\n";
    cout << "1. Booking PS\n";
    cout << "2. Akhiri Sewa\n";
    cout << "3. Lihat Unit\n";
    cout << "0. Keluar\n";
}

// Proses durasi + pembayaran.
int prosesBayar(const string& nama) {
    int durasi = bacaAngka("Durasi(jam, 0 = batal): ", 0, 5);
    if (durasi == 0) {
        cout << "Pemesanan dibatalkan.\n";
        return 0;
    }

    int total = durasi * tarif;
    cout << "Total bayar: Rp " << total << "\n";

    while (true) {
        int bayar = bacaAngka("Bayar(0 = batal): Rp ", 0, 1000000);
        if (bayar == 0) {
            cout << "Pemesanan dibatalkan.\n";
            return 0;
        }
        if (bayar >= total) {
            cout << "Kembalian: Rp " << bayar - total << "\n";
            cout << "Pembayaran berhasil untuk " << nama << " (" << durasi << " jam).\n";
            return durasi;
        }
        cout << "[!] Uang kurang Rp " << total - bayar << ". Silakan bayar ulang atau 0 untuk batal.\n";
    }
}

void in(int u) {
    if (jumlah_antrean[u] >= maks) {
        cout << "Antrean PS " << u + 1 << " sudah penuh(maks " << maks << ").\n";
        return;
    }
    string nama = bacaNama();
    antrean[u][jumlah_antrean[u]] = nama;
    jumlah_antrean[u]++;
    cout << nama << " masuk antrean PS " << u + 1
         << " (urutan ke-" << jumlah_antrean[u] << ").\n";
}

string out(int u) {
    string nama = antrean[u][0];
    for (int i = 0; i < jumlah_antrean[u] - 1; i++) {
        antrean[u][i] = antrean[u][i + 1];
    }
    jumlah_antrean[u]--;
    return nama;
}

void panggil(int u) {
    while (jumlah_antrean[u] > 0) {
        string nama = out(u);
        cout << "\nGiliran antrean: " << nama << " untuk PS5 " << u + 1 << "\n";

        int durasi = prosesBayar(nama);
        if (durasi > 0) {
            unit[u].nama = nama;
            unit[u].dipakai = true;
            unit[u].selesai = time(0) + durasi * satuan;
            cout << nama << " mendapatkan PS " << u + 1 << ".\n";
            break;
        }
        cout << nama << " dikeluarkan dari antrean.\n";
    }
}

void cek() {
    for (int i = 0; i < jumlah_unit; i++) {
        if (unit[i].dipakai && time(0) >= unit[i].selesai) {
            cout << "\nWaktu PS " << i + 1 << " habis! "
                 << unit[i].nama << " selesai menyewa.\n";
            unit[i].dipakai = false;
            unit[i].nama = "";
            panggil(i);
        }
    }
}

void booking() {
    cout << "\n--- Booking ---\n";
    int u = pilihUnit("booking");
    if (u == -1) return;

    if (unit[u].dipakai) {
        cout << "PS " << u + 1 << " sedang dipakai oleh " << unit[u].nama << ".\n";
        int pilih = bacaAngka("Masuk antrean unit ini(1 = Ya, 0 = Tidak): ", 0, 1);
        if (pilih == 1) in(u);
        return;
    }

    string nama = bacaNama();
    int durasi = prosesBayar(nama);
    if (durasi > 0) {
        unit[u].nama = nama;
        unit[u].dipakai = true;
        unit[u].selesai = time(0) + durasi * satuan;
        cout << nama << " mendapatkan PS " << u + 1 << ".\n";
    }
}

void akhiri() {
    cout << "\n--- Akhiri Sewa ---\n";
    int u = pilihUnit("diakhiri");
    if (u == -1) return;

    if (!unit[u].dipakai) {
        cout << "PS " << u + 1 << " sedang tidak disewa.\n";
        return;
    }

    cout << unit[u].nama << " selesai menyewa PS " << u + 1 << ".\n";
    unit[u].dipakai = false;
    unit[u].nama = "";
    panggil(u);
}

int main() {
    for (int i = 0; i < jumlah_unit; i++) {
        unit[i].dipakai = false;
        unit[i].nama = "";
        unit[i].selesai = 0;
        jumlah_antrean[i] = 0;
    }

    while (true) {
        cek();
        tampilStatus();
        tampilMenu();

        int menu = bacaAngka("Pilih menu: ", 0, 3);

        if (menu == 1)
            booking();
        else if (menu == 2)
            akhiri();
        else if (menu == 3)
            tampilStatus();
        else {
            cout << "\nTerima kasih!\n";
            break;
        }
    }

    return 0;
}