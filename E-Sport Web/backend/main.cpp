#include <iostream>
#include <string>
#include <limits>


using namespace std;

// =====================
// STRUCT DEFINITIONS
// =====================

struct Tim;
struct Relasi;
struct Turnamen;

struct Relasi {
    Tim* tim;      // pointer to child node
    Relasi* next;  // next relation in parent's relation list
};

struct Turnamen {
    string namaTurnamen;
    string game;
    int tahun;
    string lokasi;

    Relasi* firstRelasi;
    Turnamen* next;
};

struct Tim {
    string namaTim;
    string region;
    int tahunBerdiri;

    Tim* next;
    Tim* prev;
};

struct ListParent {
    Turnamen* first;
};

struct ListChild {
    Tim* first;
};

// =====================
// HELPER / INITIALIZE
// =====================

void createListParent(ListParent &LP) { LP.first = nullptr; }
void createListChild(ListChild &LC)   { LC.first = nullptr; }

Turnamen* createElmParent(const string &nama, const string &game, int tahun, const string &lokasi) {
    Turnamen* p = new Turnamen();
    p->namaTurnamen = nama;
    p->game = game;
    p->tahun = tahun;
    p->lokasi = lokasi;
    p->firstRelasi = nullptr;
    p->next = nullptr;
    return p;
}

Tim* createElmChild(const string &nama, const string &region, int tahunBerdiri) {
    Tim* c = new Tim();
    c->namaTim = nama;
    c->region = region;
    c->tahunBerdiri = tahunBerdiri;
    c->next = nullptr;
    c->prev = nullptr;
    return c;
}

// =====================
// a. Insert Parent (Turnamen)
// =====================
void insertParent(ListParent &LP, const string &nama, const string &game, int tahun, const string &lokasi) {
    Turnamen* p = createElmParent(nama, game, tahun, lokasi);
    if (LP.first == nullptr) LP.first = p;
    else {
        Turnamen* q = LP.first;
        while (q->next) q = q->next;
        q->next = p;
    }
}

// =====================
// b. Insert Child (Tim)
// =====================
void insertChild(ListChild &LC, const string &nama, const string &region, int tahunBerdiri) {
    Tim* c = createElmChild(nama, region, tahunBerdiri);
    if (LC.first == nullptr) LC.first = c;
    else {
        Tim* q = LC.first;
        while (q->next) q = q->next;
        q->next = c;
        c->prev = q;
    }
}

// =====================
// helper: find parent & child
// =====================
Turnamen* findParent(ListParent &LP, const string &nama) {
    Turnamen* p = LP.first;
    while (p) {
        if (p->namaTurnamen == nama) return p;
        p = p->next;
    }
    return nullptr;
}
Tim* findChild(ListChild &LC, const string &nama) {
    Tim* c = LC.first;
    while (c) {
        if (c->namaTim == nama) return c;
        c = c->next;
    }
    return nullptr;
}

// =====================
// c. Insert Relasi (Partisipasi Tim dalam Turnamen)
// =====================
// Prevent duplicate relation (same tim already in same turnamen)
bool hasRelasi(Turnamen* P, Tim* C) {
    if (!P || !C) return false;
    Relasi* r = P->firstRelasi;
    while (r) {
        if (r->tim == C) return true;
        r = r->next;
    }
    return false;
}

void insertRelasi(Turnamen* P, Tim* C) {
    if (!P || !C) return;
    if (hasRelasi(P, C)) {
        cout << "Relasi sudah ada: Tim '" << C->namaTim << "' sudah terdaftar di '" << P->namaTurnamen << "'.\n";
        return;
    }
    Relasi* r = new Relasi();
    r->tim = C;
    r->next = nullptr;
    if (!P->firstRelasi) P->firstRelasi = r;
    else {
        Relasi* q = P->firstRelasi;
        while (q->next) q = q->next;
        q->next = r;
    }
    cout << "Berhasil menambahkan relasi: " << C->namaTim << " -> " << P->namaTurnamen << "\n";
}

// =====================
// d. Delete Parent (Turnamen)
// =====================
void deleteAllRelasiOfParent(Turnamen* P) {
    if (!P) return;
    Relasi* r = P->firstRelasi;
    while (r) {
        Relasi* del = r;
        r = r->next;
        delete del;
    }
    P->firstRelasi = nullptr;
}

