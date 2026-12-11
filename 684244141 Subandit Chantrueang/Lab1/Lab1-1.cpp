// Lab Activity 1 — Fundamental connectives
// Rosen, Discrete Mathematics and Its Applications, 8th ed., Chapter 1.
// Build: g++ -std=c++17 -Wall -Wextra Lab1-1.cpp -o Lab1-1

#include <initializer_list>
#include <iomanip>
#include <iostream>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

int main() {
    cout << "Lab Activity 1 - Fundamental connectives\n\n";
    cout << setw(3) << "p" << setw(3) << "q"
         << setw(5) << "!p" << setw(5) << "!q"
         << setw(6) << "AND" << setw(5) << "OR" << setw(6) << "XOR"
         << setw(7) << "p->q" << setw(8) << "p<->q"
         << setw(6) << "NAND" << setw(6) << "NOR" << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            cout << setw(3) << tf(p) << setw(3) << tf(q)
                 << setw(5) << tf(!p) << setw(5) << tf(!q)
                 << setw(6) << tf(p && q) << setw(5) << tf(p || q)
                 << setw(6) << tf(p != q)
                 << setw(7) << tf(implies(p, q)) << setw(8) << tf(p == q)
                 << setw(6) << tf(!(p && q)) << setw(6) << tf(!(p || q))
                 << '\n';
        }
    }
    return 0;
}
