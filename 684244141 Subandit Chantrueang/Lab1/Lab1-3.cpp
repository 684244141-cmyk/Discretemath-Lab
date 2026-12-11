// Lab Activity 4 — Logical equivalences (exhaustive verification)
// Rosen, Discrete Mathematics and Its Applications, 8th ed., Chapter 1.
// Build: g++ -std=c++17 -Wall -Wextra Lab-3.cpp -o Lab-3

#include <functional>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

bool g_allOk = true;

void verify2(const string& title,
             const function<bool(bool, bool)>& lhs,
             const function<bool(bool, bool)>& rhs) {
    cout << "\n" << title << '\n';
    cout << setw(3) << "p" << setw(3) << "q" << " | "
         << setw(4) << "LHS" << setw(4) << "RHS" << setw(7) << "Equal" << '\n';
    bool ok = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            bool l = lhs(p, q);
            bool r = rhs(p, q);
            cout << setw(3) << tf(p) << setw(3) << tf(q) << " | "
                 << setw(4) << tf(l) << setw(4) << tf(r)
                 << setw(7) << (l == r ? "yes" : "NO") << '\n';
            ok = ok && (l == r);
        }
    }
    cout << "  Equivalent: " << (ok ? "yes" : "NO") << '\n';
    g_allOk = g_allOk && ok;
}

void verify3(const string& title,
             const function<bool(bool, bool, bool)>& lhs,
             const function<bool(bool, bool, bool)>& rhs) {
    cout << "\n" << title << '\n';
    cout << setw(3) << "p" << setw(3) << "q" << setw(3) << "r" << " | "
         << setw(4) << "LHS" << setw(4) << "RHS" << setw(7) << "Equal" << '\n';
    bool ok = true;
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool l = lhs(p, q, r);
                bool rr = rhs(p, q, r);
                cout << setw(3) << tf(p) << setw(3) << tf(q) << setw(3) << tf(r)
                     << " | " << setw(4) << tf(l) << setw(4) << tf(rr)
                     << setw(7) << (l == rr ? "yes" : "NO") << '\n';
                ok = ok && (l == rr);
            }
        }
    }
    cout << "  Equivalent: " << (ok ? "yes" : "NO") << '\n';
    g_allOk = g_allOk && ok;
}

int main() {
    cout << "Lab Activity 4 - Logical equivalences (exhaustive verification)\n";

    verify2("Identity: p AND T = p",
            [](bool p, bool) { return p && true; },
            [](bool p, bool) { return p; });
    verify2("Identity: p OR F = p",
            [](bool p, bool) { return p || false; },
            [](bool p, bool) { return p; });

    verify2("Domination: p OR T = T",
            [](bool p, bool) { return p || true; },
            [](bool, bool) { return true; });
    verify2("Domination: p AND F = F",
            [](bool p, bool) { return p && false; },
            [](bool, bool) { return false; });

    verify2("Idempotent: p AND p = p",
            [](bool p, bool) { return p && p; },
            [](bool p, bool) { return p; });
    verify2("Idempotent: p OR p = p",
            [](bool p, bool) { return p || p; },
            [](bool p, bool) { return p; });

    verify2("Double negation: NOT NOT p = p",
            [](bool p, bool) { return !!p; },
            [](bool p, bool) { return p; });

    verify2("Commutative: p AND q = q AND p",
            [](bool p, bool q) { return p && q; },
            [](bool p, bool q) { return q && p; });
    verify2("Commutative: p OR q = q OR p",
            [](bool p, bool q) { return p || q; },
            [](bool p, bool q) { return q || p; });

    verify3("Associative: (p AND q) AND r = p AND (q AND r)",
            [](bool p, bool q, bool r) { return (p && q) && r; },
            [](bool p, bool q, bool r) { return p && (q && r); });
    verify3("Associative: (p OR q) OR r = p OR (q OR r)",
            [](bool p, bool q, bool r) { return (p || q) || r; },
            [](bool p, bool q, bool r) { return p || (q || r); });

    verify3("Distributive: p AND (q OR r) = (p AND q) OR (p AND r)",
            [](bool p, bool q, bool r) { return p && (q || r); },
            [](bool p, bool q, bool r) { return (p && q) || (p && r); });
    verify3("Distributive: p OR (q AND r) = (p OR q) AND (p OR r)",
            [](bool p, bool q, bool r) { return p || (q && r); },
            [](bool p, bool q, bool r) { return (p || q) && (p || r); });

    verify2("De Morgan: NOT (p AND q) = (NOT p) OR (NOT q)",
            [](bool p, bool q) { return !(p && q); },
            [](bool p, bool q) { return !p || !q; });
    verify2("De Morgan: NOT (p OR q) = (NOT p) AND (NOT q)",
            [](bool p, bool q) { return !(p || q); },
            [](bool p, bool q) { return !p && !q; });

    verify2("Absorption: p OR (p AND q) = p",
            [](bool p, bool q) { return p || (p && q); },
            [](bool p, bool) { return p; });
    verify2("Absorption: p AND (p OR q) = p",
            [](bool p, bool q) { return p && (p || q); },
            [](bool p, bool) { return p; });

    verify2("Negation: p OR (NOT p) = T",
            [](bool p, bool) { return p || !p; },
            [](bool, bool) { return true; });
    verify2("Negation: p AND (NOT p) = F",
            [](bool p, bool) { return p && !p; },
            [](bool, bool) { return false; });

    verify2("Implication: p -> q = (NOT p) OR q",
            [](bool p, bool q) { return implies(p, q); },
            [](bool p, bool q) { return !p || q; });
    verify2("Implication: NOT (p -> q) = p AND (NOT q)",
            [](bool p, bool q) { return !implies(p, q); },
            [](bool p, bool q) { return p && !q; });

    verify2("Contraposition: p -> q = (NOT q) -> (NOT p)",
            [](bool p, bool q) { return implies(p, q); },
            [](bool p, bool q) { return implies(!q, !p); });

    verify2("Biconditional: p <-> q = (p -> q) AND (q -> p)",
            [](bool p, bool q) { return p == q; },
            [](bool p, bool q) { return implies(p, q) && implies(q, p); });
    verify2("Biconditional: p <-> q = (p AND q) OR (NOT p AND NOT q)",
            [](bool p, bool q) { return p == q; },
            [](bool p, bool q) { return (p && q) || (!p && !q); });

    verify2("XOR: p XOR q = (p OR q) AND NOT (p AND q)",
            [](bool p, bool q) { return p != q; },
            [](bool p, bool q) { return (p || q) && !(p && q); });
    verify2("XOR: p XOR q = NOT (p <-> q)",
            [](bool p, bool q) { return p != q; },
            [](bool p, bool q) { return !(p == q); });

    cout << "\nAll equivalence checks passed: " << (g_allOk ? "yes" : "NO") << '\n';
    return g_allOk ? 0 : 1;
}
