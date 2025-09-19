#ifndef BRUTE_FORCE_H
#define BRUTE_FORCE_H
#include <chrono>
#include <string>
#include <vector>
using namespace std::chrono;
using namespace std;

vector<int> findWildcardPositions(string& guess, const string& mask, const string& charset);

void logAttempts(long long attempts, const string& guess);

void printSimpleDuration(high_resolution_clock::time_point start, high_resolution_clock::time_point end);

bool incrementGuess(string& guess, const vector<int>& positions, const string& charset);

bool bruteForceAttack(const string& target, const string& mask, const string& charset);

#endif // BRUTE_FORCE_H
