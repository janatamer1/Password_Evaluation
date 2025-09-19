#include "PasswordScoring.h"
using namespace PasswordUtils;

//----------------------------YOUNIS-------------------------------------//
int PasswordUtils::getPasswordLength(const string& password)
{
    int length = 0;
    for (char c : password) {
        length++;
    }
    return length;
}
//Time Complexity: O(n) -> Because it has a for loop and passes by each character in the password 
//Space Complexity: O(1) -> Because we h4ave one integer variable and it has a fixed size

bool PasswordUtils::hasLowercase(const string& password)
{
    int length = getPasswordLength(password);
    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (c >= 'a' && c <= 'z') {
            return true;
        }
    }
    return false;
}
//Time Complexity: O(n) -> Because it has a for loop which checks each character in the password to find out if the password has lower cases or not
//Space Complexity: O(1) -> Because it returns one value (true or false) if password has lower cases or not

bool PasswordUtils::hasUppercase(const string& password)
{
    int length = getPasswordLength(password);
    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (c >= 'A' && c <= 'Z') {
            return true;
        }
    }
    return false;
}
//Time Complexity: O(n) -> Because it has a for loop which checks each character in the password to find out if the password has upper cases or not
//Space Complexity: O(1) -> Because it returns one value (true or false) if password has upper cases or not

bool PasswordUtils::hasDigit(const string& password)
{
    int length = getPasswordLength(password);
    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (c >= '0' && c <= '9') {
            return true;
        }
    }
    return false;
}
//Time Complexity: O(n) -> Because it has a for loop which checks each character in the password to find out if the password has digits or not
//Space Complexity: O(1) -> Because it returns one value (true or false) if password has digits or not

bool PasswordUtils::hasSpecialChar(const string& password)
{
    int length = getPasswordLength(password);
    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) {
            return true;
        }
    }
    return false;
}
//Time Complexity: O(n) -> Because it has a for loop which checks each character in the password to find out if the password has special characters or not
//Space Complexity: O(1) -> Because it returns one value (true or false) if password has special characters or not

//----------------------------JANA-------------------------------------//
int PasswordUtils::getCharsetSize(const string& password)
{
    int size = 0;
    //O(n) / O(1)
    if (hasLowercase(password)) {
        size += 26;
    }
    //O(n) / O(1)
    if (hasUppercase(password)) {
        size += 26;
    }
    //O(n) / O(1)
    if (hasDigit(password)) {
        size += 10;
    }
    //O(n) / O(1)
    if (hasSpecialChar(password)) {
        size += 32;
    }
    return size;
}
//Time Complexity: O(n) ->This function calls the four functions above which has complexity(O(n)), So we have 4*(O(n)) which equals O(n)
//Space Complexity: O(1) -> Because it return one value (size) 

bool PasswordUtils::isCommonPassword(const string& password)
{
    ifstream file("common_passwords.txt");
    string line;

    if (!file.is_open()) {
        return false;
    }

    while (getline(file, line)) {
        if (line == password) {
            return true;
        }
    }

    return false;
}
//Time Complexity: O(m*n)
// m = number of words in the file -> O(m)
// n = password length -> O(n)
// So, number of words are fixed number.
// Now we can say that final result will be O(n) by removing m (fixed number)

//Space Complexity: O(1) -> Because it returns one value (true or false) if password found in the file or not

bool PasswordUtils::appearsInDictionary(const string& password)
{
    ifstream file("dictionary.txt");
    string word;

    if (!file.is_open()) {
        cerr << "Failed to open dictionary.txt" << endl;
        return false;
    }

    while (file >> word) {
        if (word == password) {
            return true;
        }
    }

    return false;
}
//Time Complexity: O(m*n)
// m = number of words in the file -> O(m)
// n = password length -> O(n)
// So, number of words are fixed number.
// Now we can say that final result will be O(n) by removing m (fixed number)

//Space Complexity: O(1) -> Because it returns one value (true or false) if password found in the file or not

bool PasswordUtils::hasKeyboardPatterns(const string& password)
{
    ifstream file("keyboard_passwords.txt");
    string line;

    if (!file.is_open()) {
        return false;
    }

    while (getline(file, line)) {
        if (line == password) {
            return true;
        }
    }

    return false;
}
//Time Complexity: O(m*n)
// m = number of words in the file -> O(m)
// n = password length -> O(n)
// So, number of words are fixed number.
// Now we can say that final result will be O(n) by removing m (fixed number)

