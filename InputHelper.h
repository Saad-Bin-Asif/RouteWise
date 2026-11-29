#pragma once
#include <string>
using namespace std;

// Every function below reads ONE full line from the user.
// If the value is wrong, it throws an exception:
//   invalid_argument -> wrong format / empty / not allowed
//   out_of_range     -> number is too big
//   ios_base::failure-> input stream is closed (Ctrl+D / Ctrl+Z)
int readInteger(const string &prompt);
int readPositiveInteger(const string &prompt);
string readName(const string &prompt);
string readPhone(const string &prompt);
string readAddress(const string &prompt);
float readPositiveFloat(const string &prompt);
string readText(const string &prompt, size_t minLen, size_t maxLen);