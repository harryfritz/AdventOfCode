/////////////////////////////////////////////////
//
// Advent of Code 2026
// Day 1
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

int main() {
  
    ifstream file;
    file.open("input.txt");
    string input;

    vector <int> IDs;
    while(getline(file, input)) {
        cout << "\n" << input;
        IDs.push_back(stoi(input));
    }
    sort(IDs.begin(), IDs.end());

    map<int, int> frequencyMap;
    frequencyMap.insert({IDs[0], 1});
    for(int i = 1; i < IDs.size(); i++) {
        if(IDs[i] == IDs[i-1]) {
            frequencyMap.at(IDs[i])++;
        } else {
            frequencyMap.insert({IDs[i], 1});
        }
    }

    map<int, int> originalFrequencyMap = frequencyMap;

    // PART 1
    long long answer = 1; 
    for(int count = 0; count < 3; count++) {
        int maxKey = 0, maxValue = 0;
        for(auto ID : frequencyMap) {
            if(ID.second > maxValue) {
                maxKey = ID.first;
                maxValue = ID.second;
            }
        }
        answer *= maxKey;
        frequencyMap.erase(maxKey);
    }
        
    cout << "\n\nAnswer 1: " << answer;

    // PART 2
    frequencyMap = originalFrequencyMap;
    answer = 1; 
    int maxFreq = 0;
    for(auto ID : frequencyMap) {
        if(ID.second > maxFreq) {
            maxFreq = ID.second;
        }
    }
    for(int count = 0; count < 3; count++) {
        int minKey = 0, minValue = maxFreq;
        for(auto ID : frequencyMap) {
            if(ID.second < minValue) {
                minKey = ID.first;
                minValue = ID.second;
            }
        }
        answer *= minKey;
        frequencyMap.erase(minKey);
    }
        
    cout << "\n\nAnswer 2: " << answer;

    file.close();
    return 0;
}