//Space Complexity: O(1) -> Because it returns one value (true or false) if password found in the file or not

int PasswordUtils::calculateScore(const string& password)
{
    int score = 0;
    //O(n) / O(1)
    if (hasLowercase(password)) {
        score += 10;
    }
    //O(n) / O(1)
    if (hasUppercase(password)) {
        score += 10;
    }
    //O(n) / O(1)
    if (hasDigit(password)) {
        score += 10;
    }
    //O(n) / O(1)
    if (hasSpecialChar(password)) {
        score += 10;
    }
    //O(n) / O(1)
    if (getPasswordLength(password) >= 8) {
        score += 10;
    }
    //O(n) / O(1)
    if (calculateEntropy(password) > 60) {
        score += 10;
    }
    //O(n) / O(1)
    if (!isCommonPassword(password)) {
        score += 10;
    }
    //O(n) / O(1)
    if (!appearsInDictionary(password)) {
        score += 10;
    }
    //O(n) / O(1)
    if (!hasKeyboardPatterns(password)) {
        score += 10;
    }
    //O(1) / O(n)
    if (!isGuess(password)) {
        score += 10;
    }
    return score;
}
//Time Complexity: O(n) -> Because 5*O(n) + O(1) = O(n)
//Space Complexity: O(1) -> Because it return only one value of (score) which calculated based on booleans and integers returned from other functions

//----------------------------MOHANAD-------------------------------------//

double PasswordUtils::calculateEntropy(const string& password)
{
    int length = getPasswordLength(password);
    int charsetSize = getCharsetSize(password);
    double entropy = length * log2(charsetSize);
    if (charsetSize == 0) {
        return 0.0;
    }

    else {
        return entropy;
    }
}
//Time Complexity: O(n)
// Because it depends on 2 funcutions which has time O(n) and return compute one value in else condition which gives O(1)
// So that, by adding all of these complixeties: 2*O(n) + O(1) = O(n)

//Space Complexity: O(1) -> Because it return one value (enntropy)

