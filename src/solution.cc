#include "solution.hpp"

Tower::Tower(int discs) {
  for (int i = discs; i >= 1; i--) {
    tower_1.push_back(i);
  }
}

std::vector<int>& Tower::GetPeg(int peg) {}

void Tower::Move(int from, int to) {}

void Tower::Solve(int n, int from, int to, int aux) {}

void Tower::Print() { PrintPegs({tower_1, tower_2, tower_3}); }

void Tower::PlayGame() {}

void PrintPegs(std::vector<std::vector<int>> pegs) {
  static constexpr int kBase = 5;

  std::string blank =
      "                          |                          |                  "
      "        |                          ";
  std::string base =
      "________________________________________________________________________"
      "___________________________________";

  unsigned max_height = 0;
  for (unsigned i = 0; i < pegs.size(); i++)
    if (pegs[i].size() > max_height) max_height = pegs[i].size();

  for (unsigned i = 0; i < kBase; i++) std::cout << blank << "\n";

  for (int i = static_cast<int>(max_height) - 1; i >= 0; i--)
    std::cout << GetLine(i, pegs) << "\n";

  std::cout << base << "\n";
}

std::string GetLine(unsigned index, const std::vector<std::vector<int>>& pegs) {
  std::string blank =
      "                          |                          |                  "
      "        |                          ";

  static constexpr unsigned kPole1 = 26;
  static constexpr unsigned kPole2 = 53;
  static constexpr unsigned kPole3 = 80;

  for (unsigned vec = 0; vec < pegs.size(); vec++) {
    if (pegs[vec].size() > index) {
      int val = pegs[vec][index];
      unsigned idx = (vec == 0) ? kPole1 : (vec == 1) ? kPole2 : kPole3;

      for (unsigned i = idx - 1; i > idx - 1 - val; i--) blank[i] = '0' + val;
      for (unsigned i = idx + 1; i < idx + 1 + val; i++) blank[i] = '0' + val;
    }
  }
  return blank;
}