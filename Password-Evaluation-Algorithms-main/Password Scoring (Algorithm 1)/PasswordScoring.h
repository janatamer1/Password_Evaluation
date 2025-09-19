#ifndef PASSWORDSCORING_H
#define PASSWORDSCORING_H

#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

using namespace std;

namespace PasswordUtils {

    struct PasswordMetrics 
    {
        int length;
        int charsetSize;
        bool isCommon;
        bool isDictionaryWord;
        bool hasPattern;
        double entropy;
        int score;
        string strengthLevel;
        string feedback;
        bool isGuessed;
    };

    //Younis
    int getPasswordLength(const string& password);
    bool hasLowercase(const string& password);
    bool hasUppercase(const string& password);
    bool hasDigit(const string& password);
    bool hasSpecialChar(const string& password);

    //Jana
    int getCharsetSize(const string& password);
    bool isCommonPassword(const string& password);
    bool appearsInDictionary(const string& password);
    bool hasKeyboardPatterns(const string& password);
    int calculateScore(const string& password);

    //Mohanad
    double calculateEntropy(const string& password);
    bool isGuess(const string& password);
    string printStrengthLevel(int score);
    string generateFeedback(int score);
    PasswordMetrics analyzePassword(const string& password);
}

#endif