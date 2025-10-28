#include <algorithm>
#include <iostream>
#include <vector>

static constexpr int l_chars_max = 1000;

int main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int d;
  size_t n, m;
  std::string u, v;
  u.reserve(l_chars_max);
  v.reserve(l_chars_max);

  std::cin >> d;
  for (int i = 0; i < d; ++i)
  {
	std::cin >> n >> u >> m >> v;
	std::vector<std::vector<int>> uvMatrix(m + 1, std::vector<int>(n + 1));

	for (int n_it = 1; n_it <= n; ++n_it)
	{
	  for (int m_it = 1; m_it <= m; ++m_it)
	  {
		if(u[n_it - 1] == v[m_it - 1])
		{
		  uvMatrix[m_it][n_it] = uvMatrix[m_it - 1][n_it - 1] + 1;
		}
		else
		{
		  uvMatrix[m_it][n_it] = std::max(uvMatrix[m_it - 1][n_it], uvMatrix[m_it][n_it - 1]);
		}
	  }
	}

	std::cout << uvMatrix[m][n] << '\n';

	u.clear();
	v.clear();
	n = m = 0;
  }

  return 0;
}