bool PasswordUtils::isGuess(const string& password)
{
    string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+|/<>{}[]`~.,?";
    const int charSetSize = 89;
    string guess = password;
    int length = getPasswordLength(password);

    for (int i = 0; i < length; i++) {
        guess[i] = charset[0];
    }

    int attempts = 0;
    int maxAttempts = 1000000;

    while (attempts <= maxAttempts) 
    {
        if (guess == password) {
            return true;
            break;
        }
        else {
            int pos = length - 1;
            while (pos >= 0) 
            {
                char currentChar = guess[pos];
                int charSetIndex = 0;

                while (charset[charSetIndex] != currentChar && charSetIndex < charSetSize) { 
                    charSetIndex++;
                }

                if (charSetIndex < charSetSize - 1) {
                    guess[pos] = charset[charSetIndex + 1];
                    break;
                }
                else {
                    guess[pos] = charset[0];
                    pos--;
                }
            }

            if (pos < 0) {
                break;
            }
        }
        attempts++;
    }
    return false;
}
//Time Complexity: O(1)  = Because we have a limit condition 1000000 the function will end if it is reached
//But if we did not use a limit condition (1000000) time would be O(c^n), whare c implies the charset. If we in case charset length 
//Time the program will take to run with no stop contition will be very long and that depends on the input size.
  
//Space Complexity: O(n):
// Because this function not depend only on returning (true or false) or we can say that the space complexity is O(1)
// But this function depends at most on the variable (guess) which varies based on the input (password) where no. of password characters is n so that it is O(n)

string PasswordUtils::printStrengthLevel(int score)
{
    if (score <= 30) {
        return "Very Weak Password";
    }
    else if (score <= 50) {
        return "Weak Password";
    }
    else if (score <= 70) {
        return "Moderate Password";
    }
    else if (score <= 90) {
        return "Strong Password";
    }
    else {
        return "Very Strong Password";
    }
}
//Time Complexity: O(1) -> Becaus this function does comparisons based on fixed number of conditions and return one value.
//Space Complexity: O(1) -> Because this function return only one value (score rate)

string PasswordUtils::generateFeedback(int score)
{
    if (score <= 30) {
        return "Your password is easily guessable. Use a longer password with a mix of uppercase, lowercase, digits, and special characters.";
    }
    else if (score <= 50) {
        return "Your password has some strength, but could be improved. Consider adding more character variety and increasing length.";
    }
    else if (score <= 70) {
        return "Your password is decent but could be stronger. Avoid common words and patterns for added security.";
    }
    else if (score <= 90) {
        return "Good job! Your password is strong, but ensure you don’t reuse it across sites and consider using a password manager.";
    }
    else {
        return "Excellent! Your password is very strong and secure. Keep using good password practices.";
    }
}
//Time Complexity: O(1) -> Becaus this function does comparisons based on fixed number of conditions and return one value.
//Space Complexity: O(1) -> Because this function return only one value (score feedback)

PasswordMetrics PasswordUtils::analyzePassword(const string& password)
{
    PasswordMetrics metrics;
    metrics.length = getPasswordLength(password);                //O(n) / O(1)
    metrics.charsetSize = getCharsetSize(password);              //O(n) / O(1)
    metrics.isCommon = isCommonPassword(password);               //O(n) / O(1)
    metrics.isDictionaryWord = appearsInDictionary(password);    //O(n) / O(1)
    metrics.hasPattern = hasKeyboardPatterns(password);          //O(n) / O(1)
    metrics.score = calculateScore(password);                    //O(n) / O(1)
    metrics.entropy = calculateEntropy(password);                //O(n) / O(1)
    metrics.strengthLevel = printStrengthLevel(metrics.score);   //O(1) / O(1)
    metrics.isGuessed = isGuess(password);                       //O(1) / O(n)
    metrics.feedback = generateFeedback(metrics.score);          //O(1) / O(1)
    return metrics;
}
//Time Complexity: O(n)
// Because function calls multiple functions mostly dependent on complexity O(n)
// So by adding all of these complexities: 7*O(n) + 3*O(1) = O(n)

//Space Complexity: O(1) -> Because this function return only one value (metrics)

int main() {
    string password;
    cout << "Welcome" << endl;  
    cout << "=======" << endl;  
    string more;
    do {
        cout << "Enter your password: ";  
        cin >> password;
        cout << endl;
        PasswordMetrics metrics = analyzePassword(password);  

        cout << "Password Analysis: " << endl;
        cout << "==================" << endl;
        cout << "Length: " << metrics.length << endl;
        cout << "Charset Size: " << metrics.charsetSize << endl;
        cout << "Is Common: " << (metrics.isCommon ? "Yes" : "No") << endl;
        cout << "Is Dictionary Word: " << (metrics.isDictionaryWord ? "Yes" : "No") << endl;
        cout << "Has Pattern: " << (metrics.hasPattern ? "Yes" : "No") << endl;
        cout << "Entropy: " << metrics.entropy << endl;
        cout << "Is Guessed: " << (metrics.isGuessed ? "Yes" : "No") << endl;
        cout << "Score: " << metrics.score << endl;
        cout << "Strength Level: " << metrics.strengthLevel << endl;
        cout << "Feedback: " << metrics.feedback << endl;
        
        cout << "-----------------------------------------------------------------" << endl;
        cout << endl;

        cout << "To Continuo: Yes \n"
             << "To exit: No " << endl;

        cout << "Do you want to test any other password: ";
        cin >> more;

        while (more != "Yes" && more != "No") {
                cout << "Not clear: ";  
                cin >> more;    
          }

        if (more == "No") {
            cout << "Program is end, Thank you" << endl;
        }

    } while (more!="No" && more == "Yes");

    return 0;
}
//Time Complexity: O(k*n) Because:
//For each password (k iterations), the dominant work is O(n) (from analyzePassword).
//Thus, total complexity = k × O(n) = O(k × n).
//If user test only one password, then k = 1, then complexity reduces to O(n) (linear in password length).

//Space Complexity: O(n) Because:
// The function "isGuessed" which is called in the function of "analyzePassword(password)" which its space complexity varies based on the input size
// Here, storing password in password string and guess depends on password length, so it’s O(n).