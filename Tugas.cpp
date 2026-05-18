#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

class RekeningBank {
protected:
    string namaNasabah;
    double saldo;

public:
    RekeningBank(string nama, double saldoAwal) : namaNasabah(nama), saldo(saldoAwal) {}

    virtual void potongAdmin() = 0;

    virtual void tampilkanInfo() {
        cout << "Nama Nasabah   : " << namaNasabah << endl;
        cout << "Saldo Saat Ini : Rp " << fixed << setprecision(0) << saldo << endl;
    }

    virtual ~RekeningBank() {}
};

class RekeningSyariah : public RekeningBank {
public:
    RekeningSyariah(string nama, double saldoAwal) : RekeningBank(nama, saldoAwal) {}

    void potongAdmin() override {
        cout << "Sedang Memproses Transaksi " << namaNasabah << " (Syariah) -> Bebas biaya admin!." << endl;
    }
};

class RekeningKonvensional : public RekeningBank {
public:
    RekeningKonvensional(string nama, double saldoAwal) : RekeningBank(nama, saldoAwal) {}

    void potongAdmin() override {
        cout << "Sedang Memproses Transaksi " << namaNasabah << " (Konvensional) -> Potong saldo Rp 15.000." << endl;
        saldo -= 15000;
    }
};

class RekeningPremium : public RekeningBank {
public:
    RekeningPremium(string nama, double saldoAwal) : RekeningBank(nama, saldoAwal) {}

    void potongAdmin() override {
        // Aturan dinamis sesuai soal
        if (saldo > 10000000) {
            cout << "Sedang Memproses Transaksi " << namaNasabah << " (Premium) -> Saldo di atas Rp 10 Juta, Bebas biaya admin!." << endl;
        } else {
            cout << "Sedang Memproses Transaksi " << namaNasabah << " (Premium) -> Saldo <= Rp 10 Juta, Potong saldo Rp 50.000." << endl;
            saldo -= 50000;
        }
    }
};

int main() {
    vector<RekeningBank*> daftarNasabah;

    daftarNasabah.push_back(new RekeningSyariah("Ahmad Fadhil", 5000000));
    daftarNasabah.push_back(new RekeningKonvensional("Vestia Zeta", 5000000));
    daftarNasabah.push_back(new RekeningPremium("Kobo Kanaeru", 15000000));

    cout << "===================\n";
    cout << " BANK GIBRAN JAYA \n";
    cout << "===================\n\n";

    for (RekeningBank* nasabah : daftarNasabah) {
        nasabah->potongAdmin();
        nasabah->tampilkanInfo();
        cout << "------------------------------------------\n";
    }

    cout << "Terimakasih telah menggunakan layanan Bank Gibran Jaya.\n";
    cout << endl;

    for (RekeningBank* nasabah : daftarNasabah) {
        delete nasabah;
    }
    
    daftarNasabah.clear();

    return 0;
}