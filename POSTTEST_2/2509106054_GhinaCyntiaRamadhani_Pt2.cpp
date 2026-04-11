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

void enqueue() {
    if (isFullQ()) {
        cout << "Antrian penuh!\n"; return;
    }

    Transaksi t;
    cin.ignore();
    cout << "Nama: "; getline(cin, t.nama);
    cout << "Asal: "; getline(cin, t.asal);
    cout << "Tujuan: "; getline(cin, t.tujuan);

    if (isEmptyQ()) q.front = 0;
    q.rear++;
    *(q.data + q.rear) = t;

    cout << "Masuk antrian!\n";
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

    cout << "Diproses: " << t.nama << " | "
         << t.asal << " -> " << t.tujuan << endl;

    s.top++;
    *(s.data + s.top) = t;
}

// 🔥 TAMBAHAN WAJIB
void popStack() {
    if (s.top == -1) {
        cout << "Riwayat kosong!\n"; return;
    }

    cout << "Dihapus: " << (s.data + s.top)->nama << endl;
    s.top--;
}

void tampilQueue() {
    if (isEmptyQ()) {
        cout << "Antrian kosong!\n"; return;
    }

    for (int i = q.front; i <= q.rear; i++)
        cout << (q.data + i)->nama << " | "
             << (q.data + i)->asal << " -> "
             << (q.data + i)->tujuan << endl;
}

void tampilStack() {
    if (s.top == -1) {
        cout << "Riwayat kosong!\n"; return;
    }

    for (int i = s.top; i >= 0; i--)
        cout << (s.data + i)->nama << " | "
             << (s.data + i)->asal << " -> "
             << (s.data + i)->tujuan << endl;
}

// ===== KODE LAMA =====

void swapKereta(Kereta* a, Kereta* b) {
    Kereta temp = *a;
    *a = *b;
    *b = temp;
}

void tambah(Kereta*& arr, int& n) {
    Kereta* baru = new Kereta[n + 1];
    for (int i = 0; i < n; i++)
        *(baru + i) = *(arr + i);

    cout << "Nomor: ";
    cin >> (baru + n)->nomor; cin.ignore();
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
}

void tampil(Kereta* arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << (arr + i)->nama << " | "
             << (arr + i)->asal << " -> "
             << (arr + i)->tujuan << endl;
    }
}

void linearSearch(Kereta* arr, int n) {
    string asal, tujuan;
    cin.ignore();
    cout << "Asal: "; getline(cin, asal);
    cout << "Tujuan: "; getline(cin, tujuan);

    for (int i = 0; i < n; i++) {
        if ((arr + i)->asal == asal && (arr + i)->tujuan == tujuan) {
            cout << "Ditemukan: " << (arr + i)->nama << endl;
            swapKereta(arr + i, arr + 0);
        }
    }
}

void jumpSearch(Kereta* arr, int n) {
    int x;
    cout << "Nomor: "; cin >> x;

    int step = sqrt(n), prev = 0;

    while ((arr + min(step, n) - 1)->nomor < x) {
        prev = step;
        step += sqrt(n);
        if (prev >= n) return;
    }

    for (int i = prev; i < min(step, n); i++) {
        if ((arr + i)->nomor == x) {
            cout << "Ditemukan: " << (arr + i)->nama << endl;
            swapKereta(arr + i, arr + 0);
        }
    }
}

// ===== MAIN =====

int main() {
    int n = 0, pilih;
    Kereta* arr = new Kereta[0];

    initQueue();
    initStack();

    do {
        system("cls");

        cout << "1. Tambah Data Kereta\n";
        cout << "2. Tampilkan Jadwal\n";
        cout << "3. Cari Rute\n";
        cout << "4. Cari Nomor\n";
        cout << "5. Pembelian Tiket\n";
        cout << "6. Antrian Pembelian Tiket\n";
        cout << "7. Riwayat Transaksi\n";
        cout << "8. Hapus Riwayat Terakhir\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        system("cls");

        switch (pilih) {
            case 1: tambah(arr, n); break;
            case 2: tampil(arr, n); break;
            case 3: linearSearch(arr, n); break;
            case 4: jumpSearch(arr, n); break;
            case 5: dequeue(); break;
            case 6: enqueue(); tampilQueue(); break;
            case 7: tampilStack(); break;
            case 8: popStack(); break;
            case 0: cout << "Terimakasih...\n"; break;
        }

        if (pilih != 0) {
            cin.ignore();
            cout << "Tekan ENTER...";
            cin.get();
        }

    } while (pilih != 0);

    delete[] arr;
}