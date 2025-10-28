#include <iostream>

constexpr int d_max = 10;
constexpr int a_b_max = 1'000'000'000;

int main() {
  std::ios::sync_with_stdio(false);  // faster i/o
  std::cin.tie(nullptr);

  int d, a, b, pot;
  std::cin >> d;

  while (d--) {
    std::cin >> a >> b;
    switch (a % 10) {
      case 0:
        std::cout << "0\n";
        break;
      case 1:
        std::cout << "1\n";
        break;
      case 2: {
        const char seq[] = "2486";
        std::cout << seq[(b-1)%4] << '\n';
        break;
      }
      case 3: {
        const char seq[] = "3971";
        std::cout << seq[(b-1)%4] << '\n';
        break;
      }
      case 4: {
        const char seq[] = "46";
        std::cout << seq[(b-1)%2] << '\n';
        break;
      }
      case 5:
        std::cout << "5\n";
        break;
      case 6:
        std::cout << "6\n";
        break;
      case 7: {
        const char seq[] = "7931";
        std::cout << seq[(b-1)%4] << '\n';
        break;
      }
      case 8: {
        const char seq[] = "8426";
        std::cout << seq[(b-1)%4] << '\n';
        break;
      }
      case 9: {
        const char seq[] = "91";
        std::cout << seq[(b-1)%2] << '\n';
        break;
      }
    }
  }

  return 0;
}