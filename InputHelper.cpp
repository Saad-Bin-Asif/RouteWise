#include "InputHelper.h"
#include <iostream>
#include <stdexcept>
#include <cctype>
#include <cmath>
using namespace std;

// REMOVES SPACES FROM THE START AND END OF A STRING
static string trimText(const string &s)
{
    size_t start = 0;
    while (start < s.size() && isspace((unsigned char)s[start]))
        start++;

    size_t end = s.size();
    while (end > start && isspace((unsigned char)s[end - 1]))
        end--;

    return s.substr(start, end - start);
}

// READS ONE LINE, TRIMS IT AND REJECTS EMPTY INPUT
static string readLineTrimmed(const string &prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line))
        throw ios_base::failure("Input stream closed.");

    line = trimText(line);
    if (line.empty())
        throw invalid_argument("Input cannot be empty.");
    return line;
}

int readInteger(const string &prompt)
{
    string text = readLineTrimmed(prompt);
    size_t pos = 0;
    int value = 0;

    try
    {
        value = stoi(text, &pos);
    }
    catch (const invalid_argument &)
    {
        throw invalid_argument("Please enter a valid number (digits only).");
    }
    catch (const out_of_range &)
    {
        throw out_of_range("Number is too large.");
    }

    // REJECTS INPUT LIKE "12abc" OR "3.5"
    if (pos != text.size())
        throw invalid_argument("Please enter a valid number (no extra characters).");

    return value;
}

int readPositiveInteger(const string &prompt)
{
    int value = readInteger(prompt);
    if (value <= 0)
        throw invalid_argument("Number must be greater than zero.");
    return value;
}

string readName(const string &prompt)
{
    string name = readLineTrimmed(prompt);

    if (name.size() < 2 || name.size() > 50)
        throw invalid_argument("Name must be between 2 and 50 characters.");

    if (!isalpha((unsigned char)name[0]))
        throw invalid_argument("Name must start with a letter.");

    for (size_t i = 0; i < name.size(); i++)
    {
        unsigned char ch = (unsigned char)name[i];
        if (!isalpha(ch) && ch != ' ' && ch != '.' && ch != '-' && ch != '\'')
            throw invalid_argument("Name can only contain letters, spaces, '.', '-' and '''.");
    }
    return name;
}

string readPhone(const string &prompt)
{
    string phone = readLineTrimmed(prompt);

    // OPTIONAL '+' AT THE START, THEN DIGITS ONLY
    size_t start = (phone[0] == '+') ? 1 : 0;
    size_t digits = phone.size() - start;

    if (digits < 10 || digits > 15)
        throw invalid_argument("Phone number must have 10 to 15 digits.");

    for (size_t i = start; i < phone.size(); i++)
    {
        if (!isdigit((unsigned char)phone[i]))
            throw invalid_argument("Phone number can only contain digits (and '+' at the start).");
    }
    return phone;
}

string readAddress(const string &prompt)
{
    string address = readLineTrimmed(prompt);

    if (address.size() < 5 || address.size() > 100)
        throw invalid_argument("Address must be between 5 and 100 characters.");
    return address;
}

float readPositiveFloat(const string &prompt)
{
    string text = readLineTrimmed(prompt);
    size_t pos = 0;
    float value = 0;

    try
    {
        value = stof(text, &pos);
    }
    catch (const invalid_argument &)
    {
        throw invalid_argument("Please enter a valid number.");
    }
    catch (const out_of_range &)
    {
        throw out_of_range("Number is too large.");
    }

    // REJECTS INPUT LIKE "5kg"
    if (pos != text.size())
        throw invalid_argument("Please enter a valid number (no extra characters).");

    // REJECTS "nan" AND "inf"
    if (!isfinite(value))
        throw invalid_argument("Please enter a valid number.");

    if (value <= 0)
        throw invalid_argument("Number must be greater than zero.");
    return value;
}

string readText(const string &prompt, size_t minLen, size_t maxLen)
{
    string text = readLineTrimmed(prompt);
    if (text.size() < minLen || text.size() > maxLen)
        throw invalid_argument("Text must be between " + to_string(minLen) + " and " + to_string(maxLen) + " characters.");
    return text;
}