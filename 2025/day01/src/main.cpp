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
            dial = (dial - clicks % 100 + 100) % 100;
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

int CountZeroClicks(const std::vector<Move>& moves)
{
    int dial { 50 };
    int result { 0 };

    for (const auto& [direction, clicks] : moves)
    {
        int clickCount = clicks;
        if (direction == 'L')
        {
            while (clickCount > 0)
            {
                clickCount--;
                dial--;
                if (dial < 0)
                {
                    dial = 99;
                }

                if (dial == 0)
                {
                    result++;
                }
            }
        }
        else if (direction == 'R')
        {
            while (clickCount > 0)
            {
                clickCount--;
                dial++;

                if (dial > 99)
                {
                    dial = 0;
                }
                if (dial == 0)
                {
                    result++;
                }
            }
        }


    }

    return result;
}


int main()
{
    // Part 1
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


    // Part 2
    int testClickCount { CountZeroClicks(testMoves) };

    if (testClickCount != 6)
    {
        std::cerr << "Incorrect click count: " << testClickCount << "\n";
        return 1;
    }
    else
    {
        std::cout << "The number of times the dial hits 0 during any rotation in the sequence: " << testClickCount << "\n";
    }

    int puzzleClickCount { CountZeroClicks(puzzleMoves) };
    std::cout << "The number of times the dial hits 0 during any rotation in the sequence: " << puzzleClickCount << "\n";
    return 0;
}