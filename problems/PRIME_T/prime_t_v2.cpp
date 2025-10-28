#include <array>
#include <iostream>
#include <utility>
#include <cstdio>

constexpr int MAX_NUM = 10000;

constexpr const char* YES = "TAK\n";
constexpr const char* NO  = "NIE\n";

constexpr bool is_prime(int n, int i = 2) {
  return (n < 2) ? false :
         (i * i > n) ? true :
         (n % i == 0) ? false :
         is_prime(n, i + 1);
}

template<std::size_t... I>
constexpr std::array<bool, sizeof...(I)> make_prime_table(std::index_sequence<I...>) {
  return {{ is_prime(static_cast<int>(I))... }};
}

constexpr auto primes = make_prime_table(std::make_index_sequence<MAX_NUM + 1>{});

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  if (!(std::cin >> n)) return 0;

  static char out[4000000];
  char* ptr = out;

  for (int i = 0; i < n; ++i) {
    int x;
    std::cin >> x;
    const char* res = primes[x] ? YES : NO;
    while (*res) *ptr++ = *res++;
  }

  std::fwrite(out, 1, ptr - out, stdout);
  return 0;
}
