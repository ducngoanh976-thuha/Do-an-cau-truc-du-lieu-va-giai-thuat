#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

ofstream fout;

long long memo[61][61];
long long dem = 0;

void inBang(int n, int k, long long a, long long b) {
    fout << left << setw(8) << dem
         << setw(6) << n << setw(6) << k
         << setw(22) << a << setw(22) << b << a + b << '\n';
}

long long C(int n, int k) {
    if (k == 0 || k == n) return 1;
    if (memo[n][k] != -1) return memo[n][k];
    long long a = C(n - 1, k - 1);
    long long b = C(n - 1, k);
    memo[n][k] = a + b;
    dem++;
    inBang(n, k, a, b);
    return memo[n][k];
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest2.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest2.txt");
    fout.open("outtest2.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    int n, k;
    if (!(fin >> n >> k) || n < 0 || n > 60 || k < 0 || k > n) {
        fout << "ERROR\n";
        inRaManHinh();          // DA SUA
        return 0;
    }

    for (int i = 0; i <= 60; i++) {
        for (int j = 0; j <= 60; j++) memo[i][j] = -1;
    }

    fout << "BANG TINH TO HOP CO GHI NHO\n\n";
    fout << left << setw(8) << "LAN" << setw(6) << "n" << setw(6) << "k"
         << setw(22) << "C(n-1,k-1)" << setw(22) << "C(n-1,k)" << "C(n,k)\n";
    fout << string(85, '-') << '\n';
    long long ketQua = C(n, k);
    fout << "\nC(" << n << ',' << k << ") = " << ketQua << '\n';
    fout << "Subproblems computed (memo): " << dem << '\n';
    fout << "Calls without memo: " << 2 * ketQua - 1 << '\n';

    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
