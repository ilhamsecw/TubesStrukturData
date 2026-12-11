#ifndef PESERTA_H_INCLUDED
#define PESERTA_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infotypePeserta {
    string idPeserta;
    string nama;
    string instansi;
};

typedef struct elmPeserta *adrPeserta;

struct elmPeserta {
    infotypePeserta info;
    adrPeserta next;
    adrPeserta prev;
};

struct ListPeserta {
    adrPeserta first;
    adrPeserta last;
};

void createListPeserta(ListPeserta &L);
adrPeserta alokasiPeserta(infotypePeserta x);
void insertFirstPeserta(ListPeserta &L, adrPeserta P);
adrPeserta findPeserta(ListPeserta L, string idPeserta);
void deletePesertaNode(ListPeserta &L, adrPeserta P);
void showAllPeserta(ListPeserta L);

#endif // PESERTA_H_INCLUDED