void deleteParent(ListParent &LP, const string &nama) {
    Turnamen* p = LP.first;
    Turnamen* prev = nullptr;
    while (p && p->namaTurnamen != nama) {
        prev = p;
        p = p->next;
    }
    if (!p) {
        cout << "Turnamen '"<< nama << "' tidak ditemukan.\n";
        return;
    }
    // delete relasi nodes first
    deleteAllRelasiOfParent(p);
    if (!prev) LP.first = p->next;
    else prev->next = p->next;
    delete p;
    cout << "Turnamen '"<< nama << "' terhapus beserta relasinya.\n";
}

// =====================
// e. Delete Child (Tim)
// =====================
// Before removing child node, remove all relasi pointing to it
void deleteRelasiByChildFromAllParents(ListParent &LP, const string &namaTim) {
    Turnamen* p = LP.first;
    while (p) {
        Relasi* r = p->firstRelasi;
        Relasi* prev = nullptr;
        while (r) {
            if (r->tim->namaTim == namaTim) {
                Relasi* del = r;
                if (!prev) p->firstRelasi = r->next;
                else prev->next = r->next;
                r = r->next;
                delete del;
                continue;
            }
            prev = r;
            r = r->next;
        }
        p = p->next;
    }
}

void deleteChild(ListChild &LC, ListParent &LP, const string &nama) {
    Tim* c = LC.first;
    while (c && c->namaTim != nama) c = c->next;
    if (!c) {
        cout << "Tim '"<< nama << "' tidak ditemukan.\n";
        return;
    }
    // remove relasi references
    deleteRelasiByChildFromAllParents(LP, nama);
    // remove child from DLL
    if (c->prev) c->prev->next = c->next;
    if (c->next) c->next->prev = c->prev;
    if (c == LC.first) LC.first = c->next;
    delete c;
    cout << "Tim '"<< nama << "' terhapus dan semua relasi terhadap tim ini dihapus.\n";
}

// =====================
// f. Delete Relation (keikutsertaan tim)
// =====================
void deleteRelasi(Turnamen* P, const string &namaTim) {
    if (!P) return;
    Relasi* r = P->firstRelasi;
    Relasi* prev = nullptr;
    while (r && r->tim->namaTim != namaTim) {
        prev = r;
        r = r->next;
    }
    if (!r) {
        cout << "Relasi tidak ditemukan pada turnamen '"<< P->namaTurnamen << "'.\n";
        return;
    }
    if (!prev) P->firstRelasi = r->next;
    else prev->next = r->next;
    delete r;
    cout << "Relasi tim '"<< namaTim << "' di turnamen '"<< P->namaTurnamen << "' dihapus.\n";
}

// =====================
// g. Find Parent
// =====================
// already implemented: findParent

// =====================
// h. Find Child
// =====================
// already implemented: findChild

// =====================
// i. Find apakah parent & child memiliki relasi
// =====================
bool isRelasiBetween(ListParent &LP, const string &namaTurnamen, const string &namaTim) {
    Turnamen* p = findParent(LP, namaTurnamen);
    if (!p) return false;
    Relasi* r = p->firstRelasi;
    while (r) {
        if (r->tim->namaTim == namaTim) return true;
        r = r->next;
    }
    return false;
}

// =====================
// j. Show all Parent (Turnamen)
// =====================
void showAllParent(ListParent &LP) {
    Turnamen* p = LP.first;
    if (!p) { cout << "(Belum ada turnamen)\n"; return; }
    cout << "Daftar Turnamen:\n";
    while (p) {
        cout << "- " << p->namaTurnamen << " | " << p->game << " | " << p->tahun << " | " << p->lokasi << "\n";
        p = p->next;
    }
}

// =====================
// k. Show all Child (Tim)
// =====================
void showAllChild(ListChild &LC) {
    Tim* c = LC.first;
    if (!c) { cout << "(Belum ada tim)\n"; return; }
    cout << "Daftar Tim:\n";
    while (c) {
        cout << "- " << c->namaTim << " | " << c->region << " | " << c->tahunBerdiri << "\n";
        c = c->next;
    }
}

// =====================
// l. Show Child (Tim) dari Parent tertentu
// =====================
void showChildFromParent(Turnamen* P) {
    if (!P) { cout << "Turnamen tidak ada.\n"; return; }
    cout << "Peserta turnamen '"<< P->namaTurnamen << "':\n";
    Relasi* r = P->firstRelasi;
    if (!r) { cout << "(Belum ada peserta)\n"; return; }
    while (r) {
        cout << "- " << r->tim->namaTim << " ("<< r->tim->region <<")\n";
        r = r->next;
    }
}

