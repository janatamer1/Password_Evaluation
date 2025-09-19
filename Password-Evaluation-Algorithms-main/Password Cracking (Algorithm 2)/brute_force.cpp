#include "brute_force.h"
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
using namespaSce std;
using namespace std::chrono;

vector<int> findWildcardPositions(string& guess, const string& mask, const string& charset) { //O(n) time complexity  O(w)w: wildcard positions --->space complexity
    vector<int> positions;  
    guess = mask;           
    for (int i = 0; i < mask.length(); ++i) {
        if (mask[i] == '?') {
            positions.push_back(i);      
            guess[i] = charset[0];       
        }
    }
    return positions;
}

void logAttempts(long long attempts, const string& guess) { //space O(1)  time complexity O(1)
    if (attempts % 100000 == 0) {
        cout << attempts << " - Attempts: " << guess << endl;
    }
}

bool incrementGuess(string& guess, const vector<int>& positions, const string& charset) {//O(w) //space O(1) no dynamic allocations
    
    int posIndex = positions.size() - 1;  //to go to the last index in wildcard position

    while (posIndex >= 0) {   
        int charPos = positions[posIndex];
        size_t currentIndex = charset.find(guess[charPos]);
        
        if (currentIndex + 1 < charset.size()) {
            guess[charPos] = charset[currentIndex + 1];
            return true;  // successfully incremented
        }
        else {
            guess[charPos] = charset[0];
            --posIndex;  // carry over to next wildcard position
        }
    }

    return false; // all combinations exhausted
}


void printSimpleDuration(high_resolution_clock::time_point start, high_resolution_clock::time_point end) { //time complexity & Space complexity O(1) 
    double seconds = duration<double>(end - start).count();  //count--> bnhawelha l microsecond aw millisecond aw seconds
    cout << "Time taken: " << seconds << " seconds" << endl;
}


// main brute force attack function
bool bruteForceAttack(const string& target, const string& mask, const string& charset) { //time complexity O(m^w * n)  spaceO(n) n>m
    // Check if the user entered a target of the correct length
    if (target.length() != mask.length()) {
        cout << "[ERROR] Please enter a password that is exactly " << mask.length() << " characters long. Example: " << mask << endl;
        return false; // Don't continue if input is invalid
    }

    string guess;
    vector<int> wildcardPositions = findWildcardPositions(guess, mask, charset);
    long long attempts = 0;

    auto startTime = high_resolution_clock::now();

    while (true) {
        ++attempts;
        logAttempts(attempts, guess);

        if (guess == target) {
            cout << "[SUCCESS] Password guessed: " << guess << endl;
            cout << "Total attempts: " << attempts << endl;
            auto endTime = high_resolution_clock::now();
            printSimpleDuration(startTime, endTime);
            return true;
        }

        if (!incrementGuess(guess, wildcardPositions, charset)) {
            break;  // Tried all combinations
        }
    }

    cout << "[FAILED] Password not found after all combinations." << endl;
    cout << "Total attempts: " << attempts << endl;
    return false;
}



//final complexity equation:  T(w,m,n) = (m^w) * O(n)




