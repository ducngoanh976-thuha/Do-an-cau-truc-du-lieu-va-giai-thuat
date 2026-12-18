#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <ctime>
using namespace std;

ofstream fout;

typedef unsigned long long ULL;
int original[20000], work[20000];
long long cmp = 0, writes = 0;
ULL state = 0;

int randomNumber() {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return (int)((state >> 33) % 1000000ULL);
}
void exchange(int a[], int i, int j) {
    int t = a[i]; a[i] = a[j]; a[j] = t;
    writes += 2;
}
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int m = i;
        for (int j = i + 1; j < n; ++j) {
            ++cmp;
            if (a[j] < a[m]) m = j;
        }
        if (m != i) exchange(a, i, m);
    }
}
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            ++cmp;
            if (a[j] <= key) break;
            a[j + 1] = a[j];
            ++writes;
            --j;
        }
        a[j + 1] = key;
        ++writes;
    }
}
void bubbleSort(int a[], int n) {
    for (int end = n - 1; end > 0; --end) {
        bool changed = false;
        for (int j = 0; j < end; ++j) {
            ++cmp;
            if (a[j] > a[j + 1]) {
                exchange(a, j, j + 1);
                changed = true;
            }
        }
        if (!changed) break;
    }
}
void quickSort(int a[], int l, int r) {
    if (l >= r) return;
    int pivot = a[(l + r) / 2];
    int i = l, j = r;
    while (i <= j) {
        ++cmp;
        while (a[i] < pivot) { ++i; ++cmp; }
        ++cmp;
        while (a[j] > pivot) { --j; ++cmp; }
        if (i <= j) {
            exchange(a, i, j); // Ke ca ghi a[i] vao chinh no theo ma bao cao.
            ++i;
            --j;
        }
    }
    if (l < j) quickSort(a, l, j);
    if (i < r) quickSort(a, i, r);
}

// Sap xep du lieu goc de tao type 1/2, khong tinh vao thong ke.
void prepareSort(int a[], int l, int r) {
    if (l >= r) return;
    int i = l, j = r, p = a[(l + r) / 2];
    while (i <= j) {
        while (a[i] < p) ++i;
        while (a[j] > p) --j;
        if (i <= j) {
            int t = a[i]; a[i] = a[j]; a[j] = t;
            ++i; --j;
        }
    }
    if (l < j) prepareSort(a, l, j);
    if (i < r) prepareSort(a, i, r);
}
bool isSorted(int a[], int n) {
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) return false;
    return true;
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest9.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest9.txt");
    fout.open("outtest9.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    int n, type;
    ULL seed;
    if (!(fin >> n >> seed >> type) || n < 1 || n > 20000 || type < 0 || type > 2) {
        fout << "ERROR\n";
        inRaManHinh();          // DA SUA
        return 0;
    }
    state = seed;
    for (int i = 0; i < n; i++) original[i] = randomNumber();
    if (type != 0) {
        prepareSort(original, 0, n - 1);
        if (type == 2) {
            for (int i = 0; i < n / 2; i++) {
                int t = original[i];
                original[i] = original[n - i - 1];
                original[n - i - 1] = t;
            }
        }
    }
    fout << "SO SANH BON THUAT TOAN SAP XEP\n\n";
    fout << "n=" << n << " seed=" << seed << " type=" << type << '\n';
    if (n <= 20) {
        fout << "Du lieu goc: ";
        for (int i = 0; i < n; i++) fout << original[i] << ' ';
        fout << '\n';
    }
    fout << left << setw(16) << "THUAT TOAN" << setw(18) << "SO SANH"
         << setw(18) << "LAN GHI" << setw(12) << "KET QUA" << "TG (ms)\n";
    fout << string(80, '-') << '\n';
    const char* ten[] = {"Selection", "Insertion", "Bubble", "Quick"};
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i < n; i++) work[i] = original[i];
        cmp = writes = 0;
        clock_t batDau = clock();
        if (k == 0) selectionSort(work, n);
        else if (k == 1) insertionSort(work, n);
        else if (k == 2) bubbleSort(work, n);
        else quickSort(work, 0, n - 1);
        double ms = 1000.0 * (clock() - batDau) / CLOCKS_PER_SEC;
        fout << left << setw(16) << ten[k] << setw(18) << cmp
             << setw(18) << writes << setw(12) << (isSorted(work, n) ? "OK" : "FAIL")
             << fixed << setprecision(3) << ms << '\n';
    }

    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
