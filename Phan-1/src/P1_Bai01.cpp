#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

int coc[3][65];
int dem[3];
long long buoc = 0;
int rongCot;
ofstream fout;

string hienThi(int k) {
    if (dem[k] == 0) return "Rong";
    string s = "";
    for (int j = 0; j < dem[k]; j++) {
        s += to_string(coc[k][j]) + " ";
    }
    return s;
}

void inBang() {
    fout << left
         << setw(10) << buoc
         << setw(rongCot) << hienThi(0)
         << setw(rongCot) << hienThi(1)
         << setw(rongCot) << hienThi(2)
         << '\n';
}

void chuyen(int a, int b) {
    int x = coc[a][dem[a] - 1];
    dem[a]--;
    coc[b][dem[b]] = x;
    dem[b]++;
    buoc++;
    inBang();
}

void thaphanoi(int n, int a, int b, int c) {
    if (n == 0) return;
    thaphanoi(n - 1, a, c, b);
    chuyen(a, c);
    thaphanoi(n - 1, b, a, c);
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest1.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest1.txt");
    fout.open("outtest1.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    int n;
    if (!(fin >> n) || n < 1 || n > 20) {
        fout << "ERROR";
        fin.close();
        inRaManHinh();          // DA SUA
        return 1;
    }

    // Giu quy dinh cua bo bai goc: n > 16 chi in tong so buoc.
    if (n > 16) {
        fout << "Tong so buoc: " << ((1LL << n) - 1) << '\n';
        fin.close();
        inRaManHinh();          // DA SUA
        return 0;
    }

    rongCot = max(12, n * 3 + 2);

    for (int i = n; i >= 1; i--) {
        coc[0][dem[0]] = i;
        dem[0]++;
    }

    fout << "TRANG THAI CAC COC THAP HA NOI\n\n";
    fout << left
         << setw(10) << "LAN"
         << setw(rongCot) << "COC A"
         << setw(rongCot) << "COC B"
         << setw(rongCot) << "COC C"
         << '\n';
    fout << string(10 + rongCot * 3, '-') << '\n';

    inBang();

    thaphanoi(n, 0, 1, 2);

    fout << "\nTong so buoc: " << buoc;

    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