// =====================
// m. Show Parent (Turnamen) dari Child (Tim) tertentu
// =====================
void showParentFromChild(ListParent &LP, const string &namaTim) {
    Turnamen* p = LP.first;
    bool found = false;
    while (p) {
        Relasi* r = p->firstRelasi;
        while (r) {
            if (r->tim->namaTim == namaTim) {
                if (!found) {
                    cout << "Turnamen yang diikuti '"<< namaTim << "':\n";
                    found = true;
                }
                cout << "- " << p->namaTurnamen << " ("<< p->game <<")\n";
            }
            r = r->next;
        }
        p = p->next;
    }
    if (!found) cout << "Tim '"<< namaTim << "' belum terdaftar di turnamen manapun.\n";
}

// =====================
// n. Show setiap Parent beserta Child yang berelasi
// =====================
void showParentBesertaChildAll(ListParent &LP) {
    Turnamen* p = LP.first;
    if (!p) { cout << "(Belum ada turnamen)\n"; return; }
    while (p) {
        cout << "\nTurnamen: " << p->namaTurnamen << " | " << p->game << "\n";
        Relasi* r = p->firstRelasi;
        if (!r) cout << "  (Belum ada peserta)\n";
        while (r) {
            cout << "  - " << r->tim->namaTim << " ("<< r->tim->region <<")\n";
            r = r->next;
        }
        p = p->next;
    }
}

// =====================
// o. Show setiap Child beserta Parent yang berelasi
// =====================
void showChildBesertaParentAll(ListParent &LP, ListChild &LC) {
    Tim* c = LC.first;
    if (!c) { cout << "(Belum ada tim)\n"; return; }
    while (c) {
        cout << "\nTim: " << c->namaTim << " ("<< c->region <<")\n";
        Turnamen* p = LP.first;
        bool found = false;
        while (p) {
            Relasi* r = p->firstRelasi;
            while (r) {
                if (r->tim == c) {
                    if (!found) { cout << "  Mengikuti:\n"; found = true; }
                    cout << "   - " << p->namaTurnamen << " ("<< p->game <<")\n";
                }
                r = r->next;
            }
            p = p->next;
        }
        if (!found) cout << "  (Belum mengikuti turnamen)\n";
        c = c->next;
    }
}

// =====================
// p. Count jumlah Child (Tim) dari Parent tertentu
// =====================
int countChildOfParent(Turnamen* P) {
    if (!P) return 0;
    int cnt = 0;
    Relasi* r = P->firstRelasi;
    while (r) { cnt++; r = r->next; }
    return cnt;
}

// =====================
// q. Count jumlah Parent (Turnamen) yang dimiliki oleh Child tertentu
// =====================
int countParentOfChild(ListParent &LP, const string &namaTim) {
    int total = 0;
    Turnamen* p = LP.first;
    while (p) {
        Relasi* r = p->firstRelasi;
        while (r) {
            if (r->tim->namaTim == namaTim) { total++; break; }
            r = r->next;
        }
        p = p->next;
    }
    return total;
}

// =====================
// r. Count Child yang tidak memiliki Parent
// =====================
int countChildWithoutParent(ListParent &LP, ListChild &LC) {
    int total = 0;
    Tim* c = LC.first;
    while (c) {
        bool ikut = false;
        Turnamen* p = LP.first;
        while (p) {
            Relasi* r = p->firstRelasi;
            while (r) {
                if (r->tim == c) { ikut = true; break; }
                r = r->next;
            }
            if (ikut) break;
            p = p->next;
        }
        if (!ikut) total++;
        c = c->next;
    }
    return total;
}

// =====================
// s. Count Parent yang tidak memiliki Child
// =====================
int countParentWithoutChild(ListParent &LP) {
    int total = 0;
    Turnamen* p = LP.first;
    while (p) {
        if (p->firstRelasi == nullptr) total++;
        p = p->next;
    }
    return total;
}

// =====================
// t. Edit relasi: (1) ganti child pada parent tertentu OR (2) ganti parent untuk child tertentu
// =====================

// (t1) Ganti child lama -> diganti ke child baru pada satu parent
void editRelasiReplaceChild(Turnamen* P, const string &namaTimLama, Tim* timBaru) {
    if (!P) return;
    Relasi* r = P->firstRelasi;
    while (r) {
        if (r->tim->namaTim == namaTimLama) {
            r->tim = timBaru;
            cout << "Relasi di turnamen '"<< P->namaTurnamen << "' berhasil diganti: " << namaTimLama << " -> " << timBaru->namaTim << "\n";
            return;
        }
        r = r->next;
    }
    cout << "Relasi lama tidak ditemukan di turnamen.\n";
}

