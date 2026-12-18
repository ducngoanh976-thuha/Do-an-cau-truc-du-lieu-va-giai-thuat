#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

ofstream fout;

int n, x[8];
bool daDung[9];
int buoc = 0, dem = 0;

string hienThi(int soLuong) {
    string s = "";
    for (int j = 0; j < soLuong; j++) {
        if (j > 0) s += " ";
        s += to_string(x[j]);
    }
    if (s.empty()) return "Rong";
    return s;
}

void inBang(string thaoTac, int viTri, int giaTri, int soLuong) {
    fout << left << setw(10) << ++buoc << setw(16) << thaoTac
         << setw(10) << viTri << setw(10) << giaTri << hienThi(soLuong) << '\n';
}

void quayLui(int i) {
    if (i == n) {
        dem++;
        inBang("Hoan vi", n, 0, n);
        return;
    }
    for (int j = 1; j <= n; j++) {
        if (!daDung[j]) {
            x[i] = j;
            daDung[j] = true;
            inBang("Chon", i + 1, j, i + 1);
            quayLui(i + 1);
            daDung[j] = false;
            inBang("Quay lui", i + 1, j, i);
        }
    }
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest3.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest3.txt");
    fout.open("outtest3.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    if (!(fin >> n) || n < 1 || n > 8) {
        fout << "ERROR\n";
        inRaManHinh();          // DA SUA
        return 0;
    }
    fout << "LIET KE HOAN VI BANG QUAY LUI\n\n";
    fout << left << setw(10) << "LAN" << setw(16) << "THAO TAC"
         << setw(10) << "VI TRI" << setw(10) << "GIA TRI" << "TRANG THAI\n";
    fout << string(70, '-') << '\n';
    quayLui(0);
    fout << "\nTotal: " << dem << '\n';

    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
