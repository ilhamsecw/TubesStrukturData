#include "lomba.h"

void createListLomba(ListLomba &L) {
    L.first = NULL;
}

adrLomba alokasiLomba(infotypeLomba x) {
    adrLomba P = new elmLomba;
    P->info = x;
    P->next = NULL;
    return P;
}

// Menggunakan Insert Last sesuai ketentuan
void insertLastLomba(ListLomba &L, adrLomba P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrLomba Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrLomba findLomba(ListLomba L, string kodeLomba) {
    adrLomba P = L.first;
    while (P != NULL) {
        if (P->info.kodeLomba == kodeLomba) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void deleteLombaNode(ListLomba &L, adrLomba P) {
    if (P == NULL || L.first == NULL) return;

    if (P == L.first) {
        L.first = P->next;
    } else {
        adrLomba prev = L.first;
        while (prev != NULL && prev->next != P) {
            prev = prev->next;
        }
        if (prev != NULL) {
            prev->next = P->next;
        }
    }
    delete P;
}

void showAllLomba(ListLomba L) {
    adrLomba P = L.first;
    if (P == NULL) {
        cout << "  [Data Kejuaraan/Lomba Kosong]" << endl;
        return;
    }
    while (P != NULL) {
        cout << "  - Kode: " << P->info.kodeLomba
             << " | Nama Lomba: " << P->info.namaLomba
             << " | Kategori: " << P->info.kategori << endl;
        P = P->next;
    }
}