// (t2) Pindahkan tim dari satu turnamen ke turnamen lain (hapus dari A, tambahkan ke B)
void editRelasiMoveChildBetweenParents(Turnamen* Pfrom, Turnamen* Pto, const string &namaTim) {
    if (!Pfrom || !Pto) return;
    // find and remove relasi in Pfrom
    Relasi* r = Pfrom->firstRelasi;
    Relasi* prev = nullptr;
    while (r && r->tim->namaTim != namaTim) { prev = r; r = r->next; }
    if (!r) { cout << "Relasi tidak ditemukan di sumber turnamen.\n"; return; }
    Tim* childPtr = r->tim;
    // unlink
    if (!prev) Pfrom->firstRelasi = r->next;
    else prev->next = r->next;
    delete r;
    // add to Pto (prevent duplicates)
    if (!hasRelasi(Pto, childPtr)) {
        Relasi* newR = new Relasi();
        newR->tim = childPtr;
        newR->next = nullptr;
        if (!Pto->firstRelasi) Pto->firstRelasi = newR;
        else {
            Relasi* q = Pto->firstRelasi;
            while (q->next) q = q->next;
            q->next = newR;
        }
        cout << "Berhasil memindahkan tim '"<< namaTim << "' dari '"<< Pfrom->namaTurnamen << "' ke '"<< Pto->namaTurnamen << "'.\n";
    } else {
        cout << "Tim sudah terdaftar di tujuan; hanya menghapus dari sumber.\n";
    }
}

