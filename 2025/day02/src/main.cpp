#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>

struct IDRanges
{
	uint64_t low;
	uint64_t high;
};


int main()
{

	// parse the string and store the two numbers into a struct inside of a vector then loop through them all and check if the ranges between are valid.
	// break it down into steps instead of trying to do it in the one loop.

	std::string test;
	
	std::ifstream testFile("../inputs/day02.txt");

	std::vector<IDRanges> testIds;

	if (testFile.is_open())
	{
		while (getline(testFile, test))
		{			
			int delimiterId { 0 };

			for (int i { 0 }; i < test.size(); i++)
			{
				if (test[i] == '-')
				{
					if (testIds.size() > 0)
					{
						testIds.push_back({ std::stoull(test.substr(delimiterId + 1, i)), 0});
					}
					else
					{
						// first value
						testIds.push_back({ std::stoull(test.substr(0, i)), 0 });
					}
					
					delimiterId = i;
				}
				else if (test[i] == ',')
				{
					testIds.back().high = std::stoull(test.substr(delimiterId + 1, i));
					delimiterId = i;
				}
			}

			// append last value
			testIds.back().high = std::stoull(test.substr(delimiterId + 1));
		}
	}
	else
	{
		std::cerr << "Failed to open test file!" << "\n";
	}

	for (const auto& ids : testIds)
	{
		std::cout << ids.low << " - " << ids.high << " , " << "\n";
	}

	uint64_t result { 0 };

	for (const auto& ids : testIds)
	{
		for (uint64_t value { ids.low }; value < ids.high + 1; value++)
		{
			std::string stringValue { std::to_string(value) };

			if (stringValue.size() % 2)
			{
				//valid
			}
			else
			{
				int midPoint { static_cast<int>(stringValue.size()) / 2 };
				if (stringValue.substr(0, midPoint) == stringValue.substr(midPoint))
				{
					result += value;
				}
			}

		}
	}

	std::cout << "answer: " << result << "\n";
}