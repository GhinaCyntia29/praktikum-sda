#include <iostream>
using namespace std;

void reverseArray(int* arr, int n) {
    int* start = arr;          
    int* end = arr + n - 1;    

    while (start < end) {
        int temp = *start;
        *start = *end;
        *end = temp;

        start++;
        end--;
    }
}

int main() {

    int A[7] = {2, 3, 5, 7, 11, 13, 17};

    cout << "Array sebelum dibalik:" << endl;
    for (int i = 0; i < 7; i++) {
        cout << "Nilai: " << *(A + i)
             << " | Alamat: " << (A + i) << endl;
    }

    reverseArray(A, 7);

    cout << "\nArray sesudah dibalik:" << endl;
    for (int i = 0; i < 7; i++) {
        cout << "Nilai: " << *(A + i)
             << " | Alamat: " << (A + i) << endl;
    }

    return 0;
}