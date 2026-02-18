#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <filesystem>
#include <cassert>
#include <vector>

struct Move 
{
    char direction;
    int clicks;
};

std::vector<Move> ReadMoves(std::string_view filePath)
{
    std::ifstream file { std::filesystem::path{filePath} };
    assert((void("File: " + std::string { filePath } + " not read"), file.is_open()));

    std::vector<Move> moves;
    std::string line;

    while (std::getline(file, line))
    {
        moves.push_back({ line[0], std::stoi(line.substr(1, line.length())) });
    }
    return moves;
}

int CountZeroPositions(const std::vector<Move>& moves)
{
    int dial { 50 };
    int result { 0 };
    for (const auto& [direction, clicks] : moves)
    {
        if (direction == 'L')
        {
            dial = (dial - clicks) % 100;

        }
        else if (direction == 'R')
        {
            dial = (dial + clicks) % 100;
        }

        if (dial == 0)
        {
            result++;
        }
    }

    return result;
}


int main()
{
    std::vector<Move> testMoves { ReadMoves("../inputs/test.txt") };
    int testCount { CountZeroPositions(testMoves)};

    if (testCount != 3)
    {
        std::cerr << "Incorrect the answer was not 3!" << "\n";
        return 1;
    }
    else
    {
        std::cout << "The number of times the dial is left pointing at 0 after any rotation in the sequence: " << testCount << "\n";
    }

    std::vector<Move> puzzleMoves { ReadMoves("../inputs/day01.txt") };
    int puzzleCount { CountZeroPositions(puzzleMoves) };

    std::cout << "The number of times the dial is left pointing at 0 after any rotation in the sequence: " << puzzleCount << "\n";


    return 0;
}