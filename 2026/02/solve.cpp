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

// Circular color wheel. Knows distances between colors, nothing else.
class ColorRing {
public:
	explicit ColorRing(std::string colors = "roygbv") : colors_(std::move(colors)) {}

	size_t size() const { return colors_.size(); }

	size_t indexOf(char c) const { return colors_.find(c); }

	// Steps going forward from one color to the next occurrence of another.
	// Same color means a full lap.
	size_t distance(char from, char to) const {
		size_t d = (indexOf(to) + size() - indexOf(from)) % size();
		return d == 0 ? size() : d;
	}

private:
	std::string colors_;
};

// Common interface: a strategy that turns a program into a step count.
class Solver {
public:
	explicit Solver(const ColorRing& ring) : ring_(ring) {}
	virtual ~Solver() = default;
	virtual size_t solve(const std::string& program) const = 0;

protected:
	const ColorRing& ring_;
};

// Part 1: visit colors in the order given, starting at the first ring color.
class InOrderSolver : public Solver {
public:
	using Solver::Solver;

	size_t solve(const std::string& program) const override {
		size_t steps = 0;
		char current = 'r';
		for (char c : program) {
			steps += ring_.distance(current, c);
			current = c;
		}
		return steps;
	}
};

// Part 2: rearrange so the walk goes the furthest.
// Visit each used color once in a fixed order, then burn full laps on repeats.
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
	std::string program = InputReader(source).lines()[0];

	ColorRing ring;
	InOrderSolver part1(ring);
	FurthestSolver part2(ring);

	std::cout << "Answer: " << part1.solve(program) << "\n";
	std::cout << "Answer: " << part2.solve(program) << "\n";
	return 0;
}
