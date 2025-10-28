#include <cmath>
#include <iostream>

long double g_val(long double theta, long double A, long double B, long double C, long double D) {
    long double c = cosl(theta), s = sinl(theta);
    return std::max((C * c + D * s) / A, (C * s + D * c) / B);
}

bool fits_rotated(long double A, long double B, long double C, long double D) {
    // minimalize g(theta) in [0, pi/2] (ternary search)
    long double l = 0.0L, r = M_PI_2;
    for (int it = 0; it < 200; ++it) {
        long double m1 = l + (r - l) / 3.0L;
        long double m2 = r - (r - l) / 3.0L;
        long double f1 = g_val(m1, A, B, C, D);
        long double f2 = g_val(m2, A, B, C, D);
        if (f1 < 1.0L + 1e-12L || f2 < 1.0L + 1e-12L) {
            return true;
        }
        if (f1 > f2)
            l = m1;
        else
            r = m2;
    }
    return false;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    std::cin >> T;

    while (T--) {
        int a, b, c, d;
        std::cin >> a >> b >> c >> d;
        if (std::min(a, b) > std::min(c, d) && std::max(a, b) > std::max(c, d)) {
            std::cout << "TAK\n";
            continue;
        }

        if ((c > a && d > a) || (c > b && d > b)) {
            std::cout << "NIE\n";
            continue;
        }

        long double A = a, B = b, C = c, D = d;

        long double diag = sqrtl(A*A + B*B);
        if (C > diag || D > diag) {
            std::cout << "NIE\n";
            continue;
        }

        fits_rotated(A, B, C, D) || fits_rotated(A, B, D, C) ?
            std::cout << "TAK\n" : std::cout << "NIE\n";
    }
    return 0;
}
