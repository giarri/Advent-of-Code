#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Reads puzzle input from example.txt or puzzle.txt.
class InputReader {
public:
	enum class Source { Example = 0, Puzzle = 1 };

	explicit InputReader(Source source)
		: path_(source == Source::Example ? "example.txt" : "puzzle.txt") {}

	std::vector<std::string> lines() const {
		std::ifstream f(path_);
		if (!f) {
			std::cerr << "cannot open " << path_ << "\n";
			std::exit(1);
		}
		std::vector<std::string> out;
		std::string line;
		while (std::getline(f, line)) out.push_back(line);
		return out;
	}

private:
	const char* path_;
};
//
// Common interface: a strategy that turns a program into a step count.
class Solver {
public:
	//explicit Solver() : ring_(ring) {}
	virtual ~Solver() = default;
	//virtual size_t solve(const std::string& program) const = 0;

protected:
	const int i;
};

// Part 1: 
class InOrderSolver : public Solver {
public:
	using Solver::Solver;

};

// Part 2: 
class FurthestSolver : public Solver {
public:
	FurthestSolver(const ColorRing& ring, std::string order = "rvbgyo")
		: Solver(ring), order_(std::move(order)) {}

	size_t solve(const std::string& program) const override {
		size_t steps = 0;
		char current = 'r';
		for (char c : order_) {
			auto count = std::count(program.begin(), program.end(), c);
			if (count < 1) continue;
			steps += ring_.distance(current, c);
			steps += (count - 1) * ring_.size();
			current = c;
		}
		return steps;
	}

private:
	std::string order_;
};

int main(int argc, char** argv) {
	if (argc < 2) {
		std::cout << "execute ./a.out #file : where #file is 0 for example.txt and 1 for puzzle.txt" << "\n";
		return 1;
	}
	auto source = static_cast<InputReader::Source>(std::atoi(argv[1]));
	std::vector<>  a;
	std::string program = InputReader(source).lines()[0];

	int ring;
	Solver part1(ring);
	Solver part2(ring);

	std::cout << "Answer: " << part1.solve(program) << "\n";
	std::cout << "Answer: " << part2.solve(program) << "\n";
	return 0;
}
