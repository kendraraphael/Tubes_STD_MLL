#include "kuliner.h"

void createListResep(ListResep &L) {
    L.first = nullptr;
}

adrResep alokasiResep(Resep data) {
    adrResep P;
    P = new ElmResep;
    P->info = data;
    P->next = nullptr;
    createListBahan(P->child);
    return P;
}

void insertFirstResep(ListResep &L, adrResep P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        P->next = L.first;
        L.first = P;
    }
}

void deleteFirstResep(ListResep &L, adrResep &P) {
    if (L.first != nullptr) {
        P = L.first;
        L.first = P->next;
        P->next = nullptr;
    } else {
        P = nullptr;
    }
}

adrResep findResep(ListResep L, string idResep) {
    adrResep P;
    adrResep found;
    bool ketemu;

    P = L.first;
    found = nullptr;
    ketemu = false;

    while (P != nullptr && !ketemu) {
        if (P->info.idResep == idResep) {
            found = P;
            ketemu = true;
        } else {
            P = P->next;
        }
    }
    return found;
}

void deleteResepByID(ListResep &LR, string idResep) {
    adrResep target;
    adrResep prev;
    adrResep curr;
    adrBahan bHapus;
    bool ketemu;

    target = findResep(LR, idResep);
    if (target == nullptr) {
        cout << "Resep dengan ID " << idResep << " tidak ditemukan." << endl;
    } else {
        while (target->child.first != nullptr) {
            deleteLastBahan(target->child, bHapus);
            bHapus = nullptr;
        }

        if (LR.first == target) {
            deleteFirstResep(LR, curr);
            curr = nullptr;
        } else {
            prev = LR.first;
            ketemu = false;
            while (prev->next != nullptr && !ketemu) {
                if (prev->next == target) {
                    ketemu = true;
                } else {
                    prev = prev->next;
                }
            }
            if (ketemu) {
                prev->next = target->next;
                target = nullptr;
            }
        }
        cout << endl << "Resep beserta seluruh bahannya berhasil dihapus." << endl;
    }
}

void showAllResep(ListResep L) {
    adrResep P;
    P = L.first;
    if (P == nullptr) {
        cout << "Daftar resep masih kosong." << endl;
    } else {
        cout << "=== DAFTAR RESEP KULINER ===" << endl;
        while (P != nullptr) {
            cout << "[" << P->info.idResep << "] " << P->info.namaResep
                 << " | Kategori: " << P->info.kategori
                 << " | Waktu: " << P->info.waktuMasak << " menit" << endl;
            P = P->next;
        }
    }
}

void createListBahan(ListBahan &L) {
    L.first = nullptr;
}

adrBahan alokasiBahan(Bahan data) {
    adrBahan P;
    P = new ElmBahan;
    P->info = data;
    P->next = nullptr;
    return P;
}

void insertLastBahan(ListBahan &L, adrBahan P) {
    adrBahan Q;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteLastBahan(ListBahan &L, adrBahan &P) {
    adrBahan Q;
    if (L.first == nullptr) {
        P = nullptr;
    } else if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
    } else {
        Q = L.first;
        while (Q->next->next != nullptr) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = nullptr;
    }
}

adrBahan findBahanInResep(adrResep P, string idBahan) {
    adrBahan B;
    adrBahan found;
    bool ketemu;

    found = nullptr;
    if (P != nullptr) {
        B = P->child.first;
        ketemu = false;
        while (B != nullptr && !ketemu) {
            if (B->info.idBahan == idBahan) {
                found = B;
                ketemu = true;
            } else {
                B = B->next;
            }
        }
    }
    return found;
}

