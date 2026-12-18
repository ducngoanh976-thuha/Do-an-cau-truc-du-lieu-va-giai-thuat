#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <algorithm>
using namespace std;

ofstream fout;

int a[1000], nArray = 0;
struct Node { int value; Node* next; };
Node* head = NULL;
int nList = 0;

void pushArray(int x) { a[nArray++] = x; }
int popArray() { return a[--nArray]; }
int topArray() { return a[nArray - 1]; }
void pushList(int x) {
    Node* node = new Node;
    node->value = x;
    node->next = head;
    head = node;
    ++nList;
}
int topList() { return head->value; }
int popList() {
    Node* node = head;
    int x = node->value;
    head = node->next;
    delete node;
    --nList;
    return x;
}
void cleanList() {
    while (head != NULL) {
        Node* p = head;
        head = head->next;
        delete p;
    }
    nList = 0;
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest10.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest10.txt");
    fout.open("outtest10.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    int Q;
    if (!(fin >> Q) || Q < 1 || Q > 1000) {
        fout << "ERROR\n";
        inRaManHinh();          // DA SUA
        return 0;
    }
    int rongCot = max(18, Q * 12 + 2);
    if (Q > 25) rongCot = 18;
    fout << "DIEN BIEN NGAN XEP (DAY -> DINH)\n\n";
    fout << left << setw(8) << "LAN" << setw(22) << "LENH"
         << setw(rongCot) << "MANG" << setw(rongCot) << "LIEN KET" << "KET QUA\n";
    fout << string(40 + rongCot * 2, '-') << '\n';
    string line;
    getline(fin, line);
    for (int i = 0; i < Q; ++i) {
        if (!getline(fin, line)) { fout << "ERROR\n"; cleanList(); inRaManHinh(); return 0; }  // DA SUA
        istringstream input(line);
        string cmd, extra;
        string result = "-"; // push khong co ket qua in.
        if (!(input >> cmd)) { fout << "ERROR\n"; cleanList(); inRaManHinh(); return 0; }  // DA SUA
        if (cmd == "push") {
            long long v;
            if (!(input >> v) || v < -2147483647LL - 1 || v > 2147483647LL || (input >> extra)) {
                fout << "ERROR\n"; cleanList(); inRaManHinh(); return 0;  // DA SUA
            }
            pushArray((int)v);
            pushList((int)v);
        } else if (cmd == "pop" || cmd == "top" || cmd == "size" || cmd == "empty") {
            if (input >> extra) { fout << "ERROR\n"; cleanList(); inRaManHinh(); return 0; }  // DA SUA
            if (nArray != nList) { fout << "ARRAY == LINKED LIST: FAIL\n"; cleanList(); inRaManHinh(); return 0; }  // DA SUA
            if (cmd == "empty") {
                result = (nArray == 0 ? "YES" : "NO");
            } else if (cmd == "size") {
                ostringstream out; out << nArray; result = out.str();
            } else if (nArray == 0) {
                result = "EMPTY";
            }
            else if (cmd == "top") {
                if (topArray() != topList()) { fout << "ARRAY == LINKED LIST: FAIL\n"; cleanList(); inRaManHinh(); return 0; }  // DA SUA
                ostringstream out; out << topArray(); result = out.str();
            } else {
                int x = popArray(), y = popList();
                if (x != y) { fout << "ARRAY == LINKED LIST: FAIL\n"; cleanList(); inRaManHinh(); return 0; }  // DA SUA
                ostringstream out; out << x; result = out.str();
            }
        } else { fout << "ERROR\n"; cleanList(); inRaManHinh(); return 0; }  // DA SUA
        string mang = "", lienKet = "";
        int j = nArray - 1;
        for (Node* p = head; p != NULL; p = p->next) {
            if (j < 0 || a[j] != p->value) {
                fout << "ARRAY == LINKED LIST: FAIL\n";
                cleanList();
                inRaManHinh();  // DA SUA
                return 0;
            }
            if (Q <= 25) lienKet = to_string(p->value) + " " + lienKet;
            j--;
        }
        if (j != -1 || nArray != nList) {
            fout << "ARRAY == LINKED LIST: FAIL\n";
            cleanList();
            inRaManHinh();      // DA SUA
            return 0;
        }
        if (Q <= 25) {
            for (int j = 0; j < nArray; j++) mang += to_string(a[j]) + " ";
            if (mang.empty()) mang = lienKet = "Rong";
        } else {
            mang = to_string(nArray) + " phan tu";
            lienKet = to_string(nList) + " phan tu";
        }
        fout << left << setw(8) << i + 1 << setw(22) << line
             << setw(rongCot) << mang << setw(rongCot) << lienKet << result << '\n';
    }
    fout << "ARRAY == LINKED LIST: OK\n";
    cleanList();
    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}

