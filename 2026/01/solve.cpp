#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <map>

#define EXAMPLE 0
#define PUZZLE 1

std::vector<std::string> read_input(int what) {
	const char* infile = (what == EXAMPLE) ? "example.txt" : "puzzle.txt";
	std::ifstream f(infile);
	if (!f) {
		std::cerr << "cannot open " << infile << "\n";
		std::exit(1);
	}
	std::vector<std::string> lines;
	std::string line;
	while (std::getline(f, line)) lines.push_back(line);
	return lines;
}

int main(int argc, char** argv) {
	if (argc < 2) {
		std::cout << "execute ./a.out #file : where #file is 0 for example.txt and 1 for puzzle.txt" << "\n";
		return 1;
	}
	std::vector<std::string> input = read_input(std::atoi(argv[1]));


	std::map<int, int> value_presence_map;
	for (auto& line : input){
		if (line.empty()) continue;
		int val = std::stoi(line);
		if (!value_presence_map.count(val)) {
			value_presence_map[val]=1;
		} else {
			value_presence_map[val]+=1;
		}
	}

	// (count, value) pairs; ties broken by smaller value
	std::vector<std::pair<int, int>> by_count;
	for (auto& kv : value_presence_map) by_count.push_back({kv.second, kv.first});

	size_t n = std::min<size_t>(3, by_count.size());

	// 3 most frequent
	std::sort(by_count.begin(), by_count.end(), [](auto& a, auto& b) {
		return a.first != b.first ? a.first > b.first : a.second < b.second;
	});
	long long prod = 1;
	for (size_t i = 0; i < n; i++) {
		std::cout << by_count[i].second << " : " << by_count[i].first << "\n";
		prod *= by_count[i].second;
	}
	std::cout << "Answer: " << prod << "\n";

	// 3 least frequent
	std::sort(by_count.begin(), by_count.end(), [](auto& a, auto& b) {
		return a.first != b.first ? a.first < b.first : a.second < b.second;
	});
	prod = 1;
	for (size_t i = 0; i < n; i++) {
		std::cout << by_count[i].second << " : " << by_count[i].first << "\n";
		prod *= by_count[i].second;
	}
	std::cout << "Answer: " << prod << "\n";
	return 0;
}
