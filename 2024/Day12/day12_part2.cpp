
/////////////////////////////////////////////////
//
// Advent of Code 2024
// Day 12 - Part two
// Author: Fritz, M.H.
// ||
//
/////////////////////////////////////////////////

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

vector <string> split(const string& text, char delim) {
    vector <string> tokens;
    int nextDelim = 0, cursor = 0;
    while(nextDelim >= 0) {
        nextDelim = text.find(delim, cursor + 1);
        tokens.push_back(text.substr(cursor, nextDelim - cursor));
        if(nextDelim >= 0) {
            cursor = nextDelim;
            while(text[cursor] == delim) cursor++;
        }
    }
    return tokens;
}

void addToSides(vector <vector <int>>& sides, int value, int ref) {
    bool exists = false;
    for(vector <int>& side : sides) {
        if(side[0] == value) {
            side.push_back(ref);
            exists = true;
            break;
        } 
    }
    if(!exists) {
        sides.push_back({value, ref});
    }
    
}

void processPlot(vector <string>& garden, int row, int column, vector <vector <bool>>& processedPlots, int& area, int& perimeter,
                    vector <vector <int>>& verticalSides, vector <vector <int>>& horizontalSides) {
    area++;
    processedPlots[row][column] = true;
    char plot = garden[row][column];
    
    if(row == 0) {
        perimeter++;
        addToSides(horizontalSides, row, column);
    } else {
        if(garden[row - 1][column] == plot) {
            if(!processedPlots[row - 1][column]) 
                processPlot(garden, row - 1, column, processedPlots, area, perimeter, verticalSides, horizontalSides);
        } else {
            perimeter++;
            addToSides(horizontalSides, row, column);
        }
    }

    if(column == 0) {
        perimeter++;
        addToSides(verticalSides, column, row);
    } else {
        if(garden[row][column - 1] == plot) {
            if(!processedPlots[row][column - 1]) 
                processPlot(garden, row, column - 1, processedPlots, area, perimeter, verticalSides, horizontalSides);
        } else {
            perimeter++;
            addToSides(verticalSides, column, row);
        }
    }

    if(row == garden.size() - 1) {
        perimeter++;
        addToSides(horizontalSides, row + 1, column);
    } else {
        if(garden[row + 1][column] == plot) {
            if(!processedPlots[row + 1][column])
                processPlot(garden, row + 1, column, processedPlots, area, perimeter, verticalSides, horizontalSides);
        } else {
            perimeter++;
            addToSides(horizontalSides, row + 1, column);
        }
    }

    if(column == garden[0].size() - 1) {
        perimeter++;
        addToSides(verticalSides, column + 1, row);
    } else {
        if(garden[row][column + 1] == plot) {
            if(!processedPlots[row][column + 1])
                processPlot(garden, row, column + 1, processedPlots, area, perimeter, verticalSides, horizontalSides);
        } else {
            perimeter++;
            addToSides(verticalSides, column + 1, row);
        }
    }

}

int main() {
  
    ifstream file;
    file.open("example4.txt");
    string input;

    vector <string> garden;
    while(getline(file, input)) {
        cout << "\n" << input;
        garden.push_back(input);
    }
    cout << "\n";

    vector <bool> allFalse(garden[0].size(), false);
    vector <vector <bool>> processedPlots(garden.size(), allFalse);

    long long answer = 0; 

    while(true) {
        int row = -1;
        int column = -1;
        for(int i = 0; i < garden.size() && row == -1; i++) {
            for(int j = 0; j < garden[i].size() && column == -1; j++) {
                if(!processedPlots[i][j]) {
                    row = i;
                    column = j;
                }
            }
        }
        
        if(row == -1 && column == -1) {
            break;
        }

        int area = 0;
        int perimeter = 0;
        vector <vector <int>> verticalSides;
        vector <vector <int>> horizontalSides;
        processPlot(garden, row, column, processedPlots, area, perimeter, verticalSides, horizontalSides);
        int price = area * (verticalSides.size() + horizontalSides.size());
        answer += price;
        cout << "\nRegion of " << garden[row][column] << " plants. Area: " << area << "\tPerimeter: " << perimeter << "\tSides: " << verticalSides.size() + horizontalSides.size() << "\tPrice: " << price;
    }
    
    cout << "\n\nAnswer: " << answer;

    file.close();
    return 0;
}
