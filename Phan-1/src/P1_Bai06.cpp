#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

ofstream fout;

int a[10000], n;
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

void sapXep() {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1, dich = 0;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            dich++;
            j--;
        }
        a[j + 1] = key;
        inBang("i=" + to_string(i) + ", key=" + to_string(key) + ", dich=" + to_string(dich), i + 1);
    }
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest6.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest6.txt");
    fout.open("outtest6.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    if (!(fin >> n) || n < 1 || n > 10000) {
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

    fout << "CAC BUOC SAP XEP - INSERTION SORT\n\n";
    if (n <= 20) {
        fout << left << setw(10) << "LAN" << setw(48) << "THAO TAC" << "TRANG THAI MANG\n";
        fout << string(80, '-') << '\n';
        inBang("Ban dau", -1);
    } else {
        fout << "n > 20: chi in ket qua de tranh file qua lon.\n";
    }
    sapXep();
    fout << "\nKET QUA: " << hienThi(-1) << '\n';

    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
