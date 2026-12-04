/////////////////////////////////////////////////
//
// Advent of Code 2026
// Day 3
// Author: Fritz, M.H.
//
//
/////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

int checkSquare(int x0, int y0, int x1, int y1, vector<string>& forest) {
    if(forest[y0][x0] == '#' && forest[y0][x1] == '#' && forest[y1][x0] == '#' && forest[y1][x1] == '#') {
        return 1;
    }
    return 0;
}

int checkSquare2(int x0, int y0, int x1, int y1, vector<string>& forest) {
    
    int Ax = x1 - x0, Ay = y1 - y0;
    int Bx, By, x2, y2;
    int Cx, Cy, x3, y3;

    Bx = -Ay;
    By = Ax;
    x2 = x0 + Bx;
    y2 = y0 + By;

    Cx = Bx + Ax;
    Cy = By + Ay;
    x3 = x0 + Cx;
    y3 = y0 + Cy; 
    
    int maxSize = forest.size();
    if(x0 < 0 || y0 < 0 || x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0 || x3 < 0 || y3 < 0
        || x0 >= forest[0].size() || y0 >= maxSize || x1 >= forest[0].size() || y1 >= maxSize 
            || x2 >= forest[0].size() || y2 >= maxSize || x3 >= forest[0].size() || y3 >= maxSize) {
        return 0;
    } else if(forest[y0][x0] == '#' && forest[y1][x1] == '#' && forest[y2][x2] == '#' && forest[y3][x3] == '#') {
        return 1;
    }

    return 0;
}

int main() {
  
    ifstream file;
    file.open("input.txt");
    string input;

    vector <string> forest;
    while(getline(file, input)) {
        cout << "\n" << input;
        forest.push_back(input);
    }

    int answer = 0; 
    
    // Part 2
    for(int y0 = 0; y0 < forest.size(); y0++) {
        for(int x0 = 0; x0 < forest[y0].size(); x0++) {

            if(forest[y0][x0] == '#') {
                
                for(int y1 = y0; y1 < forest.size(); y1++) {
                    for(int x1 = x0 + 1; x1 < forest[y1].size(); x1++) {
                    
                        if(forest[y1][x1] == '#'){
                            answer += checkSquare2(x0, y0, x1, y1, forest);
                        }

                    }
                }

            }

        }
    }

    // Part 1
    // for(int y0 = 0; y0 < forest.size(); y0++) {
    //     for(int x0 = 0; x0 < forest[y0].size(); x0++) {
            
    //         if(forest[y0][x0] == '#') {
    //             for(int y1 = y0 + 1, x1 = x0 + 1; y1 < forest.size() && x1 < forest[y1].size(); y1++, x1++) {
    //                 if(forest[y1][x1] == '#') {
    //                     answer += checkSquare(x0, y0, x1, y1, forest);
    //                 }
    //             }
    //         }

    //     }
    // }
    
    cout << "\n\nAnswer: " << answer;

    file.close();
    return 0;
}