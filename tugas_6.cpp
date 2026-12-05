#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

// Fungsi input angka
long long inputAngka(string pesan, long long minimum, long long maksimum) {
    string teks;
    long long angka;

    while (true) {
        cout << pesan;
        getline(cin, teks);

        stringstream ss(teks);

        if (ss >> angka) {
            ss >> ws;

            if (ss.eof() && angka >= minimum && angka <= maksimum) {
                return angka;
            }
        }

        cout << "Input tidak valid! Silakan coba lagi.\n";
    }
}

// Fungsi input nama
string inputNama(string pesan) {
    string nama;

    while (true) {
        cout << pesan;
        getline(cin, nama);

        if (nama.find_first_not_of(" \t") != string::npos) {
            return nama;
        }

        cout << "Nama tidak boleh kosong!\n";
    }
}

// Fungsi menampilkan menu
void tampilkanMenu() {
    cout << "\n====================================\n";
    cout << "       PEMESANAN TIKET BUS DIGITAL\n";
    cout << "       DIGITAL BUS TICKET BOOKING\n";
    cout << "====================================\n";
    cout << "1. Malang - Surabaya : Rp35.000\n";
    cout << "2. Malang - Pasuruan : Rp20.000\n";
    cout << "3. Malang - Jombang  : Rp25.000\n";
    cout << "====================================\n";
}

// Fungsi menentukan tujuan
string namaTujuan(int pilihan) {
    if (pilihan == 1) {
        return "Malang - Surabaya";
    } else if (pilihan == 2) {
        return "Malang - Pasuruan";
    } else {
        return "Malang - Jombang";
    }
}

// Fungsi menentukan harga tiket
long long hargaTiket(int pilihan) {
    if (pilihan == 1) {
        return 35000;
    } else if (pilihan == 2) {
        return 20000;
    } else {
        return 25000;
    }
}

// Fungsi petunjuk penggunaan
void petunjukPenggunaan() {
    cout << "\nPETUNJUK PENGGUNAAN / USER GUIDE\n";
    cout << "1. Pilih tujuan perjalanan.\n";
    cout << "2. Masukkan jumlah penumpang.\n";
    cout << "3. Masukkan nama dan umur setiap penumpang.\n";
    cout << "4. Masukkan batas anggaran.\n";
    cout << "5. Lakukan pembayaran.\n";
    cout << "6. Jika uang kurang, masukkan uang tambahan.\n";
    cout << "7. Program menghitung kembalian.\n";
}

// Fungsi menampilkan data penumpang
void tampilkanPenumpang(
    const vector<string>& nama,
    const vector<int>& umur
) {
    cout << "\n========== DATA PENUMPANG ==========\n";
    cout << "No\tNama\t\tUmur\n";

    for (int i = 0; i < nama.size(); i++) {
        cout << i + 1 << "\t"
             << nama[i] << "\t\t"
             << umur[i] << endl;
    }
}

// Fungsi pembayaran
void prosesPembayaran(long long total) {
    long long bayar;
    long long totalBayar = 0;

    cout << "\n========== PEMBAYARAN ==========\n";
    cout << "Total pembayaran: Rp" << total << endl;

    while (totalBayar < total) {
        long long kekurangan = total - totalBayar;

        cout << "\nUang yang sudah dibayarkan: Rp"
             << totalBayar << endl;

        cout << "Kekurangan pembayaran: Rp"
             << kekurangan << endl;

        bayar = inputAngka(
            "Masukkan uang pembayaran: Rp",
            1,
            1000000000000LL
        );

        totalBayar += bayar;

        if (totalBayar < total) {
            cout << "\nMaaf, uang kamu masih kurang!\n";
            cout << "Kekurangan: Rp"
                 << total - totalBayar << endl;

            cout << "Silakan masukkan uang tambahan.\n";
        }
    }

    cout << "\n====================================\n";
    cout << "       PEMBAYARAN BERHASIL\n";
    cout << "====================================\n";

    cout << "Total pembayaran : Rp" << total << endl;
    cout << "Total uang masuk : Rp" << totalBayar << endl;
    cout << "Uang kembalian   : Rp"
         << totalBayar - total << endl;

    cout << "====================================\n";
}

// Fungsi riwayat transaksi
void tampilkanRiwayat(
    string tujuan[],
    int jumlah[],
    long long total[],
    int banyak
) {
    long long pendapatan = 0;

    cout << "\n===============================================\n";
    cout << "                RIWAYAT PEMESANAN\n";
    cout << "===============================================\n";

    cout << "No\tTujuan\t\t\tJumlah\tTotal\n";

    for (int i = 0; i < banyak; i++) {
        cout << i + 1 << "\t"
             << tujuan[i] << "\t"
             << jumlah[i] << "\tRp"
             << total[i] << endl;

        pendapatan += total[i];
    }

    cout << "-----------------------------------------------\n";
    cout << "Total seluruh pendapatan: Rp" << pendapatan << endl;
    cout << "===============================================\n";
}

