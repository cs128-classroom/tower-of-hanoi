#ifndef SOLUTION_HPP
#define SOLUTION_HPP

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Tower {
public:
  Tower(int discs);
  void PlayGame();

private:
  std::vector<int> tower_1;
  std::vector<int> tower_2;
  std::vector<int> tower_3;

  std::vector<int>& GetPeg(int peg);
  void Move(int from, int to);
  void Solve(int n, int from, int to, int aux);
  void Print();
};

void PrintPegs(std::vector<std::vector<int>> pegs);
std::string GetLine(unsigned line_number,
                    const std::vector<std::vector<int>>& pegs);

#endif  // SOLUTION_HPP
