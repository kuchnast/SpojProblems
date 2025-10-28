#include <iostream>

constexpr int d_max = 30;
constexpr int n_max = 1'000'000'000;

constexpr int factorial(int n) {
    return n <= 1 ? 1 : (n * factorial(n - 1));
}

struct LookUpTable
{
  constexpr LookUpTable() : arr{} {
    for (auto i = 0; i < 10; ++i) {
      auto tmp = factorial(i) % 100;
      tmp < 10 ? arr[i][0] = '0' : arr[i][0] = static_cast<char>('0' + (tmp - tmp % 10) / 10);
      arr[i][1] = ' ';
      arr[i][2] = static_cast<char>('0' + tmp % 10);
    }
  }

  char arr[10][4];
};

int main() {
  std::ios::sync_with_stdio(false);  // faster i/o
  std::cin.tie(nullptr);

  constexpr auto lut = LookUpTable();
  int d, n;
  std::cin >> d;

  while (d--) {
    std::cin >> n;
    n < 10 ? std::cout << lut.arr[n] << '\n' : std::cout << "0 0\n";
  }

  return 0;
}