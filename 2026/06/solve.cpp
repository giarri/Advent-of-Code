#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "strtk.hpp"

using Connections = std::vector<std::tuple<int>>

// Reads puzzle input from example.txt or puzzle.txt.
class InputReader {
public:
	enum class Source { Example = 0, Puzzle = 1 };

	explicit InputReader(Source source)
		: path_(source == Source::Example ? "example.txt" : "puzzle.txt") {}

	Connections lines() const {
		std::ifstream f(path_);
		if (!f) {
			std::cerr << "cannot open " << path_ << "\n";
			std::exit(1);
		}
		Connections out;
        out.reserve(7);
		std::string line;
		while (std::getline(f, line))
        {

            std::
            out.push_back(line);
        }
		return out;
	}

private:
	 char* path_;
};

class Solver {
public:
	explicit Solver() : a_(a) {}
	virtual ~Solver() = default;
	virtual size_t solve(const std::string& program) const = 0;

protected:
	auto a_;
};

// Part 1: 
class SimpleGridSolver : public Solver {
public:
	using Solver::Solver;
	size_t solve(const std::string& program) const override {
		return 0;
	}
};

// Part 2: 
class FurthestSolver : public Solver {
public:
	using Solver::Solver;
	size_t solve(const std::string& program) const override {
		return 0;
	}
};

int main(int argc, char** argv) {
	if (argc < 2) {
		std::cout << "execute ./a.out #file : where #file is 0 for example.txt and 1 for puzzle.txt" << "\n";
		return 1;
	}
	auto source = static_cast<InputReader::Source>(std::atoi(argv[1]));
	std::vector<int>  a = InputReader(source).lines();
	SimpleGridSolver part1(a);
	BSolver part2(a);

	std::cout << "Answer: " << part1.solve(program) << "\n";
	std::cout << "Answer: " << part2.solve(program) << "\n";
	return 0;
}
