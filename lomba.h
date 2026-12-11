#ifndef LOMBA_H_INCLUDED
#define LOMBA_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infotypeLomba {
    string kodeLomba;
    string namaLomba;
    string kategori;
};

typedef struct elmLomba *adrLomba;

struct elmLomba {
    infotypeLomba info;
    adrLomba next;
};

struct ListLomba {
    adrLomba first;
};

void createListLomba(ListLomba &L);
adrLomba alokasiLomba(infotypeLomba x);
void insertLastLomba(ListLomba &L, adrLomba P);
adrLomba findLomba(ListLomba L, string kodeLomba);
void deleteLombaNode(ListLomba &L, adrLomba P);
void showAllLomba(ListLomba L);

#endif // LOMBA_H_INCLUDED
