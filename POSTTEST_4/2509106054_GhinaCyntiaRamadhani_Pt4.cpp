#include <iostream>
#include <string>
using namespace std;

struct Kereta {
    string nomor;
    string nama;
    string asal;
    string tujuan;
    int harga;
};

struct Transaksi {
    string nama;
    string noHP;
    string asal;
    string tujuan;
    int jumlah;
};

struct Node {
    Transaksi data;
    Node* next;
};

Node* front = NULL;
Node* rear = NULL;
Node* top = NULL;

void pauseEnter() {
    cin.ignore(1000, '\n');
    cout << "\nTekan ENTER untuk melanjutkan...";
    cin.get();
}

void enqueue() {
    cout << "==== INPUT DATA PENUMPANG ====\n\n";

    Transaksi t;
    cin.ignore();

    cout << "Nama Lengkap     : "; getline(cin, t.nama);
    cout << "No HP            : "; getline(cin, t.noHP);
    cout << "Stasiun Asal     : "; getline(cin, t.asal);
    cout << "Stasiun Tujuan   : "; getline(cin, t.tujuan);
    cout << "Jumlah Penumpang : "; cin >> t.jumlah;

    Node* baru = new Node;
    baru->data = t;
    baru->next = NULL;

    if (rear == NULL) front = rear = baru;
    else {
        rear->next = baru;
        rear = baru;
    }

    cout << "\nPenumpang berhasil masuk antrian!\n";
}

void push(Transaksi t) {
    Node* baru = new Node;
    baru->data = t;
    baru->next = top;
    top = baru;
}

void popStack() {
    if (top == NULL) {
        cout << "Riwayat kosong!\n";
        return;
    }

    Node* hapus = top;
    cout << "Riwayat dihapus: " << hapus->data.nama << endl;

    top = top->next;
    delete hapus;
}

void peek() {
    if (top == NULL) {
        cout << "Riwayat kosong!\n";
        return;
    }

    cout << "==== PENUMPANG TERAKHIR ====\n";
    cout << "Nama Lengkap : " << top->data.nama << endl;
    cout << "No HP        : " << top->data.noHP << endl;
    cout << "Asal         : " << top->data.asal << endl;
    cout << "Tujuan       : " << top->data.tujuan << endl;
    cout << "Jumlah       : " << top->data.jumlah << endl;
}

void dequeue() {
    cout << "==== PROSES KEBERANGKATAN PENUMPANG ====\n\n";

    if (front == NULL) {
        cout << "Antrian kosong!\n";
        return;
    }

    Node* hapus = front;
    Transaksi t = hapus->data;

    front = front->next;
    if (front == NULL) rear = NULL;

    push(t);

    cout << "Nama Lengkap  : " << t.nama << endl;
    cout << "No HP         : " << t.noHP << endl;
    cout << "Stasiun Asal  : " << t.asal << endl;
    cout << "Stasiun Tujuan: " << t.tujuan << endl;
    cout << "Jumlah        : " << t.jumlah << endl;

    delete hapus;
}

void tampilQueue() {
    cout << "==== ANTRIAN PENUMPANG ====\n\n";

    if (front == NULL) {
        cout << "Antrian kosong!\n";
        return;
    }

    Node* bantu = front;
    while (bantu != NULL) {
        cout << "Nama Lengkap  : " << bantu->data.nama << endl;
        cout << "No HP         : " << bantu->data.noHP << endl;
        cout << "Stasiun Asal  : " << bantu->data.asal << endl;
        cout << "Stasiun Tujuan: " << bantu->data.tujuan << endl;
        cout << "Jumlah        : " << bantu->data.jumlah << endl;
        cout << "-----------------------------\n";
        bantu = bantu->next;
    }
}

void tampilStack() {
    cout << "==== RIWAYAT ====\n\n";

    if (top == NULL) {
        cout << "Riwayat kosong!\n";
        return;
    }

    Node* bantu = top;
    while (bantu != NULL) {
        cout << "Nama : " << bantu->data.nama << endl;
        bantu = bantu->next;
    }
}

