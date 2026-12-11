// Lab Activity 3 — Compound propositions with three variables
// Rosen, Discrete Mathematics and Its Applications, 8th ed., Chapter 1.
// Build: g++ -std=c++17 -Wall -Wextra Lab1-2.cpp -o Lab1-2

#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

void reportClassification(const string& name, bool hasTrue, bool hasFalse) {
    cout << name << ": ";
    if (hasTrue && !hasFalse) {
        cout << "tautology";
    } else if (!hasTrue && hasFalse) {
        cout << "contradiction";
    } else {
        cout << "contingency";
    }
    cout << " (has true row: " << (hasTrue ? "yes" : "no")
         << ", has false row: " << (hasFalse ? "yes" : "no") << ")\n";
}

int main() {
    cout << "Lab Activity 3 - Compound propositions with three variables\n\n";
    cout << setw(3) << "p" << setw(3) << "q" << setw(3) << "r" << " | "
         << setw(6) << "p&&q" << setw(4) << "!r" << setw(14) << "(p&&q)||!r"
         << setw(9) << "!(p||q)" << setw(11) << "(p&&q)->r" << '\n';

    bool expr1True = false, expr1False = false;
    bool expr3True = false, expr3False = false;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool expr1 = (p && q) || !r;
                bool expr2 = !(p || q);
                bool expr3 = implies(p && q, r);

                expr1True = expr1True || expr1;
                expr1False = expr1False || !expr1;
                expr3True = expr3True || expr3;
                expr3False = expr3False || !expr3;

                cout << setw(3) << tf(p) << setw(3) << tf(q) << setw(3) << tf(r)
                     << " | " << setw(6) << tf(p && q) << setw(4) << tf(!r)
                     << setw(14) << tf(expr1) << setw(9) << tf(expr2)
                     << setw(11) << tf(expr3) << '\n';
            }
        }
    }

    cout << '\n';
    reportClassification("(p && q) || !r", expr1True, expr1False);
    reportClassification("(p && q) -> r", expr3True, expr3False);
    return 0;
}
