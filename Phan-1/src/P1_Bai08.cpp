#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

ofstream fout;

int a[100000], n;
int buoc = 0;

string hienThi(int tach) {
    string s = "";
    for (int j = 0; j < n; j++) {
        if (j > 0) s += " ";
        if (j == tach) s += "| ";
        s += to_string(a[j]);
    }
    if (tach == n) s += " |";
    return s;
}

void inBang(string thaoTac, int tach) {
    if (n > 20) return;
    fout << left << setw(10) << buoc++ << setw(48) << thaoTac
         << hienThi(tach) << '\n';
}

void sapXep(int trai, int phai) {
    if (trai >= phai) return;
    int chot = a[trai + (phai - trai) / 2];
    int i = trai, j = phai;
    while (i <= j) {
        while (a[i] < chot) i++;
        while (a[j] > chot) j--;
        if (i <= j) {
            int t = a[i]; a[i] = a[j]; a[j] = t;
            i++; j--;
        }
    }
    inBang("[" + to_string(trai) + ".." + to_string(phai) + "] chot=" + to_string(chot), -1);
    if (trai < j) sapXep(trai, j);
    if (i < phai) sapXep(i, phai);
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest8.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest8.txt");
    fout.open("outtest8.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    if (!(fin >> n) || n < 1 || n > 100000) {
        fout << "ERROR\n";
        inRaManHinh();          // DA SUA
        return 0;
    }
    for (int i = 0; i < n; i++) {
        if (!(fin >> a[i]) || a[i] < -1000000000 || a[i] > 1000000000) {
            fout << "ERROR\n";
            inRaManHinh();      // DA SUA
            return 0;
        }
    }

    fout << "CAC BUOC SAP XEP - QUICK SORT\n\n";
    if (n <= 20) {
        fout << left << setw(10) << "LAN" << setw(48) << "THAO TAC" << "TRANG THAI MANG\n";
        fout << string(80, '-') << '\n';
        inBang("Ban dau", -1);
    } else {
        fout << "n > 20: chi in ket qua de tranh file qua lon.\n";
    }
    sapXep(0, n - 1);
    fout << "\nKET QUA: " << hienThi(-1) << '\n';

    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