void tambah(Kereta*& arr, int& n) {
    cout << "==== TAMBAH DATA KERETA ====\n\n";

    Kereta* baru = new Kereta[n + 1];

    for (int i = 0; i < n; i++)
        *(baru + i) = *(arr + i);

    cin.ignore();
    cout << "Nomor Kereta   : "; getline(cin, (baru + n)->nomor);
    cout << "Nama Kereta    : "; getline(cin, (baru + n)->nama);
    cout << "Stasiun Asal   : "; getline(cin, (baru + n)->asal);
    cout << "Stasiun Tujuan : "; getline(cin, (baru + n)->tujuan);
    cout << "Harga Tiket    : "; cin >> (baru + n)->harga;

    delete[] arr;
    arr = baru;
    n++;

    cout << "\nData berhasil ditambahkan!\n";
}

void tampil(Kereta* arr, int n) {
    cout << "==== DATA KERETA ====\n\n";

    if (n == 0) {
        cout << "Data kosong!\n";
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "Nomor Kereta   : " << (arr + i)->nomor << endl;
        cout << "Nama Kereta    : " << (arr + i)->nama << endl;
        cout << "Stasiun Asal   : " << (arr + i)->asal << endl;
        cout << "Stasiun Tujuan : " << (arr + i)->tujuan << endl;
        cout << "Harga Tiket    : " << (arr + i)->harga << endl;
        cout << "-----------------------------\n";
    }
}

void linearSearch(Kereta* arr, int n) {
    cout << "==== CARI RUTE ====\n\n";

    string asal, tujuan;
    cin.ignore();

    cout << "Masukkan Stasiun Asal   : "; getline(cin, asal);
    cout << "Masukkan Stasiun Tujuan : "; getline(cin, tujuan);

    for (int i = 0; i < n; i++) {
        if ((arr + i)->asal == asal && (arr + i)->tujuan == tujuan) {
            cout << "\nDATA DITEMUKAN:\n";
            cout << "Nomor Kereta   : " << (arr + i)->nomor << endl;
            cout << "Nama Kereta    : " << (arr + i)->nama << endl;
            cout << "Stasiun Asal   : " << (arr + i)->asal << endl;
            cout << "Stasiun Tujuan : " << (arr + i)->tujuan << endl;
            cout << "Harga Tiket    : " << (arr + i)->harga << endl;
            return;
        }
    }

    cout << "Data tidak ditemukan.\n";
}

void jumpSearch(Kereta* arr, int n) {
    cout << "==== CARI NOMOR KERETA ====\n\n";

    string x;
    cin.ignore();
    cout << "Masukkan Nomor Kereta: ";
    getline(cin, x);

    for (int i = 0; i < n; i++) {
        if ((arr + i)->nomor == x) {
            cout << "\nDATA DITEMUKAN:\n";
            cout << "Nomor Kereta   : " << (arr + i)->nomor << endl;
            cout << "Nama Kereta    : " << (arr + i)->nama << endl;
            cout << "Stasiun Asal   : " << (arr + i)->asal << endl;
            cout << "Stasiun Tujuan : " << (arr + i)->tujuan << endl;
            cout << "Harga Tiket    : " << (arr + i)->harga << endl;
            return;
        }
    }

    cout << "Data tidak ditemukan.\n";
}

int main() {
    int n = 0, pilih;
    Kereta* arr = new Kereta[0];

    do {
        system("cls");

        cout << "===== SISTEM MANAJEMEN KERETA API =====\n";
        cout << "1. Tambah Data Kereta\n";
        cout << "2. Tampilkan Data Kereta\n";
        cout << "3. Cari Rute\n";
        cout << "4. Cari Nomor Kereta\n";
        cout << "5. Input Data Penumpang\n";
        cout << "6. Tampilkan Antrian Penumpang\n";
        cout << "7. Proses Keberangkatan Penumpang\n";
        cout << "8. Tampilkan Riwayat\n";
        cout << "9. Hapus Riwayat Terakhir\n";
        cout << "10. Lihat Penumpang Terakhir\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        system("cls");

        switch (pilih) {
            case 1: tambah(arr, n); break;
            case 2: tampil(arr, n); break;
            case 3: linearSearch(arr, n); break;
            case 4: jumpSearch(arr, n); break;
            case 5: enqueue(); break;
            case 6: tampilQueue(); break;
            case 7: dequeue(); break;
            case 8: tampilStack(); break;
            case 9: popStack(); break;
            case 10: peek(); break;
            case 0:
                cout << "\nTerimakasih telah menggunakan sistem manajemen kereta api.\n";
                break;
        }

        if (pilih != 0) pauseEnter();

    } while (pilih != 0);

    delete[] arr;
    return 0;
}