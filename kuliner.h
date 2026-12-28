#ifndef KULINER_H_INCLUDED
#define KULINER_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct Resep {
    string idResep;
    string namaResep;
    string kategori;
    int waktuMasak;
};

struct Bahan {
    string idBahan;
    string namaBahan;
    string takaran;
};

typedef struct ElmResep *adrResep;
typedef struct ElmBahan *adrBahan;

struct ElmBahan {
    Bahan info;
    adrBahan next;
};

struct ListBahan {
    adrBahan first;
};

struct ElmResep {
    Resep info;
    adrResep next;
    ListBahan child;
};

struct ListResep {
    adrResep first;
};

void createListResep(ListResep &L);
/* I.S. Sembarang
   F.S. Terbentuk list resep kosong (first = NULL) */

adrResep alokasiResep(Resep data);
/* I.S. Terdefinisi data resep
   F.S. Mengembalikan alamat elemen resep baru dengan list child kosong (child.first = NULL) */

void insertFirstResep(ListResep &L, adrResep P);
/* I.S. List resep L mungkin kosong, P terdefinisi
   F.S. P ditambahkan sebagai elemen pertama pada list resep L */

void deleteFirstResep(ListResep &L, adrResep &P);
/* I.S. List resep L tidak kosong
   F.S. Elemen pertama list L dihapus dan disimpan di P */

void deleteResepByID(ListResep &LR, string idResep);
/* I.S. List resep LR terdefinisi, idResep terdefinisi
   F.S. Resep dengan idResep beserta seluruh node bahan (child) di dalamnya terhapus */

adrResep findResep(ListResep L, string idResep);
/* I.S. List resep L terdefinisi, idResep terdefinisi
   F.S. Mengembalikan alamat elemen resep jika ditemukan, atau NULL jika tidak ditemukan */

void showAllResep(ListResep L);
/* I.S. List resep L terdefinisi
   F.S. Menampilkan seluruh data resep yang ada di dalam list L */

void createListBahan(ListBahan &L);
/* I.S. Sembarang
   F.S. Terbentuk list bahan kosong (first = NULL) */

adrBahan alokasiBahan(Bahan data);
/* I.S. Terdefinisi data bahan
   F.S. Mengembalikan alamat elemen bahan baru yang sudah teralokasi */

void insertLastBahan(ListBahan &L, adrBahan P);
/* I.S. List bahan L mungkin kosong, P terdefinisi
   F.S. P ditambahkan sebagai elemen terakhir pada list bahan L */

void deleteLastBahan(ListBahan &L, adrBahan &P);
/* I.S. List bahan L tidak kosong
   F.S. Elemen terakhir list L dihapus dan disimpan di P */

adrBahan findBahanInResep(adrResep P, string idBahan);
/* I.S. Pointer resep P terdefinisi, idBahan terdefinisi
   F.S. Mengembalikan alamat elemen bahan pada resep P jika ditemukan, atau NULL jika tidak */

void deleteBahanFromResep(adrResep P, string idBahan);
/* I.S. Pointer resep P terdefinisi, idBahan terdefinisi
   F.S. Node bahan dengan idBahan pada list child resep P terhapus jika ditemukan */

void addBahanToResep(ListResep &LR, string idResep, Bahan dataBahan);
/* I.S. List resep LR, idResep, dan dataBahan terdefinisi
   F.S. Bahan baru dialokasikan dan ditambahkan di akhir list child milik resep ber-ID idResep */

void showBahanDariResep(ListResep LR, string idResep);
/* I.S. List resep LR dan idResep terdefinisi
   F.S. Menampilkan daftar bahan beserta takaran yang dimiliki oleh resep tersebut */

void showResepByNamaBahan(ListResep LR, string namaBahan);
/* I.S. List resep LR dan namaBahan terdefinisi
   F.S. Menampilkan seluruh resep yang di dalam list child-nya terdapat namaBahan */

void showAllResepDanBahan(ListResep LR);
/* I.S. List resep LR terdefinisi
   F.S. Menampilkan seluruh resep beserta rincian bahan masing-masing */

int countBahanInResep(adrResep P);
/* I.S. Pointer resep P terdefinisi
   F.S. Mengembalikan jumlah jenis bahan yang ada di dalam list child resep P */

void showResepTerumit(ListResep LR);
/* I.S. List resep LR terdefinisi
   F.S. Menampilkan resep dengan jumlah bahan terbanyak */

void updateResep(ListResep &LR, string idResep, string namaBaru, string kategoriBaru, int waktuBaru);
/* I.S. List resep LR, idResep, namaBaru, kategoriBaru, dan waktuBaru terdefinisi
   F.S. Data resep (nama, kategori, waktuMasak) dengan idResep diperbarui jika ditemukan */

void updateBahanInResep(ListResep &LR, string idResep, string idBahan, string namaBahanBaru, string takaranBaru);
/* I.S. List resep LR, idResep, idBahan, namaBahanBaru, dan takaranBaru terdefinisi
   F.S. Data bahan (namaBahan, takaran) pada resep idResep diperbarui jika ditemukan */

void showResepByKategori(ListResep LR, string kategori);
/* I.S. List resep LR dan kategori terdefinisi
   F.S. Menampilkan seluruh resep yang memiliki kategori sesuai input */

string generateIDResep(ListResep L);
/* I.S. List resep L terdefinisi
   F.S. Mengembalikan ID resep baru otomatis dengan format R01, R02, dst. */

string generateIDBahan(adrResep P);
/* I.S. Pointer resep P terdefinisi
   F.S. Mengembalikan ID bahan baru otomatis untuk resep P dengan format B01, B02, dst. */


#endif
