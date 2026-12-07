#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <map>

using BarCode = std::string;
using VectBarCode = std::vector<BarCode>;

// Reads puzzle input from example.txt or puzzle.txt.
class InputReader {
public:
	explicit InputReader(std::string source) : path_(source) {}

	VectBarCode lines() const {
		std::ifstream f(path_);
		if (!f) {
			std::cerr << "cannot open " << path_ << "\n";
			std::exit(1);
		}
		VectBarCode out;
		std::string line;
		while (std::getline(f, line)) {
            BarCode BC(line);
			out.push_back(std::move(BC));
		}
		return out;
	}

private:
    std::string path_;
};

static size_t compute_needed_instructions(const BarCode& BC)
{
    BarCode newBC;
    for (size_t n=1; n<=BC.size(); n++) {
        newBC = BarCode(n, '?');
        bool ok = true;
        for (size_t k = 0; k < BC.size() && ok; ++k) {
            char& slot = newBC[k%n];
            char c = BC[k];
            if (c == '?' || slot == c) continue;
            if (slot == '?') slot = c;
            else ok = (slot == BC[k]);;
        }
        if (ok) break;
    }
    // DEBUG CODE do not delete
    // std::cout << newBC <<std::endl;
    // if (required_instructions > 50) break;
    return newBC.size();
}

class Solver {
public:
	explicit Solver(const VectBarCode& VBC) : VBC_(VBC) {}
	virtual ~Solver() = default;
	virtual size_t solve() const = 0;

protected:
	VectBarCode VBC_;
};

// Part 1: 
class ASolver : public Solver {
public:
	using Solver::Solver;

	size_t solve() const override {
		size_t required_instructions = 0;
		for (const auto& BC : VBC_) {
            required_instructions += compute_needed_instructions(BC);
        }
		return required_instructions;
	}
};

// Part 2: 
class BSolver : public Solver {
public:
	using Solver::Solver;
	size_t solve() const override {
        BarCode ActualBC;
		for (const auto& BC : VBC_) {
            ActualBC.append(BC);
        }
		return compute_needed_instructions(ActualBC);
	}
};

int main() {
    // example input
	VectBarCode VBC = InputReader("example1.txt").lines();
	ASolver part1(VBC);
    int asol = part1.solve();
    if (asol != 23) {
        std::cerr << "Example solution Error: expected 23, result: " << asol << std::endl;
        return EXIT_FAILURE;
    }

	VBC = InputReader("example2.txt").lines();
	BSolver part2(VBC);
    int bsol = part2.solve();
    if (bsol != 16) {
        std::cerr << "Example solution Error: expected 16, result: " << bsol << std::endl;
        return -1;
    }


    // Actual exercise
    VBC = InputReader("puzzle.txt").lines();
	part1 = ASolver(VBC);
	part2 = BSolver(VBC);
	std::cout << "Answer: " << part1.solve() << "\n";
	std::cout << "Answer: " << part2.solve() << "\n";
	return 0;
}
