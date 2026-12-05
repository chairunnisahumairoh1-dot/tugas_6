
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

// Fungsi untuk membaca angka dan memvalidasi input
long long inputAngka(string pesan, long long minimum, long long maksimum) {
    string teks;
    long long angka;
    char sisa;

    while (true) {
        cout << pesan;
        getline(cin, teks);

        stringstream ss(teks);

        if (ss >> angka && !(ss >> sisa)) {
            if (angka >= minimum && angka <= maksimum) {
                return angka;
            }
        }

        cout << "Input tidak valid! Silakan masukkan angka "
             << minimum << " sampai " << maksimum << ".\n";
    }
}

// Fungsi menampilkan menu
void tampilkanMenu() {
    cout << "\n====================================\n";
    cout << "       PEMESANAN TIKET BUS DIGITAL\n";
    cout << "       DIGITAL BUS TICKET BOOKING\n";
    cout << "====================================\n";
    cout << "1. Malang - Surabaya  : Rp35.000\n";
    cout << "2. Malang - Pasuruan  : Rp20.000\n";
    cout << "3. Malang - Jombang   : Rp25.000\n";
    cout << "====================================\n";
}

// Fungsi mendapatkan nama tujuan
string namaTujuan(int pilihan) {
    if (pilihan == 1) {
        return "Malang - Surabaya";
    } else if (pilihan == 2) {
        return "Malang - Pasuruan";
    } else {
        return "Malang - Jombang";
    }
}

// Fungsi mendapatkan harga tiket
long long hargaTiket(int pilihan) {
    if (pilihan == 1) {
        return 35000;
    } else if (pilihan == 2) {
        return 20000;
    } else {
        return 25000;
    }
}

// Fungsi menampilkan petunjuk penggunaan
void petunjukPenggunaan() {
    cout << "\nPETUNJUK PENGGUNAAN / USER GUIDE\n";
    cout << "1. Pilih tujuan perjalanan.\n";
    cout << "2. Masukkan jumlah penumpang.\n";
    cout << "3. Masukkan umur setiap penumpang.\n";
    cout << "4. Masukkan batas anggaran.\n";
    cout << "5. Bayar sesuai total pembayaran.\n";
    cout << "6. Program akan menghitung kembalian.\n";
}

// Fungsi pembayaran
long long prosesPembayaran(long long total) {
    long long bayar;

    cout << "\n========== PEMBAYARAN ==========\n";
    cout << "Total pembayaran : Rp" << total << endl;

    do {
        bayar = inputAngka(
            "Masukkan uang pembayaran: Rp",
            0,
            1000000000000LL
        );

        if (bayar < total) {
            cout << "\nUang kamu masih kurang!\n";
            cout << "Kekurangan uang : Rp" << total - bayar << endl;
            cout << "Silakan masukkan uang lagi.\n";
        }

    } while (bayar < total);

    cout << "\nPembayaran berhasil!\n";
    cout << "Uang dibayarkan : Rp" << bayar << endl;
    cout << "Total pembayaran: Rp" << total << endl;
    cout << "Uang kembalian  : Rp" << bayar - total << endl;

    return bayar - total;
}

// Fungsi menampilkan riwayat transaksi
void tampilkanRiwayat(
    string tujuan[],
    int jumlah[],
    long long total[],
    int banyak
) {
    long long pendapatan = 0;

    cout << "\n===============================================\n";
    cout << "             RIWAYAT PEMESANAN\n";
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
            "Masukkan jumlah penumpang (1-100): ",
            1, 100
        );

        // Memasukkan umur setiap penumpang
        int umur[100];

        cout << "\nMasukkan umur setiap penumpang:\n";

        for (int i = 0; i < jumlah; i++) {
            umur[i] = inputAngka(
                "Umur penumpang ke-" + to_string(i + 1) + ": ",
                1, 120
            );
        }

        // Menghitung pembayaran
        long long subtotal = harga * jumlah;
        long long biayaBahanBakar =
            BIAYA_BAHAN_BAKAR * jumlah;

        long long diskon = 0;

        if (subtotal > 100000) {
            diskon = subtotal * 1 / 100;
        }

        long long total =
            subtotal + biayaBahanBakar - diskon;

        cout << "\n====================================\n";
        cout << "          RINGKASAN PEMESANAN\n";
        cout << "          BOOKING SUMMARY\n";
        cout << "====================================\n";

        cout << "Tujuan perjalanan : " << tujuan << endl;
        cout << "Harga tiket       : Rp" << harga << endl;
        cout << "Jumlah penumpang  : " << jumlah << endl;
        cout << "Subtotal tiket    : Rp" << subtotal << endl;
        cout << "Biaya bahan bakar : Rp" << biayaBahanBakar << endl;
        cout << "Diskon 1%         : Rp" << diskon << endl;

        cout << "------------------------------------\n";
        cout << "TOTAL PEMBAYARAN  : Rp" << total << endl;
        cout << "====================================\n";

        // Membandingkan dengan batas anggaran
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

        // Proses pembayaran dan kembalian
        prosesPembayaran(total);

        // Menyimpan transaksi ke dalam array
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

    // Menampilkan seluruh transaksi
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
