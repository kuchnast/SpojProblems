#include <iostream>

constexpr int min_num = 1;
constexpr int max_num = 10000;
constexpr const char* is_prime_msg = "TAK";
constexpr const char* is_not_prime_msg = "NIE";

int main() {
  std::ios::sync_with_stdio(false);  // faster i/o
  std::cin.tie(nullptr);

  int n, l;
  std::cin >> n;

  while (n--) {
    std::cin >> l;

    if (l < 2) {
      std::cout << is_not_prime_msg << '\n';
      continue;
    }

    if (l == 2) {
      std::cout << is_prime_msg << '\n';
      continue;
    }

    if (l % 2 == 0) {
      std::cout << is_not_prime_msg << '\n';
      continue;
    }

    bool is_prime = true;
    for (int i = 3; i * i <= l; i+=2) {
      if (l % i == 0) {
        is_prime = false;
        break;
      }
    }

      std::cout << (is_prime ? is_prime_msg : is_not_prime_msg) << '\n';
  }

  return 0;
}