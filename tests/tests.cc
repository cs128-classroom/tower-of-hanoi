// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include <stdexcept>

#define private public
#include "solution.hpp"
#undef private

/////////////////////////////////////////////////////////////////////////////////////////////
//                             Helpers/Constants //
/////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////
//                                Test Cases //
/////////////////////////////////////////////////////////////////////////////////////////////

// GetPeg returns the correct peg vector by number
TEST_CASE("GetPeg returns correct peg", "[getpeg]") {
  Tower t(3);
  REQUIRE(t.GetPeg(1) == std::vector<int>({3, 2, 1}));
  REQUIRE(t.GetPeg(2).empty());
  REQUIRE(t.GetPeg(3).empty());
}

// GetPeg throws on invalid peg number
TEST_CASE("GetPeg throws on invalid peg", "[getpeg]") {
  Tower t(3);
  REQUIRE_THROWS_AS(t.GetPeg(0), std::invalid_argument);
  REQUIRE_THROWS_AS(t.GetPeg(4), std::invalid_argument);
}

// Move transfers the top disc from one peg to another
TEST_CASE("Move transfers disc correctly", "[move]") {
  Tower t(1);
  t.Move(1, 2);
  REQUIRE(t.GetPeg(1).empty());
  REQUIRE(t.GetPeg(2) == std::vector<int>({1}));
}

// Move throws when moving from an empty peg
TEST_CASE("Move throws on empty source peg", "[move]") {
  Tower t(1);
  REQUIRE_THROWS_AS(t.Move(2, 3), std::runtime_error);
}

// Move throws when placing a larger disc on a smaller disc
TEST_CASE("Move throws when placing larger disc on smaller", "[move]") {
  Tower t(2);
  t.Move(1, 2);  // move disc 2 to peg 2
  t.Move(1, 3);  // move disc 1 to peg 3
  REQUIRE_THROWS_AS(t.Move(3, 2), std::runtime_error);
}

// Solve moves all discs to the destination peg
TEST_CASE("Solve places all discs on destination peg", "[solve]") {
  std::ostringstream sink;
  std::streambuf* old = std::cout.rdbuf(sink.rdbuf());

  Tower t2(2);
  t2.Solve(2, 1, 3, 2);
  REQUIRE(t2.GetPeg(1).empty());
  REQUIRE(t2.GetPeg(3) == std::vector<int>({2, 1}));

  Tower t3(3);
  t3.Solve(3, 1, 3, 2);
  REQUIRE(t3.GetPeg(1).empty());
  REQUIRE(t3.GetPeg(3) == std::vector<int>({3, 2, 1}));

  std::cout.rdbuf(old);
}

// PlayGame runs without exception for various disc counts
TEST_CASE("PlayGame completes without throwing", "[playgame]") {
  std::ostringstream sink;
  std::streambuf* old = std::cout.rdbuf(sink.rdbuf());

  Tower t1(1);
  REQUIRE_NOTHROW(t1.PlayGame());

  Tower t3(3);
  REQUIRE_NOTHROW(t3.PlayGame());

  std::cout.rdbuf(old);
}


/////////////////////////////////////////////////////////////////////////////////////////////