/////////////////////////////////////////////////
//
// Advent of Code 2026
// Day 2
// Author: Fritz, M.H.
//
/////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

// Pattern: roygbv roygbv roygbv roygbv... 


//  rrrrr vvvvvv bbbbb gggg yyyyyy ooooooo

int main() {
  
    ifstream file;
    file.open("input.txt");
    string input;

    getline(file, input);

    // PART 2
    int distanceTraveled = 5 * 5 + 6*(input.size() - 5);
    cout << "\n\nAnswer 2: " << distanceTraveled;
    
    // PART 1
    vector <int> program;
    program.push_back(0);
    for(char c : input) {
        if(c == 'r') {
            program.push_back(0);
        } else if(c == 'o') {
            program.push_back(1);
        } else if(c == 'y') {
            program.push_back(2);
        } else if(c == 'g') {
            program.push_back(3);
        } else if(c == 'b') {
            program.push_back(4);
        } else if(c == 'v') {
            program.push_back(5);
        }
    }

    distanceTraveled = 0;
    for(int i = 1; i < program.size(); i++) {
        int current = program[i];
        int previous = program[i-1];
        if(current > previous) {
            distanceTraveled += current - previous;
        } else if(current == previous) {
            distanceTraveled += 6;
        } else {
            distanceTraveled += 6 - (previous - current);
        }
    }

    cout << "\n\nAnswer 1: " << distanceTraveled;

    file.close();
    return 0;
}