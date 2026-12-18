#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdlib>
using namespace std;

const int SO_O = 100, MAT = 6, MAXLK = 98;

// Hang doi vong bang mang: moi o chi vao hang toi da 1 lan nen 100 phan tu la du
struct HangDoi {
    int duLieu[SO_O];
    int dau, cuoi, soLuong;
};

int soThang, soRan, soO = 0;
int daTham, daMoRong, hangDoiLonNhat;
int nhay[SO_O + 1];      // nhay[x] != 0: o x la dau ran/thang, gia tri la o ket thuc luot
int soBuoc[SO_O + 1];    // so luot tu o 1 (-1: chua phat hien, dong thoi la co "da tham")
int truoc[SO_O + 1], xucXac[SO_O + 1], oDatChan[SO_O + 1];  // vet de truy nguoc duong di
int duongDi[SO_O + 1];
string lyDo;
HangDoi hd;

bool loi(const string &s) {
    lyDo = s;
    return false;
}

// 1. Ham doc va kiem tra du lieu: dong 1 la "soThang soRan", sau do la tung cap "dau cuoi"
bool docDuLieu(ifstream &fin) {
    memset(nhay, 0, sizeof(nhay));
    if (!(fin >> soThang >> soRan)) return loi("khong doc duoc so thang va so ran");
    if (soThang < 0 || soRan < 0) return loi("so thang va so ran phai khong am");
    if (soThang > MAXLK || soRan > MAXLK || soThang + soRan > MAXLK)
        return loi("tong so thang va ran vuot 98 (chi co 98 o dau tu 2 den 99)");

    for (int i = 1; i <= soThang + soRan; i++) {
        bool laThang = (i <= soThang);
        int a, b;
        ostringstream ten;
        ten << (laThang ? "thang" : "ran") << " thu " << (laThang ? i : i - soThang);

        if (!(fin >> a >> b)) return loi("thieu du lieu hoac khong phai so nguyen o " + ten.str());
        ten << " (" << a << " -> " << b << ")";
        if (a < 2 || a > 99) return loi(ten.str() + ": dau phai thuoc [2, 99]");
        if (b < 1 || b > 100) return loi(ten.str() + ": cuoi phai thuoc [1, 100]");
        if (laThang && a >= b) return loi(ten.str() + ": thang phai co dau nho hon cuoi");
        if (!laThang && a <= b) return loi(ten.str() + ": ran phai co dau lon hon cuoi");
        if (nhay[a] != 0) return loi(ten.str() + ": dau bi trung voi mot lien ket truoc do");
        nhay[a] = b;
    }
    string thua;
    if (fin >> thua) return loi("co du lieu thua sau cap cuoi cung");
    return true;
}

// 2. Ham them vao cuoi hang / lay ra o dau hang (hang doi vong)
bool them(int x) {
    if (hd.soLuong == SO_O) return false;
    hd.duLieu[hd.cuoi] = x;
    hd.cuoi = (hd.cuoi + 1) % SO_O;
    hd.soLuong++;
    return true;
}

bool lay(int &x) {
    if (hd.soLuong == 0) return false;
    x = hd.duLieu[hd.dau];
    hd.dau = (hd.dau + 1) % SO_O;
    hd.soLuong--;
    return true;
}

// 3. Ham sinh trang thai moi: thu mat 1..6 tu o u, moi luot chi ap dung toi da 1 ran/thang
void sinhTrangThaiMoi(int u) {
    for (int mat = 1; mat <= MAT; mat++) {
        int x = u + mat;                       // o dat chan
        if (x > SO_O) break;                   // vuot o 100: khong tao luot hop le
        int v = (nhay[x] != 0) ? nhay[x] : x;  // o ket thuc luot (tra bang nhay dung 1 lan)

        if (soBuoc[v] == -1) {
            soBuoc[v] = soBuoc[u] + 1;
            truoc[v] = u;
            xucXac[v] = mat;
            oDatChan[v] = x;
            them(v);
            daTham++;
            if (hd.soLuong > hangDoiLonNhat) hangDoiLonNhat = hd.soLuong;
        }
    }
}

// 4. Ham BFS tim so luot tung xuc xac it nhat tu o 1 den dung o 100
bool bfs() {
    for (int i = 0; i <= SO_O; i++) {
        soBuoc[i] = -1;
        truoc[i] = -1;
        xucXac[i] = 0;
        oDatChan[i] = 0;
    }
    hd.dau = hd.cuoi = hd.soLuong = 0;
    daMoRong = 0;
    soBuoc[1] = 0;
    them(1);
    daTham = hangDoiLonNhat = 1;

    int u;
    while (lay(u)) {
        if (u == SO_O) {  // lay duoc dich ra khoi hang: dung, dich khong tinh la "da mo rong"
            soO = 0;
            for (int o = SO_O; o != -1; o = truoc[o]) duongDi[soO++] = o;
            return true;
        }
        daMoRong++;
        sinhTrangThaiMoi(u);
    }
    return false;
}