void deleteBahanFromResep(adrResep P, string idBahan) {
    adrBahan curr;
    adrBahan prev;
    bool ketemu;

    if (P == nullptr) {
        cout << "Resep tidak ditemukan." << endl;
    } else {
        curr = P->child.first;
        prev = nullptr;
        ketemu = false;

        while (curr != nullptr && !ketemu) {
            if (curr->info.idBahan == idBahan) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            if (prev == nullptr) {
                P->child.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr = nullptr;
            cout << endl << "Bahan berhasil dihapus dari resep." << endl;
        } else {
            cout << "Bahan dengan ID " << idBahan << " tidak ada di resep ini." << endl;
        }
    }
}

void addBahanToResep(ListResep &LR, string idResep, Bahan dataBahan) {
    adrResep P;
    adrBahan B;

    P = findResep(LR, idResep);
    if (P == nullptr) {
        cout << "Resep dengan ID " << idResep << " tidak ditemukan." << endl;
    } else {
        if (findBahanInResep(P, dataBahan.idBahan) == nullptr) {
            B = alokasiBahan(dataBahan);
            insertLastBahan(P->child, B);
            cout << "Bahan berhasil ditambahkan ke resep " << P->info.namaResep << "." << endl;
        } else {
            cout << "ID Bahan sudah terdaftar di dalam resep ini!" << endl;
        }
    }
}

void showBahanDariResep(ListResep LR, string idResep) {
    adrResep P;
    adrBahan B;

    P = findResep(LR, idResep);
    if (P == nullptr) {
        cout << "Resep tidak ditemukan." << endl;
    } else {
        cout << "Resep: " << P->info.namaResep << " (" << P->info.kategori << ")" << endl;
        cout << "Komposisi Bahan:" << endl;
        B = P->child.first;
        if (B == nullptr) {
            cout << " (Belum ada bahan pada resep ini)" << endl;
        } else {
            while (B != nullptr) {
                cout << " - [" << B->info.idBahan << "] " << B->info.namaBahan
                     << " : " << B->info.takaran << endl;
                B = B->next;
            }
        }
    }
}

void showResepByNamaBahan(ListResep LR, string namaBahan) {
    adrResep P;
    adrBahan B;
    bool ketemuDiResep;
    bool adaHasil;

    P = LR.first;
    adaHasil = false;
    cout << "Resep yang menggunakan bahan " << namaBahan << ":" << endl;

    while (P != nullptr) {
        B = P->child.first;
        ketemuDiResep = false;
        while (B != nullptr && !ketemuDiResep) {
            if (B->info.namaBahan == namaBahan) {
                cout << " - [" << P->info.idResep << "] " << P->info.namaResep
                     << " (Takaran: " << B->info.takaran << ")" << endl;
                ketemuDiResep = true;
                adaHasil = true;
            } else {
                B = B->next;
            }
        }
        P = P->next;
    }

    if (!adaHasil) {
        cout << " (Tidak ada resep yang menggunakan bahan tersebut)" << endl;
    }
}

void showAllResepDanBahan(ListResep LR) {
    adrResep P;
    adrBahan B;

    P = LR.first;
    if (P == nullptr) {
        cout << "Data resep kosong." << endl;
    } else {
        cout << "==========================================" << endl;
        cout << "   KATALOG LENGKAP RESEP & BAHAN MASAKAN  " << endl;
        cout << "==========================================" << endl;
        while (P != nullptr) {
            cout << "[" << P->info.idResep << "] " << P->info.namaResep
                 << " (" << P->info.waktuMasak << " menit)" << endl;
            B = P->child.first;
            if (B == nullptr) {
                cout << "   * (Belum ada bahan)" << endl;
            } else {
                while (B != nullptr) {
                    cout << "   * [" << B->info.idBahan << "] " << B->info.namaBahan
                         << " (" << B->info.takaran << ")" << endl;
                    B = B->next;
                }
            }
            cout << "------------------------------------------" << endl;
            P = P->next;
        }
    }
}

int countBahanInResep(adrResep P) {
    adrBahan B;
    int jumlah;

    jumlah = 0;
    if (P != nullptr) {
        B = P->child.first;
        while (B != nullptr) {
            jumlah = jumlah + 1;
            B = B->next;
        }
    }
    return jumlah;
}

void showResepTerumit(ListResep LR) {
    adrResep P;
    adrResep maxResep;
    int maxBahan;
    int hitung;

    P = LR.first;
    if (P == nullptr) {
        cout << "Tidak ada data resep." << endl;
    } else {
        maxResep = P;
        maxBahan = countBahanInResep(P);
        P = P->next;

        while (P != nullptr) {
            hitung = countBahanInResep(P);
            if (hitung > maxBahan) {
                maxBahan = hitung;
                maxResep = P;
            }
            P = P->next;
        }
        cout << "Resep dengan bahan terbanyak: " << maxResep->info.namaResep
             << " (" << maxBahan << " jenis bahan)." << endl;
    }
}

void updateResep(ListResep &LR, string idResep, string namaBaru, string kategoriBaru, int waktuBaru) {
    adrResep P;

    P = findResep(LR, idResep);
    if (P == nullptr) {
        cout << "Resep dengan ID " << idResep << " tidak ditemukan." << endl;
    } else {
        P->info.namaResep = namaBaru;
        P->info.kategori = kategoriBaru;
        P->info.waktuMasak = waktuBaru;
        cout << "Data resep berhasil diperbarui." << endl;
    }
}

void updateBahanInResep(ListResep &LR, string idResep, string idBahan, string namaBahanBaru, string takaranBaru) {
    adrResep P;
    adrBahan B;

    P = findResep(LR, idResep);
    if (P == nullptr) {
        cout << "Resep dengan ID " << idResep << " tidak ditemukan." << endl;
    } else {
        B = findBahanInResep(P, idBahan);
        if (B == nullptr) {
            cout << "Bahan dengan ID " << idBahan << " tidak ditemukan di resep ini." << endl;
        } else {
            B->info.namaBahan = namaBahanBaru;
            B->info.takaran = takaranBaru;
            cout << "Data bahan berhasil diperbarui." << endl;
        }
    }
}

void showResepByKategori(ListResep LR, string kategori) {
    adrResep P;
    bool adaHasil;

    P = LR.first;
    adaHasil = false;
    cout << "=== DAFTAR RESEP KATEGORI: " << kategori << " ===" << endl;

    while (P != nullptr) {
        if (P->info.kategori == kategori) {
            cout << "[" << P->info.idResep << "] " << P->info.namaResep
                 << " | Waktu: " << P->info.waktuMasak << " menit" << endl;
            adaHasil = true;
        }
        P = P->next;
    }

    if (!adaHasil) {
        cout << " (Tidak ada resep pada kategori tersebut)" << endl;
    }
}

string generateIDResep(ListResep L) {
    adrResep P;
    int maxNum = 0;
    int num;

    P = L.first;
    while (P != nullptr) {
        if (P->info.idResep.length() > 1 && P->info.idResep[0] == 'R') {
            num = stoi(P->info.idResep.substr(1));
            if (num > maxNum) {
                maxNum = num;
            }
        }
        P = P->next;
    }

    int nextNum = maxNum + 1;
    if (nextNum < 10) {
        return "R0" + to_string(nextNum);
    }
    return "R" + to_string(nextNum);
}

string generateIDBahan(adrResep P) {
    adrBahan B;
    int maxNum = 0;
    int num;

    if (P != nullptr) {
        B = P->child.first;
        while (B != nullptr) {
            if (B->info.idBahan.length() > 1 && B->info.idBahan[0] == 'B') {
                num = stoi(B->info.idBahan.substr(1));
                if (num > maxNum) {
                    maxNum = num;
                }
            }
            B = B->next;
        }
    }

    int nextNum = maxNum + 1;
    if (nextNum < 10) {
        return "B0" + to_string(nextNum);
    }
    return "B" + to_string(nextNum);
}

