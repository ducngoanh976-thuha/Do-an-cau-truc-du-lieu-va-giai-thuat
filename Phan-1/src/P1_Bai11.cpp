#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cctype>
#include <algorithm>
using namespace std;

ofstream fout;

char opStack[100005];
int top = 0;
bool traceSteps = false;
int buoc = 0;
int rongToken, rongStack;

void showTokenStep(const string& token, const string& result) {
    string nganXep = "";
    for (int j = 0; j < top; j++) {
        if (j > 0) nganXep += ' ';
        nganXep += opStack[j];
    }
    fout << left << setw(8) << ++buoc << setw(rongToken) << token
         << setw(rongStack) << (nganXep.empty() ? "Rong" : nganXep)
         << (result.empty() ? "Rong" : result) << '\n';
}

bool isOperandChar(char ch) {
    unsigned char c = (unsigned char)ch;
    return isalnum(c) || c == '_';
}
bool isDigit(char ch) { return isdigit((unsigned char)ch) != 0; }
bool isOperator(char c) { return c == '+' || c == '-' || c == '*' || c == '/' || c == '^'; }
int priority(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}
void append(string& result, string token) {
    if (!result.empty()) result += ' ';
    result += token;
}

bool infixToPostfix(const string& s, string& result) {
    top = 0;
    bool needOperand = true;
    for (size_t i = 0; i < s.size();) {
        char c = s[i];
        if (isspace((unsigned char)c)) { ++i; continue; }
        string token(1, c);
        if (isOperandChar(c)) {
            if (!needOperand) return false; // Hai toan hang lien nhau.
            size_t start = i;
            bool number = isDigit(c);
            while (i < s.size() && isOperandChar(s[i])) {
                if (number && !isDigit(s[i])) return false;
                ++i;
            }
            token = s.substr(start, i - start);
            append(result, token);
            needOperand = false;
        } else if (c == '(') {
            if (!needOperand) return false;
            opStack[top++] = c;
            ++i;
        } else if (c == ')') {
            if (needOperand) return false;
            while (top > 0 && opStack[top - 1] != '(')
                append(result, string(1, opStack[--top]));
            if (top == 0) return false;
            --top; // Bo dau '('.
            needOperand = false;
            ++i;
        } else if (isOperator(c)) {
            if (needOperand) return false; // Khong ho tro toan tu mot ngoi.
            while (top > 0 && opStack[top - 1] != '(' &&
                   (priority(opStack[top - 1]) > priority(c) ||
                    (priority(opStack[top - 1]) == priority(c) && c != '^')))
                append(result, string(1, opStack[--top]));
            opStack[top++] = c;
            needOperand = true;
            ++i;
        } else return false;
        if (traceSteps) showTokenStep(token, result);
    }
    if (needOperand) return false;
    while (top > 0) {
        char c = opStack[--top];
        if (c == '(') return false;
        append(result, string(1, c));
    }
    if (traceSteps) showTokenStep("(het)", result);
    return true;
}

// MOI THEM: in noi dung file ket qua ra man hinh
void inRaManHinh() {
    fout.close();
    ifstream f("outtest11.txt");
    cout << f.rdbuf();
}

int main() {
    ifstream fin("intest11.txt");
    fout.open("outtest11.txt");

    if (!fin.is_open() || !fout.is_open()) {
        cout << "Khong mo duoc file!";
        return 1;
    }

    string s, result;
    if (!getline(fin, s)) {
        fout << "ERROR\n";
        inRaManHinh();          // DA SUA
        return 0;
    }
    traceSteps = s.size() <= 100;
    if (traceSteps) {
        rongToken = max(12, (int)s.size() + 2);
        rongStack = max(20, (int)s.size() * 2 + 2);
        fout << "CAC BUOC CHUYEN TRUNG TO SANG HAU TO\n\n";
        fout << left << setw(8) << "LAN" << setw(rongToken) << "TOKEN"
             << setw(rongStack) << "NGAN XEP" << "HAU TO\n";
        fout << string(25 + rongToken + rongStack, '-') << '\n';
    }
    if (s.size() > 100000 || !infixToPostfix(s, result))
        fout << "ERROR\n";
    else {
        if (traceSteps) fout << "KET QUA: ";
        fout << result << '\n';
    }
    fin.close();
    inRaManHinh();              // DA SUA
    return 0;
}