const char *loaiDiChuyen(int x) {  // x la o dat chan
    if (nhay[x] == 0) return "DI THUONG";
    return (nhay[x] > x) ? "THANG" : "RAN";
}

// 5. Ham in ban co 10 x 10 danh so zic zac (L: dau thang, R: dau ran, dau cham: o thuong)
void inBanCo(ofstream &fout) {
    for (int h = 9; h >= 0; h--) {
        for (int c = 0; c < 10; c++) {
            int o = h * 10 + (h % 2 == 0 ? c : 9 - c) + 1;
            fout << setw(5) << o << (nhay[o] == 0 ? '.' : (nhay[o] > o ? 'L' : 'R'));
        }
        fout << '\n';
    }
}

void inLienKet(ofstream &fout, bool laThang) {  // toi da 8 cap tren mot dong
    int dem = 0;
    for (int o = 2; o <= 99; o++) {
        if (nhay[o] == 0 || (nhay[o] > o) != laThang) continue;
        if (dem > 0) fout << (dem % 8 == 0 ? ",\n       " : ", ");
        fout << o << "->" << nhay[o];
        dem++;
    }
    if (dem == 0) fout << "(khong co)";
    fout << '\n';
}

// 6. Ham ghi ket qua ra file
void ghiKetQua(ofstream &fout, bool coDuong) {
    fout << "BAI TOAN RAN VA THANG - BAN 10 x 10 (BFS, HANG DOI VONG)\n\n"
         << "CAU HINH: " << soThang << " thang, " << soRan << " ran\n"
         << "(danh so zic zac, o 1 o goc duoi trai; L: dau thang, R: dau ran, .: o thuong)\n";
    inBanCo(fout);
    fout << "\nThang: ";
    inLienKet(fout, true);
    fout << "Ran  : ";
    inLienKet(fout, false);
    fout << '\n';

    if (!coDuong) {
        fout << "Khong tim duoc duong ve o 100!\n";
    } else {
        fout << left << setw(8) << "LUOT" << setw(8) << "TU" << setw(10) << "XUC XAC"
             << setw(11) << "DAT CHAN" << setw(12) << "DI CHUYEN" << "KET THUC\n"
             << "------------------------------------------------------------\n";
        for (int i = soO - 2, luot = 1; i >= 0; i--, luot++) {
            int v = duongDi[i];
            fout << left << setw(8) << luot << setw(8) << truoc[v] << setw(10) << xucXac[v]
                 << setw(11) << oDatChan[v] << setw(12) << loaiDiChuyen(oDatChan[v]) << v << '\n';
        }
        fout << "------------------------------------------------------------\n"
             << "Tong so luot it nhat: " << soO - 1 << '\n';
    }
    fout << "So o da tham: " << daTham << '\n'
         << "So o da mo rong: " << daMoRong << '\n'
         << "Hang doi lon nhat: " << hangDoiLonNhat << "/" << SO_O << " phan tu\n";
}

// Chay het intest1..intest10; muon chay rieng 1 test: main.exe <so thu tu>
int main(int argc, char *argv[]) {
    int tu = 1, den = 10;
    if (argc > 1) tu = den = atoi(argv[1]);

    for (int t = tu; t <= den; t++) {
        ostringstream tenVao, tenRa;
        tenVao << "intest" << t << ".txt";
        tenRa << "outtest" << t << ".txt";

        ifstream fin(tenVao.str().c_str());
        if (!fin.is_open()) {
            cout << "Khong mo duoc file " << tenVao.str() << "!\n";
            continue;
        }
        ofstream fout(tenRa.str().c_str());
        if (!fout.is_open()) {
            cout << "Khong tao duoc file " << tenRa.str() << "!\n";
            return 1;
        }

        cout << "Test " << t << ": ";
        if (!docDuLieu(fin)) {
            fout << "Du lieu khong hop le!\n" << "Ly do: " << lyDo << '\n';
            cout << "du lieu khong hop le (" << lyDo << ")\n";
        } else if (!bfs()) {
            ghiKetQua(fout, false);
            cout << "khong co duong ve dich\n";
        } else {
            ghiKetQua(fout, true);
            cout << soO - 1 << " luot\n";
        }
        fin.close();
        fout.close();
    }
    return 0;
}
