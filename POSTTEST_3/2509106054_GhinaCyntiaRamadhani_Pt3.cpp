#include <iostream>
#include <string>
#include <cmath>
using namespace std;

#define MAX 100

struct Kereta {
    int nomor;
    string nama;
    string asal;
    string tujuan;
    int harga;
};

struct Transaksi {
    string nama;
    string asal;
    string tujuan;
};

struct Queue {
    Transaksi data[MAX];
    int front, rear;
};

struct Stack {
    Transaksi data[MAX];
    int top;
};

Queue q;
Stack s;

void initQueue() { q.front = q.rear = -1; }
void initStack() { s.top = -1; }

bool isEmptyQ() { return q.front == -1; }
bool isFullQ() { return q.rear == MAX - 1; }

void pauseEnter() {
    cin.ignore(1000, '\n');
    cout << "\nTekan ENTER untuk melanjutkan...";
    cin.get();
}

void enqueue() {
    if (isFullQ()) {
        cout << "Antrian penuh!\n"; return;
    }

    Transaksi t;
    cin.ignore(1000, '\n'); 

    cout << "Nama   : "; getline(cin, t.nama);
    cout << "Asal   : "; getline(cin, t.asal);
    cout << "Tujuan : "; getline(cin, t.tujuan);

    if (isEmptyQ()) q.front = 0;
    q.rear++;
    *(q.data + q.rear) = t;

    cout << "\nBerhasil masuk antrian!\n";
}

void dequeue() {
    if (isEmptyQ()) {
        cout << "Antrian kosong!\n"; return;
    }

    Transaksi t = *(q.data + q.front);

    for (int i = q.front; i < q.rear; i++)
        *(q.data + i) = *(q.data + i + 1);

    q.rear--;
    if (q.rear < q.front) q.front = q.rear = -1;

    cout << "\n=====================================\n";
    cout << "        PEMBELIAN TIKET\n";
    cout << "=====================================\n\n";
    cout << "Nama   : " << t.nama << endl;
    cout << "Asal   : " << t.asal << endl;
    cout << "Tujuan : " << t.tujuan << endl;

    s.top++;
    *(s.data + s.top) = t;
}

void popStack() {
    if (s.top == -1) {
        cout << "Riwayat kosong!\n"; return;
    }

    cout << "Transaksi terakhir dihapus: "
         << (s.data + s.top)->nama << endl;
    s.top--;
}

void tampilQueue() {
    cout << "\n=====================================\n";
    cout << "     ANTRIAN PEMBELIAN TIKET\n";
    cout << "=====================================\n\n";

    if (isEmptyQ()) {
        cout << "Antrian kosong!\n";
        return;
    }

    for (int i = q.front; i <= q.rear; i++) {
        cout << "Nama   : " << (q.data + i)->nama << endl;
        cout << "Asal   : " << (q.data + i)->asal << endl;
        cout << "Tujuan : " << (q.data + i)->tujuan << endl;
        cout << "-------------------------------------\n";
    }
}

void tampilStack() {
    cout << "\n=====================================\n";
    cout << "        RIWAYAT TRANSAKSI\n";
    cout << "=====================================\n\n";

    if (s.top == -1) {
        cout << "Riwayat kosong!\n";
        return;
    }

    for (int i = s.top; i >= 0; i--) {
        cout << "Nama   : " << (s.data + i)->nama << endl;
        cout << "Asal   : " << (s.data + i)->asal << endl;
        cout << "Tujuan : " << (s.data + i)->tujuan << endl;
        cout << "-------------------------------------\n";
    }
}

void swapKereta(Kereta* a, Kereta* b) {
    Kereta temp = *a;
    *a = *b;
    *b = temp;
}

void tambah(Kereta*& arr, int& n) {
    Kereta* baru = new Kereta[n + 1];

    for (int i = 0; i < n; i++)
        *(baru + i) = *(arr + i);

    cout << "Nomor  : ";
    cin >> (baru + n)->nomor;
    cin.ignore();

    cout << "Nama   : ";
    getline(cin, (baru + n)->nama);

    cout << "Asal   : ";
    getline(cin, (baru + n)->asal);

    cout << "Tujuan : ";
    getline(cin, (baru + n)->tujuan);

    cout << "Harga  : ";
    cin >> (baru + n)->harga;

    delete[] arr;
    arr = baru;
    n++;

    cout << "\nData berhasil ditambahkan!\n";
}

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

void linearSearch(Kereta* arr, int n) {
    if (n == 0) {
        cout << "Data kosong!\n";
        return;
    }

    string asal, tujuan;
    cin.ignore();

    cout << "Masukkan asal   : ";
    getline(cin, asal);
    cout << "Masukkan tujuan : ";
    getline(cin, tujuan);

    bool found = false;

    for (int i = 0; i < n; i++) {
        if ((arr + i)->asal == asal && (arr + i)->tujuan == tujuan) {
            cout << "\nDitemukan:\n";
            cout << "Nama Kereta : " << (arr + i)->nama << endl;
            swapKereta(arr + i, arr + 0);
            found = true;
        }
    }

    if (!found)
        cout << "Data tidak ditemukan.\n";
}

void jumpSearch(Kereta* arr, int n) {
    if (n == 0) {
        cout << "Data kosong!\n";
        return;
    }

    int x;
    cout << "Masukkan nomor kereta: ";
    cin >> x;

    int step = sqrt(n), prev = 0;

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

int main() {
    int n = 0, pilih;
    Kereta* arr = new Kereta[0];

    initQueue();
    initStack();

    do {
        system("cls");

        cout << "=====================================\n";
        cout << "   SISTEM MANAJEMEN KERETA API\n";
        cout << "=====================================\n";
        cout << "1. Tambah Data Kereta\n";
        cout << "2. Tampilkan Jadwal Kereta\n";
        cout << "3. Cari Rute\n";
        cout << "4. Cari Nomor Kereta\n";
        cout << "5. Pembelian Tiket\n";
        cout << "6. Antrian Pembelian Tiket\n";
        cout << "7. Riwayat Transaksi\n";
        cout << "8. Hapus Riwayat Terakhir\n";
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
            case 5: enqueue(); break;                 
            case 6: tampilQueue(); break;             
            case 7: dequeue(); break;                 
            case 8: tampilStack(); break;                  
            case 9: popStack(); break;              
            case 0:
        cout << "\nTerimakasih telah menggunakan sistem manajemen kereta api.\n";
        break;
}

        if (pilih != 0) pauseEnter();

    } while (pilih != 0);

    delete[] arr;
    return 0;
}