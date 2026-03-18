#include <iostream>
#include <string>
#include <cmath>
using namespace std;

struct Kereta {
    int nomor;
    string nama;
    string asal;
    string tujuan;
    int harga;
};

void swapKereta(Kereta* a, Kereta* b);

void pauseEnter() {
    cin.ignore(1000, '\n');
    cout << "\nTekan ENTER untuk melanjutkan...";
    cin.get();
}

//TAMPIL JADWAL
void tampil(Kereta* arr, int n) {
    cout << "\n=====================================\n";
    cout << "        DATA KERETA API\n";
    cout << "=====================================\n\n";

    if (n == 0) {
        cout << "Data masih kosong!\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "No     : " << (arr + i)->nomor << endl;
        cout << "Nama   : " << (arr + i)->nama << endl;
        cout << "Asal   : " << (arr + i)->asal << endl;
        cout << "Tujuan : " << (arr + i)->tujuan << endl;
        cout << "Harga  : " << (arr + i)->harga << endl;
        cout << "-------------------------------------\n";
    }
}

//TAMBAH DATA
void tambah(Kereta*& arr, int& n) {
    Kereta* baru = new Kereta[n + 1];

    for (int i = 0; i < n; i++) {
        *(baru + i) = *(arr + i);
    }

    cout << "Input Data Kereta\n";
    cout << "Nomor: ";
    cin >> (baru + n)->nomor;
    cin.ignore(1000, '\n');

    cout << "Nama: ";
    getline(cin, (baru + n)->nama);

    cout << "Asal: ";
    getline(cin, (baru + n)->asal);

    cout << "Tujuan: ";
    getline(cin, (baru + n)->tujuan);

    cout << "Harga: ";
    cin >> (baru + n)->harga;

    delete[] arr;
    arr = baru;
    n++;

    cout << "Data berhasil ditambahkan!\n";
}

//LINEAR SEARCH
void linearSearch(Kereta* arr, int n) {
    if (n == 0) {
        cout << "Data kosong!\n";
        return;
    }

    string asal, tujuan;
    cin.ignore(1000, '\n');

    cout << "Masukkan asal: ";
    getline(cin, asal);
    cout << "Masukkan tujuan: ";
    getline(cin, tujuan);

    bool found = false;

    for (int i = 0; i < n; i++) {
        if ((arr + i)->asal == asal && (arr + i)->tujuan == tujuan) {
            cout << "\nDitemukan:\n";
            cout << "Nama Kereta: " << (arr + i)->nama << endl;
            swapKereta(arr + i, arr + 0);
            found = true;
        }
    }

    if (!found)
        cout << "Data tidak ditemukan.\n";
}

void swapKereta(Kereta* a, Kereta* b) {
    Kereta temp = *a;
    *a = *b;
    *b = temp;
}

//SELECTION SORT
void selectionSort(Kereta* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if ((arr + j)->harga < (arr + min)->harga) {
                min = j;
            }
        }
        swapKereta(arr + i, arr + min);
    }
    cout << "Berhasil diurutkan berdasarkan harga!\n";
}

//MERGE SORT
void merge(Kereta* arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Kereta* L = new Kereta[n1];
    Kereta* R = new Kereta[n2];

    for (int i = 0; i < n1; i++)
        *(L + i) = *(arr + l + i);

    for (int j = 0; j < n2; j++)
        *(R + j) = *(arr + m + 1 + j);

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if ((L + i)->nama < (R + j)->nama) {
            *(arr + k) = *(L + i);
            i++;
        } else {
            *(arr + k) = *(R + j);
            j++;
        }
        k++;
    }

    while (i < n1) {
        *(arr + k) = *(L + i);
        i++; k++;
    }

    while (j < n2) {
        *(arr + k) = *(R + j);
        j++; k++;
    }

    delete[] L;
    delete[] R;
}

void mergeSort(Kereta* arr, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

//JUMP SEARCH
void jumpSearch(Kereta* arr, int n) {
    if (n == 0) {
        cout << "Data kosong!\n";
        return;
    }

    int x;
    cout << "Masukkan nomor kereta: ";
    cin >> x;

    int step = sqrt(n);
    int prev = 0;

    while ((arr + min(step, n) - 1)->nomor < x) {
        prev = step;
        step += sqrt(n);

        if (prev >= n) {
            cout << "Data tidak ditemukan.\n";
            return;
        }
    }

    for (int i = prev; i < min(step, n); i++) {
        if ((arr + i)->nomor == x) {
            cout << "Ditemukan: " << (arr + i)->nama << endl;
            swapKereta(arr + i, arr + 0);
            return;
        }
    }

    cout << "Data tidak ditemukan.\n";
}

//MENU UTAMA
int main() {
    int n = 0;
    Kereta* arr = new Kereta[0];
    int pilih;

    do {
        system("cls");

        cout << "=====================================\n";
        cout << "   SISTEM MANAJEMEN KERETA API\n";
        cout << "=====================================\n";
        cout << "1. Tambah Data Kereta\n";
        cout << "2. Tampilkan Jadwal Kereta\n";
        cout << "3. Cari Rute\n";
        cout << "4. Cari Nomor Kereta\n";
        cout << "5. Urutkan Nama Kereta\n";
        cout << "6. Urutkan Harga Tiket\n";
        cout << "0. Keluar\n";
        cout << "=====================================\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        system("cls");

        switch (pilih) {
            case 1: tambah(arr, n); break;
            case 2: tampil(arr, n); break;
            case 3: linearSearch(arr, n); break;
            case 4: jumpSearch(arr, n); break;
            case 5:
                mergeSort(arr, 0, n - 1);
                cout << "Berhasil diurutkan berdasarkan nama!\n";
                tampil(arr, n);
                break;
            case 6:
                selectionSort(arr, n);
                tampil(arr, n);
                break;
            case 0:
                system("cls");
                cout << "\nTerimakasih telah menggunakan sistem manajemen kereta api.\n";
                break;
        }

        if (pilih != 0) pauseEnter();

    } while (pilih != 0);

    delete[] arr;
    return 0;
}