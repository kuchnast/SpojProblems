#include <iostream>
#include <algorithm>
#include <cstdint>
#include <array>
#include <cstring>

static constexpr int l_chars_max = 1000;

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int d;
  size_t n, m;
  std::string u, v;
  u.reserve(l_chars_max);
  v.reserve(l_chars_max);
  uint16_t uvMatrix[l_chars_max + 1][2];
  std::memset(uvMatrix, 0, (l_chars_max + 1) * 2 * sizeof(uint16_t));

  std::cin >> d;
  for (int i = 0; i < d - 1; ++i)
  {
	std::cin >> n >> u >> m >> v;

	for (int n_it = 1; n_it <= n; ++n_it)
	{
	  if(n_it % 2)
	  {
		for (int m_it = 1; m_it <= m; ++m_it)
		{
		  if(u[n_it - 1] == v[m_it - 1])
			uvMatrix[m_it][1] = uvMatrix[m_it - 1][0] + 1;
		  else
			uvMatrix[m_it][1] = std::max(uvMatrix[m_it - 1][1], uvMatrix[m_it][0]);
		}
	  }
	  else
	  {
		for (int m_it = 1; m_it <= m; ++m_it)
		{
		  if(u[n_it - 1] == v[m_it - 1])
			uvMatrix[m_it][0] = uvMatrix[m_it - 1][1] + 1;
		  else
			uvMatrix[m_it][0] = std::max(uvMatrix[m_it - 1][0], uvMatrix[m_it][1]);
	  	}
	  }
	}

	if(n % 2)
	  std::cout << uvMatrix[m][1] << '\n';
	else
	  std::cout << uvMatrix[m][0] << '\n';

	std::memset(uvMatrix, 0, (m + 1) * 2 * sizeof(uint16_t));
  }

  {
	std::cin >> n >> u >> m >> v;

	for (int n_it = 1; n_it <= n; ++n_it)
	{
	  if(n_it % 2)
	  {
		for (int m_it = 1; m_it <= m; ++m_it)
		{
		  if(u[n_it - 1] == v[m_it - 1])
			uvMatrix[m_it][1] = uvMatrix[m_it - 1][0] + 1;
		  else
			uvMatrix[m_it][1] = std::max(uvMatrix[m_it - 1][1], uvMatrix[m_it][0]);
		}
	  }
	  else
	  {
		for (int m_it = 1; m_it <= m; ++m_it)
		{
		  if(u[n_it - 1] == v[m_it - 1])
			uvMatrix[m_it][0] = uvMatrix[m_it - 1][1] + 1;
		  else
			uvMatrix[m_it][0] = std::max(uvMatrix[m_it - 1][0], uvMatrix[m_it][1]);
		}
	  }
	}

	if(n % 2)
	  std::cout << uvMatrix[m][1] << '\n';
	else
	  std::cout << uvMatrix[m][0] << '\n';
  }

  return 0;
}
