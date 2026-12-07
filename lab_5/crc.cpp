#include <iostream>
#include <cstdlib>
using namespace std;

const int n = 8;
const int R = n - 1;
const int G[n] = {1, 1, 0, 0, 1, 1, 1, 0};

void divide(int a[], int len) {
    for (int i = 0; i < len - R; i++) {
        if (a[i] == 1)
            for (int j = 0; j < n; j++)
                a[i + j] ^= G[j];
    }
}

bool check(const int packet[], int len) {
    int a[300];
    for (int i = 0; i < len; i++) a[i] = packet[i];
    divide(a, len);
    for (int i = len - R; i < len; i++)
        if (a[i] != 0) return false;
    return true;
}

void run(int N) {
    int data[300], packet[300];

    for (int i = 0; i < N; i++) data[i] = rand() % 2;

    for (int i = 0; i < N; i++) packet[i] = data[i];
    for (int i = N; i < N + R; i++) packet[i] = 0;
    divide(packet, N + R);

    int len = N + R;
    for (int i = 0; i < N; i++) packet[i] = data[i];

    cout << "N = " << N << endl;
    cout << "Данные: ";
    for (int i = 0; i < N; i++) cout << data[i];
    cout << "\nCRC:    ";
    for (int i = N; i < len; i++) cout << packet[i];
    cout << endl;

    cout << (check(packet, len) ? "Ошибок нет" : "Ошибка обнаружена") << endl << endl;
}

int main() {
    srand(1);

    run(34);
    run(250);

    int N = 250, len = N + R;
    int data[300], packet[300];
    for (int i = 0; i < N; i++) data[i] = rand() % 2;
    for (int i = 0; i < N; i++) packet[i] = data[i];
    for (int i = N; i < len; i++) packet[i] = 0;
    divide(packet, len);
    for (int i = 0; i < N; i++) packet[i] = data[i];

    int found = 0, missed = 0;
    for (int i = 0; i < len; i++) {
        packet[i] ^= 1;
        if (check(packet, len)) missed++;
        else found++;
        packet[i] ^= 1;
    }
    cout << "Итераций: " << len << endl;
    cout << "Ошибка обнаружена: " << found << endl;
    cout << "Ошибка не обнаружена: " << missed << endl;
    return 0;
}