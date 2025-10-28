#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <filesystem>

void generate_test_file(const std::string& filepath, int cases, int max_length) {
  std::ofstream file(filepath);
  if (!file.is_open()) {
	std::cerr << "Failed to open file: " << filepath << std::endl;
	return;
  }

  // Set up random generators
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> length_dist(1, max_length);  // Random length between 1 and max_length
  std::uniform_int_distribution<> char_dist(0, 25);  // For characters 'a' to 'z'

  file << cases << '\n';  // Write number of cases

  for (int i = 0; i < cases; ++i) {
	// Randomly determine lengths of u and v
	int n = length_dist(gen);
	int m = length_dist(gen);

	// Generate random strings u and v
	std::string u, v;
	for (int j = 0; j < n; ++j) {
	  u += 'a' + char_dist(gen);
	}
	for (int j = 0; j < m; ++j) {
	  v += 'a' + char_dist(gen);
	}

	// Write to file in the specified format
	file << n << '\n' << u << '\n' << m << '\n' << v << '\n';
  }

  file.close();
}

int main(int argc, char* argv[]) {
  if (argc != 3) {
	std::cerr << "Usage: " << argv[0] << " <output_directory> <number_of_tests>" << std::endl;
	return 1;
  }

  std::string output_dir = argv[1];
  int num_tests = std::stoi(argv[2]);
  int max_length = 1000;  // Maximum length for strings u and v, can be adjusted

  // Create directory if it doesn't exist
  std::filesystem::create_directories(output_dir);

  // Generate test files
  for (int i = 1; i <= num_tests; ++i) {
	std::string filepath = output_dir + std::to_string(i) + ".in";
	int cases = 1 + (i % 10);  // Varying D between 1 and 10 for diversity
	generate_test_file(filepath, cases, max_length);
	std::cout << "Generated: " << filepath << std::endl;
  }

  return 0;
}