// =====================
// utility: clear newline
// =====================
void clearCin() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// =====================
// MENU (untuk testing)
// =====================
void menu() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    while (true) {
        cout << "\n=== SISTEM MANAJEMEN TURNAMEN E-SPORT ===\n";
        cout << "1 Tambah Turnamen\n2 Tambah Tim\n3 Tambah Relasi\n4 Hapus Turnamen\n5 Hapus Tim\n6 Hapus Relasi\n";
        cout << "7 Cari Turnamen\n8 Cari Tim\n9 Cek Relasi\n10 Tampilkan Semua Turnamen\n11 Tampilkan Semua Tim\n";
        cout << "12 Tampilkan Tim dari Turnamen\n13 Tampilkan Turnamen dari Tim\n14 Tampilkan Parent & Child (semua)\n15 Tampilkan Child & Parent (semua)\n";
        cout << "16 Hitung Tim di Turnamen\n17 Hitung Turnamen yang diikuti Tim\n18 Hitung Tim tanpa Turnamen\n19 Hitung Turnamen tanpa Tim\n20 Edit Relasi (2 opsi)\n0 Keluar\n";
        cout << "Pilih: ";
        int pil; if(!(cin>>pil)) { cout<<"Input invalid\n"; cin.clear(); clearCin(); continue; }
        clearCin();
        if (pil==0) break;

        if (pil==1) {
            string nama, game, lokasi; int tahun;
            cout<<"Nama Turnamen: "; getline(cin,nama);
            cout<<"Game: "; getline(cin,game);
            cout<<"Tahun: "; cin>>tahun; clearCin();
            cout<<"Lokasi: "; getline(cin,lokasi);
            insertParent(LP, nama, game, tahun, lokasi);
            cout<<"Turnamen ditambahkan.\n";
        } else if (pil==2) {
            string nama, region; int tahun;
            cout<<"Nama Tim: "; getline(cin,nama);
            cout<<"Region: "; getline(cin,region);
            cout<<"Tahun B Berdiri: "; cin>>tahun; clearCin();
            insertChild(LC, nama, region, tahun);
            cout<<"Tim ditambahkan.\n";
        } else if (pil==3) {
            string namaT, namaC;
            cout<<"Nama Turnamen: "; getline(cin,namaT);
            cout<<"Nama Tim: "; getline(cin,namaC);
            Turnamen* p = findParent(LP, namaT);
            Tim* c = findChild(LC, namaC);
            if (!p) cout<<"Turnamen tidak ditemukan.\n";
            else if (!c) cout<<"Tim tidak ditemukan.\n";
            else insertRelasi(p,c);
        } else if (pil==4) {
            string nama; cout<<"Nama Turnamen hapus: "; getline(cin,nama);
            deleteParent(LP, nama);
        } else if (pil==5) {
            string nama; cout<<"Nama Tim hapus: "; getline(cin,nama);
            deleteChild(LC, LP, nama);
        } else if (pil==6) {
            string namaT, namaC;
            cout<<"Nama Turnamen: "; getline(cin,namaT);
            cout<<"Nama Tim: "; getline(cin,namaC);
            Turnamen* p = findParent(LP, namaT);
            if (!p) cout<<"Turnamen tidak ditemukan.\n";
            else deleteRelasi(p, namaC);
        } else if (pil==7) {
            string nama; cout<<"Cari Turnamen: "; getline(cin,nama);
            Turnamen* p = findParent(LP, nama);
            if (p) cout<<"Ditemukan: "<< p->namaTurnamen << " | " << p->game << "\n"; else cout<<"Tidak ditemukan.\n";
        } else if (pil==8) {
            string nama; cout<<"Cari Tim: "; getline(cin,nama);
            Tim* c = findChild(LC, nama);
            if (c) cout<<"Ditemukan: "<< c->namaTim << " | " << c->region << "\n"; else cout<<"Tidak ditemukan.\n";
        } else if (pil==9) {
            string namaT, namaC;
            cout<<"Nama Turnamen: "; getline(cin,namaT);
            cout<<"Nama Tim: "; getline(cin,namaC);
            bool ada = isRelasiBetween(LP, namaT, namaC);
            cout<<"Relasi: " << (ada? "ADA":"TIDAK ADA") << "\n";
        } else if (pil==10) showAllParent(LP);
        else if (pil==11) showAllChild(LC);
        else if (pil==12) {
            string nama; cout<<"Nama Turnamen: "; getline(cin,nama);
            Turnamen* p = findParent(LP,nama);
            showChildFromParent(p);
        } else if (pil==13) {
            string nama; cout<<"Nama Tim: "; getline(cin,nama);
            showParentFromChild(LP, nama);
        } else if (pil==14) showParentBesertaChildAll(LP);
        else if (pil==15) showChildBesertaParentAll(LP, LC);
        else if (pil==16) {
            string nama; cout<<"Nama Turnamen: "; getline(cin,nama);
            Turnamen* p = findParent(LP,nama);
            if (!p) cout<<"Turnamen tidak ditemukan.\n"; else cout<<"Jumlah Tim: "<< countChildOfParent(p) << "\n";
        } else if (pil==17) {
            string nama; cout<<"Nama Tim: "; getline(cin,nama);
            cout<<"Jumlah Turnamen yang diikuti: "<< countParentOfChild(LP, nama) << "\n";
        } else if (pil==18) cout<<"Jumlah Tim tanpa Turnamen: "<< countChildWithoutParent(LP, LC) << "\n";
        else if (pil==19) cout<<"Jumlah Turnamen tanpa Tim: "<< countParentWithoutChild(LP) << "\n";
        else if (pil==20) {
            cout<<"1. Ganti child di satu turnamen\n2. Pindahkan child dari turnamen A ke B\nPilih opsi: ";
            int o; cin>>o; clearCin();
            if (o==1) {
                string namaT, lama, baru; cout<<"Nama Turnamen: "; getline(cin,namaT);
                cout<<"Nama Tim lama: "; getline(cin,lama);
                cout<<"Nama Tim baru: "; getline(cin,baru);
                Turnamen* p = findParent(LP, namaT);
                Tim* cbaru = findChild(LC, baru);
                if (!p) cout<<"Turnamen tidak ditemukan.\n";
                else if (!cbaru) cout<<"Tim baru tidak ditemukan.\n";
                else editRelasiReplaceChild(p, lama, cbaru);
            } else if (o==2) {
                string from,to,nama; cout<<"Dari Turnamen: "; getline(cin,from);
                cout<<"Ke Turnamen: "; getline(cin,to);
                cout<<"Nama Tim: "; getline(cin,nama);
                Turnamen* pf = findParent(LP, from);
                Turnamen* pt = findParent(LP, to);
                if (!pf || !pt) cout<<"Turnamen sumber/tujuan tidak ditemukan.\n";
                else editRelasiMoveChildBetweenParents(pf, pt, nama);
            } else cout<<"Opsi tidak valid.\n";
        } else cout<<"Pilihan tidak valid.\n";
    }
    cout<<"Program selesai.\n";
}

// =====================
// MAIN
// =====================
int main() {
    // Jalankan menu interaktif
    menu();
    return 0;
}
