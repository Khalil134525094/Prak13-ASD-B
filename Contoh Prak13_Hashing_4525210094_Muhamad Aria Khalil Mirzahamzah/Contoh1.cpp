#include <string.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <iomanip>
#include <ctype.h>
#include <string.h>

#define ARIA_HASHSIZE 100
#define ARIA_KODEMK 30
#define ARIA_NAMAMK 13

using namespace std;

struct AriaHashData {
    char AriaKode[ARIA_KODEMK];
    char AriaNama[ARIA_NAMAMK];
};

static AriaHashData *AriaHashTable[ARIA_HASHSIZE];

void AriaClear();
void AriaInsert(AriaHashData *);
void AriaSearching(AriaHashData *);
int AriaSearchingProcess(AriaHashData *, int);
void AriaDeleting(AriaHashData *);
int AriaHashFunction(AriaHashData *);
bool AriaIsIndexEmpty(int);
int AriaCharacterAmount(char []);
void AriaDisplayTable();

int main() {
    char AriaUlang = 'Y', AriaMenu;
    do {
        system("cls");

        puts("    PROSES HASH TABLE    ");
        puts("");
        puts("1. Input");
        puts("2. Delete");
        puts("3. Find");
        puts("4. Display");
        puts("5. Clear");
        puts("x. Keluar");
        puts("");
        cout << "Menu pilihan Anda : "; cin >> AriaMenu;

        switch (AriaMenu) {
            case '1': {
                AriaHashData *AriaArray;
                AriaArray = new AriaHashData;
                puts("");
                cout << "KodeMK  : "; cin >> AriaArray->AriaKode;
                cout << "Matakuliah : "; cin >> AriaArray->AriaNama;
                cout << endl;
                AriaInsert(AriaArray); break;
            }
            case '2': {
                AriaHashData *AriaHapus;
                AriaHapus = new AriaHashData;
                cout << "Hapus Matakuliah(KodeMK) : "; cin >> AriaHapus->AriaKode;
                AriaDeleting(AriaHapus); break;
            }
            case '3': {
                AriaHashData *AriaCari;
                AriaCari = new AriaHashData;
                cout << "Cari MataKuliah (KodeMK) : "; cin >> AriaCari->AriaKode;
                AriaSearching(AriaCari); break;
            }
            case '4':
                AriaDisplayTable(); break;
            case '5':
                AriaClear();
                puts("Tabel hash telah dikosongkan."); break;
            case 'x':
            case 'X':
                AriaUlang = 'T'; break;
            default:
                puts("Pilihan diluar Menu yang tersedia!"); break;
        }
        cin.get();
    }
    while (toupper(AriaUlang) == 'Y');
}

void AriaClear() {
    for (int AriaI = 0; AriaI < ARIA_HASHSIZE; AriaI++)
        AriaHashTable[AriaI] = NULL;
}

void AriaInsert(AriaHashData *AriaArray) {
    int AriaRec;
    AriaRec = AriaHashFunction(AriaArray);
    AriaHashTable[AriaRec] = AriaArray;
    cout << "Input successfully!" << endl;
    cout << "Data disimpan pada record indeks " << AriaRec << endl;
    cin.get();
}

void AriaSearching(AriaHashData *AriaCari) {
    int AriaRec;
    AriaRec = AriaHashFunction(AriaCari);
    AriaRec = AriaSearchingProcess(AriaCari, AriaRec);
    if (AriaRec >= 0) {
        cout << "Data ditemukan pada record indeks " << AriaRec << endl;
        cout << "Isi data : " << endl;
        cout << "=> KodeMK    : " << AriaHashTable[AriaRec]->AriaKode << endl;
        cout << "=> Matakuliah : " << AriaHashTable[AriaRec]->AriaNama << endl;
    }
    else {
        cout << "Maaf! Data tidak ditemukan." << endl;
        cin.get();
    }
}

int AriaSearchingProcess(AriaHashData *AriaCari, int AriaRec) {
    int AriaM, AriaN, AriaJ = 0;
    bool AriaEqual = true;
    if (AriaIsIndexEmpty(AriaRec) == false) {
        AriaN = AriaCharacterAmount(AriaCari->AriaKode);
        AriaM = AriaCharacterAmount(AriaHashTable[AriaRec]->AriaKode);
        if (AriaN == AriaM) {
            while ((AriaEqual == true) && (AriaCari->AriaKode[AriaJ] != '\0')) {
                if (tolower(AriaCari->AriaKode[AriaJ]) != tolower(AriaHashTable[AriaRec]->AriaKode[AriaJ]))
                    AriaEqual = false;
                AriaJ++;
            }
            if (AriaEqual == true)
                return AriaRec;
            else
                return -1;
        }
        else
            return -1;
        cin.get();
    }
}

void AriaDeleting(AriaHashData *AriaHapus) {
    int AriaRec;
    AriaRec = AriaHashFunction(AriaHapus);
    AriaRec = AriaSearchingProcess(AriaHapus, AriaRec);
    if (AriaRec >= 0) {
        cout << "Data :" << endl;
        cout << "  => KodeMK    : " << AriaHashTable[AriaRec]->AriaKode << endl;
        cout << "  => MataKuliah : " << AriaHashTable[AriaRec]->AriaNama << endl;
        cout << "terhapus!" << endl;
        AriaHashTable[AriaRec] = NULL;
    }
    else {
        cout << "Maaf! Data tidak ditemukan!" << endl;
        cin.get();
    }
}

int AriaHashFunction(AriaHashData *AriaArray) {
    int AriaValue = 0, AriaRec, AriaN;
    AriaN = AriaCharacterAmount(AriaArray->AriaKode);
    for (int AriaI = 0; AriaI < AriaN; AriaI++)
        AriaValue += AriaArray->AriaKode[AriaI];
    AriaRec = AriaValue % ARIA_HASHSIZE;
    return AriaRec;
}

bool AriaIsIndexEmpty(int AriaRec) {
    if (AriaHashTable[AriaRec] == NULL)
        return true;
    else
        return false;
}

int AriaCharacterAmount(char AriaArray[]) {
    int AriaJumlah = 0;
    for (int AriaI = 0; AriaArray[AriaI] != '\0'; AriaI++)
        AriaJumlah++;
    return AriaJumlah;
}

void AriaDisplayTable() {
    cout << "\n";
    cout << "|===========================================================|" << endl;
    cout << "| Indeks |   KODEMK   |        Nama Mata Kuliah             |" << endl;
    cout << "|===========================================================|" << endl;
    for (int AriaI = 0; AriaI < ARIA_HASHSIZE; AriaI++) {
        if (AriaIsIndexEmpty(AriaI) == false)
            cout << setw(1) << "|" << AriaI << "|" << "   "
                 << AriaHashTable[AriaI]->AriaKode << "\t"
                 << AriaHashTable[AriaI]->AriaNama << endl;
    }
    cin.get();
}