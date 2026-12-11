#include "relasi.h"

void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

adrRelasi alokasiRelasi(adrPeserta P, adrLomba C) {
    adrRelasi R = new elmRelasi;
    R->parent = P;
    R->child = C;
    R->next = NULL;
    return R;
}

// Menggunakan Insert After (setelah elemen pertama) sebagai variasi ke-3
void insertAfterFirstRelasi(ListRelasi &L, adrRelasi R) {
    if (L.first == NULL) {
        L.first = R;
    } else {
        R->next = L.first->next;
        L.first->next = R;
    }
}

adrRelasi findRelasi(ListRelasi L, adrPeserta P, adrLomba C) {
    adrRelasi R = L.first;
    while (R != NULL) {
        if (R->parent == P && R->child == C) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// Fungsionalitas c: Penentuan relasi peserta dan kejuaraan
void tambahRelasi(ListRelasi &LR, ListPeserta LP, ListLomba LL, string idPeserta, string kodeLomba) {
    adrPeserta P = findPeserta(LP, idPeserta);
    adrLomba C = findLomba(LL, kodeLomba);

    if (P == NULL) {
        cout << "  [Gagal] ID Peserta '" << idPeserta << "' tidak ditemukan." << endl;
        return;
    }
    if (C == NULL) {
        cout << "  [Gagal] Kode Lomba '" << kodeLomba << "' tidak ditemukan." << endl;
        return;
    }
    if (findRelasi(LR, P, C) != NULL) {
        cout << "  [Gagal] Peserta sudah terdaftar pada lomba tersebut." << endl;
        return;
    }

    adrRelasi R = alokasiRelasi(P, C);
    insertAfterFirstRelasi(LR, R);
    cout << "  [Berhasil] Peserta " << P->info.nama << " didaftarkan ke lomba " << C->info.namaLomba << "." << endl;
}

// Helper internal untuk menghapus node relasi
void deleteRelasiNode(ListRelasi &LR, adrRelasi R) {
    if (R == NULL || LR.first == NULL) return;
    if (R == LR.first) {
        LR.first = R->next;
    } else {
        adrRelasi prev = LR.first;
        while (prev != NULL && prev->next != R) {
            prev = prev->next;
        }
        if (prev != NULL) {
            prev->next = R->next;
        }
    }
    delete R;
}

// Fungsionalitas d: Menghapus data peserta (beserta seluruh relasinya)
void hapusPesertaBesertaRelasi(ListRelasi &LR, ListPeserta &LP, string idPeserta) {
    adrPeserta P = findPeserta(LP, idPeserta);
    if (P == NULL) {
        cout << "  [Gagal] Peserta dengan ID '" << idPeserta << "' tidak ditemukan." << endl;
        return;
    }

    // Hapus semua relasi yang menunjuk ke peserta P
    adrRelasi R = LR.first;
    while (R != NULL) {
        adrRelasi nextR = R->next;
        if (R->parent == P) {
            deleteRelasiNode(LR, R);
        }
        R = nextR;
    }

    cout << "  [Berhasil] Data peserta '" << P->info.nama << "' beserta relasinya telah dihapus." << endl;
    deletePesertaNode(LP, P);
}

// Fungsionalitas e: Menghapus data kejuaraan/perlombaan (beserta seluruh relasinya)
void hapusLombaBesertaRelasi(ListRelasi &LR, ListLomba &LL, string kodeLomba) {
    adrLomba C = findLomba(LL, kodeLomba);
    if (C == NULL) {
        cout << "  [Gagal] Lomba dengan Kode '" << kodeLomba << "' tidak ditemukan." << endl;
        return;
    }

    // Hapus semua relasi yang menunjuk ke lomba C
    adrRelasi R = LR.first;
    while (R != NULL) {
        adrRelasi nextR = R->next;
        if (R->child == C) {
            deleteRelasiNode(LR, R);
        }
        R = nextR;
    }

    cout << "  [Berhasil] Data lomba '" << C->info.namaLomba << "' beserta relasinya telah dihapus." << endl;
    deleteLombaNode(LL, C);
}

// Fungsionalitas f: Menampilkan keseluruhan peserta dan data kejuaraan yang diikutinya
void showAllPesertaDanLomba(ListPeserta LP, ListRelasi LR) {
    adrPeserta P = LP.first;
    if (P == NULL) {
        cout << "  [Data Peserta Kosong]" << endl;
        return;
    }

    while (P != NULL) {
        cout << "Peserta : [" << P->info.idPeserta << "] " << P->info.nama
             << " (" << P->info.instansi << ")" << endl;
        cout << "  Kejuaraan yang diikuti:" << endl;

        adrRelasi R = LR.first;
        bool ada = false;
        while (R != NULL) {
            if (R->parent == P) {
                cout << "    -> [" << R->child->info.kodeLomba << "] "
                     << R->child->info.namaLomba << " (" << R->child->info.kategori << ")" << endl;
                ada = true;
            }
            R = R->next;
        }
        if (!ada) {
            cout << "    -> (Belum mengikuti kejuaraan apapun)" << endl;
        }
        cout << "------------------------------------------------------" << endl;
        P = P->next;
    }
}

// Fungsionalitas g: Menampilkan data orang yang mengikuti kejuaraan tertentu
void showPesertaPadaLomba(ListLomba LL, ListRelasi LR, string kodeLomba) {
    adrLomba C = findLomba(LL, kodeLomba);
    if (C == NULL) {
        cout << "  [Gagal] Kode lomba tidak ditemukan." << endl;
        return;
    }

    cout << "Daftar Peserta pada Kejuaraan: " << C->info.namaLomba << " (" << C->info.kodeLomba << ")" << endl;
    adrRelasi R = LR.first;
    int count = 0;
    while (R != NULL) {
        if (R->child == C) {
            count++;
            cout << "  " << count << ". [" << R->parent->info.idPeserta << "] "
                 << R->parent->info.nama << " - " << R->parent->info.instansi << endl;
        }
        R = R->next;
    }
    if (count == 0) {
        cout << "  (Belum ada peserta yang mendaftar pada kejuaraan ini)" << endl;
    }
}

// Fungsionalitas h: Menampilkan data kejuaraan yang diikuti oleh seseorang
void showLombaPadaPeserta(ListPeserta LP, ListRelasi LR, string idPeserta) {
    adrPeserta P = findPeserta(LP, idPeserta);
    if (P == NULL) {
        cout << "  [Gagal] ID peserta tidak ditemukan." << endl;
        return;
    }

    cout << "Daftar Kejuaraan yang Diikuti oleh: " << P->info.nama << " (" << P->info.idPeserta << ")" << endl;
    adrRelasi R = LR.first;
    int count = 0;
    while (R != NULL) {
        if (R->parent == P) {
            count++;
            cout << "  " << count << ". [" << R->child->info.kodeLomba << "] "
                 << R->child->info.namaLomba << " (" << R->child->info.kategori << ")" << endl;
        }
        R = R->next;
    }
    if (count == 0) {
        cout << "  (Peserta ini belum mengikuti kejuaraan apapun)" << endl;
    }
}

// Fungsionalitas i: Menampilkan kejuaraan paling banyak diminati & orang yang mengikuti kejuaraan paling sedikit
void showStatistikKejuaraan(ListPeserta LP, ListLomba LL, ListRelasi LR) {
    // 1. Cari kejuaraan paling banyak diminati
    if (LL.first == NULL) {
        cout << "  [Data Kejuaraan Kosong]" << endl;
    } else {
        adrLomba C = LL.first;
        adrLomba maxLomba = NULL;
        int maxPeminat = -1;

        while (C != NULL) {
            int hitung = 0;
            adrRelasi R = LR.first;
            while (R != NULL) {
                if (R->child == C) hitung++;
                R = R->next;
            }
            if (hitung > maxPeminat) {
                maxPeminat = hitung;
                maxLomba = C;
            }
            C = C->next;
        }

        cout << "1. Kejuaraan Paling Banyak Diminati:" << endl;
        if (maxLomba != NULL) {
            cout << "   -> [" << maxLomba->info.kodeLomba << "] " << maxLomba->info.namaLomba
                 << " (Jumlah Peserta: " << maxPeminat << ")" << endl;
        }
    }

    // 2. Cari orang yang mengikuti kejuaraan paling sedikit
    if (LP.first == NULL) {
        cout << "  [Data Peserta Kosong]" << endl;
    } else {
        adrPeserta P = LP.first;
        adrPeserta minPeserta = NULL;
        int minLomba = 999999;

        while (P != NULL) {
            int hitung = 0;
            adrRelasi R = LR.first;
            while (R != NULL) {
                if (R->parent == P) hitung++;
                R = R->next;
            }
            if (hitung < minLomba) {
                minLomba = hitung;
                minPeserta = P;
            }
            P = P->next;
        }

        cout << "2. Peserta dengan Kejuaraan Paling Sedikit:" << endl;
        if (minPeserta != NULL) {
            cout << "   -> [" << minPeserta->info.idPeserta << "] " << minPeserta->info.nama
                 << " (Jumlah Kejuaraan Diikuti: " << minLomba << ")" << endl;
        }
    }
}
