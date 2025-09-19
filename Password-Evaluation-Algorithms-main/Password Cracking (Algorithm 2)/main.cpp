#include <iostream>
#include <string>
#include "brute_force.h"
#include <chrono>
using namespace std;
using namespace std::chrono;

int main() {

    string password;
    string mask = "???d???";
    string charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()";

    cout << "Enter a 7-character password matching the mask (???d???): ";
    cin >> password;
  

    bruteForceAttack(password, mask, charset);


}
