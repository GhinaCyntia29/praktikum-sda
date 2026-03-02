#include <iostream>
using namespace std;

int FindMin(int A[], int n, int &indexMin) {
    int min = A[0];   
    indexMin = 0;

    for (int i = 1; i < n; i++) {
        if (A[i] < min) {
            min = A[i];
            indexMin = i;
        }
    }

    return min;
}

int main() {
    int A[8] = {1, 1, 2, 3, 5, 8, 13, 21};
    int indexMin;

    int hasil = FindMin(A, 8, indexMin);

    cout << "Nilai minimum = " << hasil << endl;
    cout << "Indeks minimum = " << indexMin << endl;

    return 0;
}

/*
Analisis Kompleksitas Algoritma Findmin

Pseudocode:
1. min ← A[0]
2. for i ← 1 to n-1
3.    if A[i] < min
4.       min ← A[i]
5. return min

Analisis cost:
Baris 1 dijalankan 1 kali.
Baris 2 berjalan sebanyak (n-1) kali.
Baris 3 dicek sebanyak (n-1) kali.
Baris 4:
- Best case: tidak pernah dijalankan (karena elemen pertama sudah paling kecil).
- Worst case: dijalankan sebanyak (n-1) kali.

Tmin(n) = C1 + C2(n-1) + C3(n-1)
Tmax(n) = C1 + C2(n-1) + C3(n-1) + C4(n-1)

Dengan demikian, keduanya tetap berbentuk linear.
Jadi kompleksitas waktu best case dan worst case adalah O(n).
*/