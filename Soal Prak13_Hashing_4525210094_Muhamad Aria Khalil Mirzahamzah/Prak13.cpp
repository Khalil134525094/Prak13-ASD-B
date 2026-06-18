#include <iostream>
#include <cstdlib>
using namespace std;

struct AriaData {
    int AriaKey;
    int AriaValue;
};

AriaData *AriaArray;
int AriaCapacity = 10;
int AriaSize = 0;

// Forward declaration
int AriaIsPrime(int AriaN);

// Fungsi yang memberikan kode HASH - unik pada Key
int AriaHashcode(int AriaKey) {
    return (AriaKey % AriaCapacity);
}

// Memeriksa apakah bilangan prima
int AriaIsPrime(int AriaN) {
    int AriaI;
    if (AriaN == 1 || AriaN == 0)
        return 0;
    for (AriaI = 2; AriaI < AriaN; AriaI++) {
        if (AriaN % AriaI == 0)
            return 0;
    }
    return 1;
}

// Mengembalikan bilangan prima
int AriaGetPrime(int AriaN) {
    if (AriaN % 2 == 0)
        AriaN++;
    for (; !AriaIsPrime(AriaN); AriaN += 2);
    return AriaN;
}

void AriaInitArray() {
    int AriaI;
    AriaCapacity = AriaGetPrime(AriaCapacity);
    AriaArray = (AriaData*) malloc(AriaCapacity * sizeof(AriaData));
    for (AriaI = 0; AriaI < AriaCapacity; AriaI++) {
        AriaArray[AriaI].AriaKey = 0;
        AriaArray[AriaI].AriaValue = 0;  // FIX: inisialisasi AriaValue
    }
}

// Memasukkan kunci di tabel hash
void AriaInsert(int AriaKey) {
    int AriaIndex = AriaHashcode(AriaKey);
    if (AriaArray[AriaIndex].AriaValue == 0) {
        AriaArray[AriaIndex].AriaKey = AriaKey;
        AriaArray[AriaIndex].AriaValue = 1;
        AriaSize++;
        cout << "Kunci setelah di Insert " << AriaKey << endl;
    }
    else if (AriaArray[AriaIndex].AriaKey == AriaKey) {
        cout << "Update kunci " << AriaKey << endl;
        AriaArray[AriaIndex].AriaValue += 1;
    }
    else {
        cout << "Elemen tidak dapat di Insert" << endl;
    }
}

// Menghapus kunci dari tabel hash
void AriaRemoveElement(int AriaKey) {
    int AriaIndex = AriaHashcode(AriaKey);
    if (AriaArray[AriaIndex].AriaValue == 0) {
        cout << "Kunci tidak ada" << endl;
    }
    else {
        AriaArray[AriaIndex].AriaKey = 0;
        AriaArray[AriaIndex].AriaValue = 0;
        AriaSize--;
        cout << "Kunci " << AriaKey << " telah dihapus" << endl;
    }
}

// Menampilkan semua elemen dari tabel hash
void AriaDisplay() {
    int AriaI;
    for (AriaI = 0; AriaI < AriaCapacity; AriaI++) {
        if (AriaArray[AriaI].AriaValue == 0)
            cout << "Array[" << AriaI << "] tidak ada Elemen" << endl;
        else
            cout << "Array[" << AriaI << "] mempunyai elemen kunci "
                 << AriaArray[AriaI].AriaKey << " dan nilai "
                 << AriaArray[AriaI].AriaValue << endl;
    }
}

int AriaSizeOfHashtable() {
    return AriaSize;
}

int main() {
    int AriaChoice, AriaKey, AriaN, AriaC;
    AriaInitArray();
    do {
        cout << "Implementasi Penggunaan HASH TABLE" << endl;
        cout << "-----------------------------------" << endl;
        cout << "           M E N U" << endl;
        cout << "-----------------------------------" << endl;
        cout << "  1. Sisip item pada HASH TABLE" << endl;
        cout << "  2. Hapus item pada HASH TABLE" << endl;
        cout << "  3. Cek Ukuran pada HASH TABLE" << endl;
        cout << "  4. Menampilkan HASH TABLE" << endl;
        cout << "-----------------------------------" << endl;
        cout << "  Pilihan Anda : "; cin >> AriaChoice;  // FIX: hapus << endl
        switch (AriaChoice) {
            case 1:
                cout << "Sisip item pada HASH TABLE" << endl;
                cout << "Masukkan kunci : "; cin >> AriaKey;  // FIX: hapus << endl
                AriaInsert(AriaKey); break;
            case 2:
                cout << "Hapus item pada HASH TABLE" << endl;
                cout << "Masukkan kunci : "; cin >> AriaKey;  // FIX: hapus << endl
                AriaRemoveElement(AriaKey); break;
            case 3:
                AriaN = AriaSizeOfHashtable();
                cout << "Ukuran pada HASH TABLE " << AriaN << endl;
                break;
            case 4:
                AriaDisplay(); break;
            default:
                cout << "Salah Input" << endl;
        }
        cout << "Melanjutkan (tekan 1 apabila YA) "; cin >> AriaC;
    } while (AriaC == 1);
    cin.get();
    return 0;
}