// Program utama
int main() {
    const long long BIAYA_BAHAN_BAKAR = 5000;
    const int MAKS_TRANSAKSI = 100;

    string dataTujuan[MAKS_TRANSAKSI];
    int dataJumlah[MAKS_TRANSAKSI];
    long long dataTotal[MAKS_TRANSAKSI];

    int banyakTransaksi = 0;
    int ulang;

    petunjukPenggunaan();

    do {
        if (banyakTransaksi >= MAKS_TRANSAKSI) {
            cout << "\nBatas transaksi sudah tercapai.\n";
            break;
        }

        tampilkanMenu();

        int pilihan = inputAngka(
            "Pilih tujuan (1-3): ", 1, 3
        );

        string tujuan = namaTujuan(pilihan);
        long long harga = hargaTiket(pilihan);

        int jumlah = inputAngka(
            "Masukkan jumlah penumpang: ",
            1, 1000000
        );

        // Input nama dan umur penumpang
        vector<string> nama;
        vector<int> umur;

        cout << "\n========== INPUT DATA PENUMPANG ==========\n";

        for (int i = 0; i < jumlah; i++) {
            cout << "\nData Penumpang ke-" << i + 1 << endl;

            nama.push_back(inputNama("Masukkan nama: "));

            int usia = inputAngka(
                "Masukkan umur: ", 1, 120
            );

            umur.push_back(usia);
        }

        tampilkanPenumpang(nama, umur);

        // Menghitung tiket dan bahan bakar
        long long subtotal = harga * jumlah;

        long long biayaBahanBakar =
            BIAYA_BAHAN_BAKAR * jumlah;

        long long totalSebelumDiskon =
            subtotal + biayaBahanBakar;

        // Menghitung diskon 1%
        long long diskon = 0;

        if (totalSebelumDiskon > 100000) {
            diskon = totalSebelumDiskon * 1 / 100;
        }

        // Total akhir setelah diskon
        long long total = totalSebelumDiskon - diskon;

        // Ringkasan pemesanan
        cout << "\n====================================\n";
        cout << "          RINGKASAN PEMESANAN\n";
        cout << "          BOOKING SUMMARY\n";
        cout << "====================================\n";

        cout << "Tujuan perjalanan    : " << tujuan << endl;
        cout << "Harga tiket          : Rp" << harga << endl;
        cout << "Jumlah penumpang     : " << jumlah << endl;
        cout << "Subtotal tiket       : Rp" << subtotal << endl;
        cout << "Biaya bahan bakar    : Rp" << biayaBahanBakar << endl;
        cout << "Total sebelum diskon : Rp" << totalSebelumDiskon << endl;

        cout << "------------------------------------\n";
        cout << "           INFORMASI DISKON\n";
        cout << "------------------------------------\n";
        cout << "Diskon                : 1%\n";
        cout << "Jumlah diskon         : Rp" << diskon << endl;

        if (diskon > 0) {
            cout << "Status diskon         : BERHASIL DIDAPATKAN\n";
            cout << "Selamat! Kamu mendapat diskon 1%.\n";
        } else {
            cout << "Status diskon         : BELUM MEMENUHI SYARAT\n";
            cout << "Diskon berlaku jika total di atas Rp100.000.\n";
        }

        cout << "------------------------------------\n";
        cout << "TOTAL PEMBAYARAN      : Rp" << total << endl;
        cout << "====================================\n";

        // Perbandingan anggaran
        long long anggaran = inputAngka(
            "\nMasukkan batas anggaran kamu: Rp",
            1,
            1000000000000LL
        );

        cout << "\n========== PERBANDINGAN ANGGARAN ==========\n";
        cout << "Batas anggaran : Rp" << anggaran << endl;
        cout << "Total biaya    : Rp" << total << endl;

        if (total <= anggaran) {
            cout << "Status: Biaya masih sesuai anggaran.\n";
            cout << "Sisa anggaran: Rp" << anggaran - total << endl;
        } else {
            cout << "Status: Biaya melebihi anggaran.\n";
            cout << "Kekurangan anggaran: Rp" << total - anggaran << endl;
        }

        // Pembayaran dan kembalian
        prosesPembayaran(total);

        // Menyimpan transaksi
        dataTujuan[banyakTransaksi] = tujuan;
        dataJumlah[banyakTransaksi] = jumlah;
        dataTotal[banyakTransaksi] = total;

        banyakTransaksi++;

        cout << "\nPemesanan berhasil disimpan!\n";

        if (banyakTransaksi < MAKS_TRANSAKSI) {
            cout << "\nApakah ingin memesan tiket lagi?\n";
            cout << "1. Ya\n";
            cout << "2. Tidak\n";

            ulang = inputAngka("Pilihan: ", 1, 2);
        } else {
            ulang = 2;
        }

    } while (ulang == 1);

    // Menampilkan riwayat transaksi
    if (banyakTransaksi > 0) {
        tampilkanRiwayat(
            dataTujuan,
            dataJumlah,
            dataTotal,
            banyakTransaksi
        );
    }

    cout << "\nTerima kasih telah menggunakan layanan kami!\n";
    cout << "Thank you for using our service!\n";

    return 0;
}
