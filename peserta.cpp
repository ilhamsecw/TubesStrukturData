#include "peserta.h"

void createListPeserta(ListPeserta &L) {
    L.first = NULL;
    L.last = NULL;
}

adrPeserta alokasiPeserta(infotypePeserta x) {
    adrPeserta P = new elmPeserta;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

// Menggunakan Insert First sesuai ketentuan
void insertFirstPeserta(ListPeserta &L, adrPeserta P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

adrPeserta findPeserta(ListPeserta L, string idPeserta) {
    adrPeserta P = L.first;
    while (P != NULL) {
        if (P->info.idPeserta == idPeserta) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void deletePesertaNode(ListPeserta &L, adrPeserta P) {
    if (P == NULL) return;

    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    delete P;
}

void showAllPeserta(ListPeserta L) {
    adrPeserta P = L.first;
    if (P == NULL) {
        cout << "  [Data Peserta Kosong]" << endl;
        return;
    }
    while (P != NULL) {
        cout << "  - ID: " << P->info.idPeserta
             << " | Nama: " << P->info.nama
             << " | Instansi: " << P->info.instansi << endl;
        P = P->next;
    }
}
