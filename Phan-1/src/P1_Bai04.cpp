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

struct NhiemVu {
    int n;
    int a, b, c;
    bool laChuyen;
};

NhiemVu st[200];
int dinh = 0;

void day(int n, int a, int b, int c, bool lc) {
    st[dinh].n = n;
    st[dinh].a = a;
    st[dinh].b = b;
    st[dinh].c = c;
    st[dinh].laChuyen = lc;
    dinh++;
}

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

void thaphanoi(int n) {
    day(n, 0, 1, 2, false);

    while (dinh > 0) {
        dinh--;
        NhiemVu t = st[dinh];

        if (t.laChuyen || t.n == 1) {
            chuyen(t.a, t.c);
        }
        else {
            day(t.n - 1, t.b, t.a, t.c, false);
            day(1, t.a, t.b, t.c, true);
            day(t.n - 1, t.a, t.c, t.b, false);
        }
    }
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest4.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest4.txt");
    fout.open("outtest4.txt");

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

    thaphanoi(n);

    fout << "\nTong so buoc: " << buoc;

    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
