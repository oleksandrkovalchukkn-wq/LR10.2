#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <climits>
#include <cctype>

using namespace std;

bool readFileLines(const string& filename, vector<string>& lines) 
{
    ifstream file(filename);
    if (!file.is_open()) 
    {
        return false;
    }

    string line;
    while (getline(file, line)) 
    {
        lines.push_back(line);
    }

    file.close();
    return true;
}

bool findFourthDotFromEnd(const vector<string>& lines, int& outLine, int& outPos) 
{
    int dotCount = 0;
    for (int i = lines.size() - 1; i >= 0; --i) 
    {
        for (int j = lines[i].length() - 1; j >= 0; --j) 
        {
            if (lines[i][j] == '.') 
            {
                dotCount++;
                if (dotCount == 4) 
                {
                    outLine = i + 1;
                    outPos = j + 1;
                    return true;
                }
            }
        }
    }
    return false;
}

bool isSeparator(char c) 
{
    return isspace(static_cast<unsigned char>(c)) || ispunct(static_cast<unsigned char>(c));
}

int findShortestWordLength(const vector<string>& lines) 
{
    int minLength = INT_MAX;
    bool wordFound = false;

    for (const string& line : lines) 
    {
        int currentWordLength = 0;
        for (char ch : line) 
        {
            if (!isSeparator(ch)) 
            {
                currentWordLength++;
            }
            else {
                if (currentWordLength > 0) 
                {
                    if (currentWordLength < minLength) minLength = currentWordLength;
                    wordFound = true;
                    currentWordLength = 0;
                }
            }
        }

        if (currentWordLength > 0) 
        {
            if (currentWordLength < minLength) minLength = currentWordLength;
            wordFound = true;
        }
    }
    return wordFound ? minLength : 0;
}

int main() 
{
    string filename = "t.txt";

    ofstream testFile(filename);
    testFile << "First line. Short word: a.\n";
    testFile << "Second line without dots, but big words here.\n";
    testFile << "Third line. Another dot here.\n";
    testFile << "Last dot. End.";
    testFile.close();

    vector<string> fileLines;

    if (!readFileLines(filename, fileLines)) 
    {
        cerr << "Error: could not open file " << filename << endl;
        return 1;
    }

    int lineIndex = 0, posIndex = 0;
    cout << "--- Part 1: Searching for dots ---" << endl;
    if (findFourthDotFromEnd(fileLines, lineIndex, posIndex)) 
    {
        cout << "Found the 4th dot from the end!" << endl;
        cout << "Line: " << lineIndex << ", Position: " << posIndex << endl;
    }
    else 
    {
        cout << "Error: Fewer than 4 dots found." << endl;
    }

    cout << "\n--- Part 2: Shortest word (Variant 18) ---" << endl;
    int shortest = findShortestWordLength(fileLines);
    if (shortest > 0) 
    {
        cout << "Length of the shortest word: " << shortest << endl;
    }
    else 
    {
        cout << "No words found in the file." << endl;
    }

    return 0;
}