#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <set>

template <typename T>
using Grid = std::vector<std::vector<T>>;

// Reads puzzle input from example.txt or puzzle.txt.
class InputReader {
public:
	enum class Source { Example = 0, Puzzle = 1 };

	explicit InputReader(Source source)
		: path_(source == Source::Example ? "example.txt" : "puzzle.txt") {}

	Grid<char> cell() const {
		std::ifstream f(path_);
		if (!f) {
			std::cerr << "cannot open " << path_ << "\n";
			std::exit(1);
		}
		Grid<char> out;
		std::string line;
		while (std::getline(f, line)){
			std::vector<char> vect;
			for (char c:line)
				vect.push_back(c);
			out.push_back(vect);
		}
		return out;
	}

private:
	const char* path_;
};

class Solver {
public:
	using CoordPair = std::pair<int, int>;
	explicit Solver(const Grid<char>& grid) : grid_(grid), N_(grid_.size()) {
		if (grid_.size() != grid_[0].size())
			std::cerr << "Expected a square input grid, not squared found instead!\n";
		for (int i=0; i<N_; i++)
			for (int j=0; j<N_; j++)
				if (grid_[i][j]=='#') {
					T_.insert({i,j});
				}
	}
	virtual ~Solver() = default;
	virtual size_t solve() const = 0;
protected:
	const Grid<char> grid_;
	const int N_;

	std::set<CoordPair> T_;
	bool trees_(CoordPair p) const {
	    auto [r,c] = p;
	    return (r >= 0 && 
		    r < (int)grid_.size() &&
		    c >= 0 &&
		    c < (int)grid_[r].size() &&
		    grid_[r][c] == '#');
	}

};

// Part 1: 
class StraightSolver : public Solver {
public:
	using Solver::Solver;
	size_t solve() const override {
		int n_squares = 0;
		for (auto [i,j] : T_) {
			int limit = std::max(N_-j, N_-i);
			for (int a=1; a<limit; a++) {
				 CoordPair p2 = {i+a, j};
				 CoordPair p3 = {i+a, j+a};
				 CoordPair p4 = {i, j+a};
				 if    (trees_(p2) &&
					trees_(p3) &&
					trees_(p4))
					 n_squares+=1;
			}
		}
		return n_squares;
	}

};

// Part 2: 
class T_iltedSolver : public Solver {
public:
	using Solver::Solver;
	size_t solve() const override {
		int n_squares = 0;
		for (auto [i,j] : T_) {
			for (int a=1; a<N_; a++)
			    for (int b=0; b<N_; b++) {
				 CoordPair p2 = {i+a, j+b};
				 CoordPair p3 = {i+a-b, j+a+b};
				 CoordPair p4 = {i-b, j+a};
				 if    (trees_(p2)&&
					trees_(p3)&&
					trees_(p4))
					 n_squares+=1;
			}
		}
		return n_squares;
	}
};

int main(int argc, char** argv) {
	if (argc < 2) {
		std::cout << "execute ./a.out #file : where #file is 0 for example.txt and 1 for puzzle.txt" << "\n";
		return 1;
	}
	auto source = static_cast<InputReader::Source>(std::atoi(argv[1]));
	Grid<char> grid = InputReader(source).cell();
	StraightSolver part1(grid);
	T_iltedSolver part2(grid);

	std::cout << "Answer: " << part1.solve() << "\n";
	std::cout << "Answer: " << part2.solve() << "\n";
	return 0;
}
