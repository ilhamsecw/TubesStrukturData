#ifndef RELASI_H_INCLUDED
#define RELASI_H_INCLUDED

#include "peserta.h"
#include "lomba.h"

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrPeserta parent;
    adrLomba child;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);
adrRelasi alokasiRelasi(adrPeserta P, adrLomba C);
void insertAfterFirstRelasi(ListRelasi &L, adrRelasi R);
adrRelasi findRelasi(ListRelasi L, adrPeserta P, adrLomba C);

// Fungsionalitas c, d, e, f, g, h, i
void tambahRelasi(ListRelasi &LR, ListPeserta LP, ListLomba LL, string idPeserta, string kodeLomba);
void hapusPesertaBesertaRelasi(ListRelasi &LR, ListPeserta &LP, string idPeserta);
void hapusLombaBesertaRelasi(ListRelasi &LR, ListLomba &LL, string kodeLomba);
void showAllPesertaDanLomba(ListPeserta LP, ListRelasi LR);
void showPesertaPadaLomba(ListLomba LL, ListRelasi LR, string kodeLomba);
void showLombaPadaPeserta(ListPeserta LP, ListRelasi LR, string idPeserta);
void showStatistikKejuaraan(ListPeserta LP, ListLomba LL, ListRelasi LR);

#endif // RELASI_H_INCLUDED
