#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <climits>
#include <algorithm>
using namespace std;

ofstream fout;

long long stackValues[100005];
int top = 0;
bool traceSteps = false;
int buoc = 0;
int rongToken, rongStack;

void showValueStep(const string& token, const string& note) {
    string nganXep = "";
    for (int i = 0; i < top; i++) {
        if (i > 0) nganXep += ' ';
        nganXep += to_string(stackValues[i]);
    }
    fout << left << setw(8) << ++buoc << setw(rongToken) << token
         << setw(rongStack) << (nganXep.empty() ? "Rong" : nganXep)
         << note << '\n';
}

bool parseNumber(const string& s, long long& x) {
    if (s.empty()) return false;
    size_t i = (s[0] == '-') ? 1 : 0;
    if (i == s.size()) return false;
    for (; i < s.size(); ++i)
        if (s[i] < '0' || s[i] > '9') return false;
    istringstream stream(s);
    char extra;
    return (stream >> x) && !(stream >> extra);
}
bool addSafe(long long a, long long b, long long& r) {
    if ((b > 0 && a > LLONG_MAX - b) || (b < 0 && a < LLONG_MIN - b)) return false;
    r = a + b; return true;
}
bool subSafe(long long a, long long b, long long& r) {
    if ((b < 0 && a > LLONG_MAX + b) || (b > 0 && a < LLONG_MIN + b)) return false;
    r = a - b; return true;
}
bool mulSafe(long long a, long long b, long long& r) {
    if (a == 0 || b == 0) { r = 0; return true; }
    if ((a == -1 && b == LLONG_MIN) || (b == -1 && a == LLONG_MIN)) return false;
    if (a > 0) {
        if (b > 0 && a > LLONG_MAX / b) return false;
        if (b < 0 && b < LLONG_MIN / a) return false;
    } else {
        if (b > 0 && a < LLONG_MIN / b) return false;
        if (b < 0 && a < LLONG_MAX / b) return false;
    }
    r = a * b; return true;
}
bool powSafe(long long a, long long exponent, long long& r) {
    if (exponent < 0) return false;
    r = 1;
    while (exponent > 0) {
        if (exponent & 1LL) {
            long long temp;
            if (!mulSafe(r, a, temp)) return false;
            r = temp;
        }
        exponent >>= 1;
        if (exponent > 0) {
            long long temp;
            if (!mulSafe(a, a, temp)) return false;
            a = temp;
        }
    }
    return true;
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest12.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest12.txt");
    fout.open("outtest12.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    string line;
    if (!getline(fin, line) || line.size() > 100000) {
        fout << "ERROR: invalid expression\n";
        inRaManHinh();          // DA SUA
        return 0;
    }
    traceSteps = line.size() <= 100;
    if (traceSteps) {
        rongToken = max(12, (int)line.size() + 2);
        rongStack = max(20, (int)line.size() * 2 + 2);
        fout << "CAC BUOC TINH GIA TRI HAU TO\n\n";
        fout << left << setw(8) << "LAN" << setw(rongToken) << "TOKEN"
             << setw(rongStack) << "NGAN XEP" << "THAO TAC\n";
        fout << string(25 + rongToken + rongStack, '-') << '\n';
    }
    istringstream input(line);
    string token;
    while (input >> token) {
        long long value;
        string note;
        if (parseNumber(token, value)) {
            if (top >= 100005) {
                fout << "ERROR: invalid expression\n";
                inRaManHinh();  // DA SUA
                return 0;
            }
            stackValues[top++] = value;
            note = "Day " + token + " vao stack";
        } else if (token == "+" || token == "-" || token == "*" || token == "/" || token == "^") {
            if (top < 2) {
                fout << "ERROR: invalid expression\n";
                inRaManHinh();  // DA SUA
                return 0;
            }
            long long b = stackValues[--top], a = stackValues[--top], result = 0;
            if (token == "/" && b == 0) {
                fout << "ERROR: division by zero\n";
                inRaManHinh();  // DA SUA
                return 0;
            }
            bool ok = false;
            if (token == "+") ok = addSafe(a, b, result);
            else if (token == "-") ok = subSafe(a, b, result);
            else if (token == "*") ok = mulSafe(a, b, result);
            else if (token == "/") {
                if (a != LLONG_MIN || b != -1) { result = a / b; ok = true; }
            } else ok = powSafe(a, b, result);
            if (!ok) {
                fout << "ERROR: invalid expression\n";
                inRaManHinh();  // DA SUA
                return 0;
            }
            stackValues[top++] = result;
            ostringstream step;
            step << a << ' ' << token << ' ' << b << " = " << result;
            note = step.str();
        } else {
            fout << "ERROR: invalid expression\n";
            inRaManHinh();      // DA SUA
            return 0;
        }
        if (traceSteps) showValueStep(token, note);
    }
    if (top != 1) fout << "ERROR: invalid expression\n";
    else {
        if (traceSteps) fout << "KET QUA: ";
        fout << stackValues[0] << '\n';
    }
    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}
