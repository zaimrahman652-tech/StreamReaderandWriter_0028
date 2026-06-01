#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <stdexcept>
#include <vector>

using namespace std;

// Class TokoElektronik untuk Manajemen Etalase & Exception Handling
class TokoElektronik {
private:
    // Enkapsulasi: Array berkapasitas 3 elemen untuk barang di etalase
    array<string, 3> etalase;

public:
    // Constructor untuk mengisi data awal secara otomatis
    TokoElektronik() {
        etalase[0] = "Laptop Lenovo";
        etalase[1] = "Smartphone Android";
        etalase[2] = "Smart TV 4K";
    }

    // Method untuk mengambil produk berdasarkan nomorRak
    string ambilProduk(size_t nomorRak) {
        try {
            // Wajib menggunakan .at() untuk memicu out_of_range jika melebihi batas
            return etalase.at(nomorRak);
        }
        catch (const out_of_range& e) {
            // Menangkap error bawaan, lalu melempar kembali (throw) pesan kustom
            throw runtime_error("Gagal Mengambil Barang : Rak nomor " + to_string(nomorRak) + " kosong atau tidak tersedia!");
        }
    }
};

// Fungsi-Fungsi Pembantu untuk Operasi CRUD Gudang (File I/O)
const string FILE_NAME = "gudang.txt";

// 1. READ: Menampilkan daftar barang dari file
void tampilkanGudang() {
    ifstream file(FILE_NAME);
    string baris;
    cout << "\n=== DAFTAR BARANG DI GUDANG ===\n";
    if (!file.is_open()) {
        cout << "(Gudang kosong atau file belum dibuat)\n";
        return;
    }

    int nomor = 1;
    bool adaBarang = false;
    while (getline(file, baris)) {
        if (!baris.empty()) {
            cout << nomor << ". " << baris << endl;
            nomor++;
            adaBarang = true;
        }
    }
    if (!adaBarang) {
        cout << "(Gudang kosong)\n";
    }
    file.close();
}

// 2. CREATE: Menambahkan data barang baru
void tambahBarang() {
    ofstream file(FILE_NAME, ios::app); // ios::app untuk append/menambah di akhir
    if (!file.is_open()) {
        cout << "Gagal membuka file gudang!\n";
        return;
    }

    string namaBarang;
    cout << "Masukkan nama barang baru: ";
    cin.ignore();
    getline(cin, namaBarang);

    if (!namaBarang.empty()) {
        file << namaBarang << "\n";
        cout << "Barang \"" << namaBarang << "\" berhasil ditambahkan ke gudang!\n";
    }
    file.close();
}

// 3. UPDATE: Memperbarui data barang tertentu
void updateBarang() {
    tampilkanGudang();
    ifstream fileIn(FILE_NAME);
    if (!fileIn.is_open()) return;

    vector<string> daftarBarang;
    string baris;
    while (getline(fileIn, baris)) {
        if (!baris.empty()) {
            daftarBarang.push_back(baris);
        }
    }
    fileIn.close();

    if (daftarBarang.empty()) return;

    int pilihan;
    cout << "Pilih nomor barang yang ingin diubah: ";
    cin >> pilihan;

    if (pilihan < 1 || pilihan > static_cast<int>(daftarBarang.size())) {
        cout << "Nomor barang tidak valid!\n";
        return;
    }

    string namaBaru;
    cout << "Masukkan nama baru untuk \"" << daftarBarang[pilihan - 1] << "\": ";
    cin.ignore();
    getline(cin, namaBaru);

    daftarBarang[pilihan - 1] = namaBaru;

    // Tulis ulang ke file
    ofstream fileOut(FILE_NAME, ios::trunc); // ios::trunc untuk mengosongkan file sebelum ditulis ulang
    for (const auto& barang : daftarBarang) {
        fileOut << barang << "\n";
    }
    fileOut.close();
    cout << "Data barang berhasil diperbarui!\n";
}

// 4. DELETE: Menghapus data barang
void hapusBarang() {
    tampilkanGudang();
    ifstream fileIn(FILE_NAME);
    if (!fileIn.is_open()) return;

    vector<string> daftarBarang;
    string baris;
    while (getline(fileIn, baris)) {
        if (!baris.empty()) {
            daftarBarang.push_back(baris);
        }
    }
    fileIn.close();

    if (daftarBarang.empty()) return;

    int pilihan;
    cout << "Pilih nomor barang yang ingin dihapus: ";
    cin >> pilihan;

    if (pilihan < 1 || pilihan > static_cast<int>(daftarBarang.size())) {
        cout << "Nomor barang tidak valid!\n";
        return;
    }

    cout << "Barang \"" << daftarBarang[pilihan - 1] << "\" berhasil dihapus!\n";
    daftarBarang.erase(daftarBarang.begin() + (pilihan - 1));

    // Tulis ulang ke file
    ofstream fileOut(FILE_NAME, ios::trunc);
    for (const auto& barang : daftarBarang) {
        fileOut << barang << "\n";
    }
    fileOut.close();
}

// Fungsi untuk Simulasi Etalase (Exception Handling)
void simulasiEtalase(TokoElektronik& toko) {
    cout << "\n=== SIMULASI PENGAMBILAN BARANG DI ETALASE ===\n";
    
    // Skenario 1: Ambil indeks 1 (Harus sukses)
    cout << "[Skenario 1] Mengambil barang di rak indeks ke-1...\n";
    try {
        string barang = toko.ambilProduk(1);
        cout << "Hasil: Berhasil mengambil -> " << barang << "\n\n";
    }
    catch (const exception& e) {
        cout << "Hasil: " << e.what() << "\n\n";
    }

    // Skenario 2: Ambil indeks 5 (Harus gagal dan memicu pesan kustom)
    cout << "[Skenario 2] Mengambil barang di rak indeks ke-5...\n";
    try {
        string barang = toko.ambilProduk(5);
        cout << "Hasil: Berhasil mengambil -> " << barang << "\n\n";
    }
    catch (const exception& e) {
        cout << "Hasil: " << e.what() << "\n\n";
    }
}

// Fungsi Main Utama
int main() {
    TokoElektronik tokoGibran;
    int pilihanMenu;

    do {
        // Otomatis menampilkan isi gudang setiap kali menu utama terbuka (Sesuai ketentuan Read)
        tampilkanGudang();

        cout << "\n=========================================\n";
        cout << "     MANAJEMEN TOKO \"GIBRAN JAYA\"        \n";
        cout << "=========================================\n";
        cout << "1. Tambah Barang Gudang (Create)\n";
        cout << "2. Ubah Barang Gudang (Update)\n";
        cout << "3. Hapus Barang Gudang (Delete)\n";
        cout << "4. Jalankan Simulasi Etalase (Exception Test)\n";
        cout << "5. Keluar Program\n";
        cout << "Pilih opsi (1-5): ";
        cin >> pilihanMenu;

        switch (pilihanMenu) {
            case 1:
                tambahBarang();
                break;
            case 2:
                updateBarang();
                break;
            case 3:
                hapusBarang();
                break;
            case 4:
                simulasiEtalase(tokoGibran);
                break;
            case 5:
                cout << "Terima kasih telah menggunakan sistem manajemen Gibran Jaya!\n";
                break;
            default:
                cout << "Pilihan tidak valid! Silakan coba lagi.\n";
        }
        
        // Membantu menjeda layar sebelum menu di-looping kembali
        if (pilihanMenu != 5) {
            cout << "\nTekan Enter untuk kembali ke menu utama...";
            cin.ignore();
            cin.get();
        }

    } while (pilihanMenu != 5);

    return 0;
}