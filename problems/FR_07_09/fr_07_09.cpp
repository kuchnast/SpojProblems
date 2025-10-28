#include <bits/stdc++.h>
#include <limits>

constexpr unsigned long long max_factorial = 20;

struct LookUpTable
{
    constexpr LookUpTable() : arr{} , multiplication_max_factorial_limit{}{
        unsigned long long i = 1;
        arr[0] = 1;
        do {
            arr[i] = arr[i - 1] * i;
            ++i;
        }
        while (std::numeric_limits<unsigned long long>::max() / i >= arr[i - 1]);

        multiplication_max_factorial_limit = std::numeric_limits<unsigned long long>::max() / arr[max_factorial];
    }

    std::array<unsigned long long, max_factorial + 1> arr;
    unsigned long long multiplication_max_factorial_limit;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    auto lut = LookUpTable();

    int t;
    std::cin >> t;

    while (t--) {
        unsigned long long a;
        std::cin >> a;

        if (!a) {
            std::cout << "0\n";
            continue;
        }

        std::array<unsigned int, max_factorial + 1> rep{};

        int pos = max_factorial;
        while (a) {
            if (lut.arr[pos] > a) {
                --pos;
                if (pos <= 0)
                    break;
                continue;
            }

            for (auto i = (pos == max_factorial ? lut.multiplication_max_factorial_limit : pos); i > 0 ; --i) {
                if (i*lut.arr[pos] <= a) {
                    rep[pos] = i;
                    a -= i*lut.arr[pos--];
                    break;
                }
            }
        }

        std::string solution;
        for (auto rep_it = rep.crbegin(); rep_it != rep.crend(); ++rep_it)
        {
            if (!solution.empty() || *rep_it) {
                if (*rep_it < 10)
                    solution.push_back(static_cast<char>('0' + *rep_it));
                else
                    solution.push_back(static_cast<char>('A' + *rep_it - 10));
            }
        }
        solution.pop_back();
        std::cout << solution << '\n';
    }
    return 0;
}
