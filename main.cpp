#include <iostream>
#include <limits>
#include <cstdlib>
#include "kuliner.h"

using namespace std;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    cout << "\nTekan Enter untuk kembali ke menu utama...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void pauseSimple() {
    cout << "\nTekan Enter untuk kembali ke menu utama...";
    cin.get();
}

int inputInt(string prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        } else {
            cout << "Input tidak valid" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

void seedDummyData(ListResep &LR) {
    Resep r1, r2, r3;
    Bahan b1, b2, b3, b4, b5, b6, b7, b8;

    r1.idResep = "R01"; r1.namaResep = "Nasi_Goreng_Kampung"; r1.kategori = "Makanan_Utama"; r1.waktuMasak = 15;
    r2.idResep = "R02"; r2.namaResep = "Ayam_Goreng_Lengkuas"; r2.kategori = "Lauk_Pauk"; r2.waktuMasak = 45;
    r3.idResep = "R03"; r3.namaResep = "Telur_Dadar_Padang"; r3.kategori = "Lauk_Pauk"; r3.waktuMasak = 20;

    insertFirstResep(LR, alokasiResep(r1));
    insertFirstResep(LR, alokasiResep(r2));
    insertFirstResep(LR, alokasiResep(r3));

    /* Bahan untuk R01 (Nasi Goreng Kampung) */
    b1.idBahan = "B01"; b1.namaBahan = "Nasi_Putih"; b1.takaran = "1_piring";
    b2.idBahan = "B02"; b2.namaBahan = "Telur_Ayam"; b2.takaran = "1_butir";
    b3.idBahan = "B03"; b3.namaBahan = "Bawang_Merah"; b3.takaran = "4_siung";
    b4.idBahan = "B04"; b4.namaBahan = "Bawang_Putih"; b4.takaran = "2_siung";
    addBahanToResep(LR, "R01", b1);
    addBahanToResep(LR, "R01", b2);
    addBahanToResep(LR, "R01", b3);
    addBahanToResep(LR, "R01", b4);

    /* Bahan untuk R02 (Ayam Goreng Lengkuas) */
    b5.idBahan = "B01"; b5.namaBahan = "Daging_Ayam"; b5.takaran = "500_gram";
    b6.idBahan = "B02"; b6.namaBahan = "Bawang_Putih"; b6.takaran = "5_siung";
    addBahanToResep(LR, "R02", b5);
    addBahanToResep(LR, "R02", b6);

    /* Bahan untuk R03 (Telur Dadar Padang) */
    b7.idBahan = "B01"; b7.namaBahan = "Telur_Ayam"; b7.takaran = "3_butir";
    b8.idBahan = "B02"; b8.namaBahan = "Bawang_Merah"; b8.takaran = "5_siung";
    addBahanToResep(LR, "R03", b7);
    addBahanToResep(LR, "R03", b8);
}

int main() {
    ListResep LR;
    int pilihan;
    Resep tempResep;
    Bahan tempBahan;
    string idR, idB, namaB, kategori;
    adrResep pR;

    createListResep(LR);
    seedDummyData(LR);

    pilihan = -1;
    while (pilihan != 0) {
        clearScreen();
        cout << "=== SISTEM MANAJEMEN RESEP KULINER & BAHAN ===" << endl;
        cout << "1. Tambah Resep Baru (Insert First Parent)" << endl;
        cout << "2. Tambah Bahan ke Resep (Insert Last Child)" << endl;
        cout << "3. Tampilkan Semua Resep" << endl;
        cout << "4. Tampilkan Katalog Lengkap (Resep + Bahan)" << endl;
        cout << "5. Cari Bahan dari Sebuah Resep" << endl;
        cout << "6. Cari Resep Berdasarkan Nama Bahan" << endl;
        cout << "7. Hapus Satu Bahan dari Resep" << endl;
        cout << "8. Hapus Resep (beserta semua bahannya)" << endl;
        cout << "9. Cek Resep dengan Bahan Terbanyak" << endl;
        cout << "10. Update Data Resep" << endl;
        cout << "11. Update Data Bahan dalam Resep" << endl;
        cout << "12. Cari Resep Berdasarkan Kategori" << endl;
        cout << "0. Keluar" << endl;
        pilihan = inputInt("Pilih menu: ");

        if (pilihan != 0) { // clear menu utama
            clearScreen();
        }

        switch (pilihan) {
            case 1:
                cout << "=== TAMBAH RESEP BARU ===" << endl;
                tempResep.idResep = generateIDResep(LR);
                cout << "ID Resep (otomatis): " << tempResep.idResep << endl;
                cout << "Nama Resep (gunakan _ untuk spasi): ";
                cin >> tempResep.namaResep;
                cout << "Kategori (gunakan _ untuk spasi): ";
                cin >> tempResep.kategori;
                tempResep.waktuMasak = inputInt("Waktu Masak (menit): ");

                insertFirstResep(LR, alokasiResep(tempResep));
                cout << "Resep berhasil ditambahkan dengan ID " << tempResep.idResep << "." << endl;
                pauseSimple();
                break;

            case 2:
                cout << "=== TAMBAH BAHAN KE RESEP ===" << endl;
                showAllResep(LR);
                cout << "Masukkan ID Resep tujuan: ";
                cin >> idR;
                pR = findResep(LR, idR);
                if (pR != nullptr) {
                    tempBahan.idBahan = generateIDBahan(pR);
                    cout << "ID Bahan (otomatis): " << tempBahan.idBahan << endl;
                    cout << "Nama Bahan (gunakan _ untuk spasi): ";
                    cin >> tempBahan.namaBahan;
                    cout << "Takaran (misal: 200_gram): ";
                    cin >> tempBahan.takaran;
                    addBahanToResep(LR, idR, tempBahan);
                } else {
                    cout << "ID Resep tidak ditemukan." << endl;
                }
                pauseScreen();
                break;

            case 3:
                showAllResep(LR);
                pauseSimple();
                break;

            case 4:
                showAllResepDanBahan(LR);
                pauseSimple();
                break;

            case 5:
                cout << "=== CARI BAHAN DARI SEBUAH RESEP ===" << endl;
                showAllResep(LR);
                cout << "Masukkan ID Resep: ";
                cin >> idR;
                cout << endl;
                showBahanDariResep(LR, idR);
                pauseScreen();
                break;

            case 6:
                cout << "=== CARI RESEP BERDASARKAN NAMA BAHAN ===" << endl;
                cout << "Masukkan Nama Bahan (contoh: Bawang_Putih): ";
                cin >> namaB;
                cout << endl;
                showResepByNamaBahan(LR, namaB);
                pauseScreen();
                break;

            case 7:
                cout << "=== HAPUS SATU BAHAN DARI RESEP ===" << endl;
                showAllResep(LR);
                cout << "Masukkan ID Resep: ";
                cin >> idR;
                cout << endl;
                pR = findResep(LR, idR);
                if (pR != nullptr) {
                    showBahanDariResep(LR, idR);
                    cout << "Masukkan ID Bahan yang akan dihapus: ";
                    cin >> idB;
                    deleteBahanFromResep(pR, idB);
                    cout << endl;
                    showBahanDariResep(LR, idR);
                } else {
                    cout << "ID Resep tidak ditemukan." << endl;
                }
                pauseScreen();
                break;

            case 8:
                cout << "=== HAPUS RESEP ===" << endl;
                showAllResep(LR);
                cout << "Masukkan ID Resep yang akan dihapus: ";
                cin >> idR;
                deleteResepByID(LR, idR);
                pauseScreen();
                break;

            case 9:
                cout << "=== RESEP DENGAN BAHAN TERBANYAK ===" << endl;
                showResepTerumit(LR);
                pauseSimple();
                break;

            case 10:
                cout << "=== UPDATE DATA RESEP ===" << endl;
                showAllResep(LR);
                cout << "Masukkan ID Resep yang akan diupdate: ";
                cin >> idR;
                if (findResep(LR, idR) != nullptr) {
                    cout << "Nama Resep Baru: ";
                    cin >> tempResep.namaResep;
                    cout << "Kategori Baru: ";
                    cin >> tempResep.kategori;
                    tempResep.waktuMasak = inputInt("Waktu Masak Baru (menit): ");
                    updateResep(LR, idR, tempResep.namaResep, tempResep.kategori, tempResep.waktuMasak);
                    pauseSimple();
                } else {
                    cout << "ID Resep tidak ditemukan." << endl;
                    pauseScreen();
                }
                break;

            case 11:
                cout << "=== UPDATE DATA BAHAN DALAM RESEP ===" << endl;
                showAllResep(LR);
                cout << "Masukkan ID Resep: ";
                cin >> idR;
                pR = findResep(LR, idR);
                if (pR != nullptr) {
                    cout << endl;
                    showBahanDariResep(LR, idR);
                    cout << "Masukkan ID Bahan yang akan diupdate: ";
                    cin >> idB;
                    if (findBahanInResep(pR, idB) != nullptr) {
                        cout << "Nama Bahan Baru: ";
                        cin >> tempBahan.namaBahan;
                        cout << "Takaran Baru: ";
                        cin >> tempBahan.takaran;
                        updateBahanInResep(LR, idR, idB, tempBahan.namaBahan, tempBahan.takaran);
                    } else {
                        cout << "ID Bahan tidak ditemukan di resep ini." << endl;
                    }
                } else {
                    cout << "ID Resep tidak ditemukan." << endl;
                }
                pauseScreen();
                break;

            case 12:
                cout << "=== CARI RESEP BERDASARKAN KATEGORI ===" << endl;
                cout << "Masukkan Kategori (contoh: Lauk_Pauk): ";
                cin >> kategori;
                cout << endl;
                showResepByKategori(LR, kategori);
                pauseScreen();
                break;

            case 0:
                cout << "Program selesai." << endl;
                break;

            default:
                cout << "Pilihan tidak valid." << endl;
                pauseSimple();
                break;
        }
    }

    return 0;
}
