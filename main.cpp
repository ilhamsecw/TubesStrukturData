#include <iostream>
#include "peserta.h"
#include "lomba.h"
#include "relasi.h"

using namespace std;

// Prosedur opsional untuk mengisi data awal (dummy) agar mudah diuji saat demo
void seedDataAwal(ListPeserta &LP, ListLomba &LL, ListRelasi &LR) {
    insertFirstPeserta(LP, alokasiPeserta({"P01", "Andi Pratama", "Telkom University"}));
    insertFirstPeserta(LP, alokasiPeserta({"P02", "Siti Rahma", "ITS Surabaya"}));
    insertFirstPeserta(LP, alokasiPeserta({"P03", "Budi Santoso", "ITB Bandung"}));

    insertLastLomba(LL, alokasiLomba({"L01", "Competitive Programming", "Informatika"}));
    insertLastLomba(LL, alokasiLomba({"L02", "UI/UX Design Challenge", "Desain"}));
    insertLastLomba(LL, alokasiLomba({"L03", "Data Mining Hackathon", "Sains Data"}));

    tambahRelasi(LR, LP, LL, "P01", "L01");
    tambahRelasi(LR, LP, LL, "P01", "L03");
    tambahRelasi(LR, LP, LL, "P02", "L01");
    tambahRelasi(LR, LP, LL, "P02", "L02");
    tambahRelasi(LR, LP, LL, "P03", "L01");
}

int main() {
    ListPeserta LP;
    ListLomba LL;
    ListRelasi LR;

    createListPeserta(LP);
    createListLomba(LL);
    createListRelasi(LR);

    // Muat data contoh awal (bisa dikomentari jika ingin mulai dari kosong)
    seedDataAwal(LP, LL, LR);

    int pilihan;
    do {
        cout << "\n======================================================" << endl;
        cout << "   APLIKASI DATA KEJUARAAN & PERLOMBAAN (MODEL 3)     " << endl;
        cout << "======================================================" << endl;
        cout << "1. [a] Tambah Data Peserta (Insert First)" << endl;
        cout << "2. [b] Tambah Data Kejuaraan/Perlombaan (Insert Last)" << endl;
        cout << "3. [c] Hubungkan Relasi Peserta & Kejuaraan" << endl;
        cout << "4. [d] Hapus Data Peserta" << endl;
        cout << "5. [e] Hapus Data Kejuaraan/Perlombaan" << endl;
        cout << "6. [f] Tampilkan Keseluruhan Peserta & Kejuaraannya" << endl;
        cout << "7. [g] Tampilkan Peserta pada Kejuaraan Tertentu" << endl;
        cout << "8. [h] Tampilkan Kejuaraan yang Diikuti Peserta Tertentu" << endl;
        cout << "9. [i] Tampilkan Kejuaraan Terfavorit & Peserta Tersedikit" << endl;
        cout << "10.    Lihat Master Data Peserta & Master Data Lomba" << endl;
        cout << "0.     Keluar" << endl;
        cout << "======================================================" << endl;
        cout << "Pilih menu (0-10): ";
        cin >> pilihan;
        cin.ignore();

        cout << endl;
        if (pilihan == 1) {
            infotypePeserta x;
            cout << "Masukkan ID Peserta   : "; getline(cin, x.idPeserta);
            if (findPeserta(LP, x.idPeserta) != NULL) {
                cout << "  [Gagal] ID Peserta sudah terdaftar!" << endl;
            } else {
                cout << "Masukkan Nama Peserta : "; getline(cin, x.nama);
                cout << "Masukkan Instansi     : "; getline(cin, x.instansi);
                insertFirstPeserta(LP, alokasiPeserta(x));
                cout << "  [Berhasil] Data peserta ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            infotypeLomba x;
            cout << "Masukkan Kode Lomba   : "; getline(cin, x.kodeLomba);
            if (findLomba(LL, x.kodeLomba) != NULL) {
                cout << "  [Gagal] Kode Lomba sudah terdaftar!" << endl;
            } else {
                cout << "Masukkan Nama Lomba   : "; getline(cin, x.namaLomba);
                cout << "Masukkan Kategori     : "; getline(cin, x.kategori);
                insertLastLomba(LL, alokasiLomba(x));
                cout << "  [Berhasil] Data kejuaraan ditambahkan." << endl;
            }
        } else if (pilihan == 3) {
            string idP, kodeL;
            cout << "Masukkan ID Peserta : "; getline(cin, idP);
            cout << "Masukkan Kode Lomba : "; getline(cin, kodeL);
            tambahRelasi(LR, LP, LL, idP, kodeL);
        } else if (pilihan == 4) {
            string idP;
            cout << "Masukkan ID Peserta yang akan dihapus: "; getline(cin, idP);
            hapusPesertaBesertaRelasi(LR, LP, idP);
        } else if (pilihan == 5) {
            string kodeL;
            cout << "Masukkan Kode Lomba yang akan dihapus: "; getline(cin, kodeL);
            hapusLombaBesertaRelasi(LR, LL, kodeL);
        } else if (pilihan == 6) {
            showAllPesertaDanLomba(LP, LR);
        } else if (pilihan == 7) {
            string kodeL;
            cout << "Masukkan Kode Lomba: "; getline(cin, kodeL);
            showPesertaPadaLomba(LL, LR, kodeL);
        } else if (pilihan == 8) {
            string idP;
            cout << "Masukkan ID Peserta: "; getline(cin, idP);
            showLombaPadaPeserta(LP, LR, idP);
        } else if (pilihan == 9) {
            showStatistikKejuaraan(LP, LL, LR);
        } else if (pilihan == 10) {
            cout << "--- MASTER DATA PESERTA ---" << endl;
            showAllPeserta(LP);
            cout << "\n--- MASTER DATA KEJUARAAN ---" << endl;
            showAllLomba(LL);
        } else if (pilihan == 0) {
            cout << "Terima kasih! Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }

    } while (pilihan != 0);

    return 0;
}
