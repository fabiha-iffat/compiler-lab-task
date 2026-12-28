#include <iostream>
#include <string>
using namespace std;

int main() {
    // States A..R = 0..17, B (1) is the dead state. Columns: a, b
    const int T[18][2] = {
        {1,2},   {1,1},   {3,1},   {4,5},   {6,7},   {8,9},
        {6,7},   {10,9},  {6,11},  {4,9},   {12,13}, {14,9},
        {6,7},   {15,7},  {12,16}, {12,13}, {17,7},  {12,16}
    };
    const bool isFinal[18] = {0,0,0,0,1,0,1,0,1,0,1,0,1,1,1,1,1,1};

    string input = "babaabbbaa";
    int state = 0;
    cout << "Input: " << input << "\nPath: A";

    for (char c : input) {
        if (c != 'a' && c != 'b') {
            cout << "\nInvalid symbol: " << c << endl;
            return 1;
        }
        state = T[state][c - 'a'];
        cout << " -" << c << "-> " << char('A' + state);
    }

    cout << "\nResult: " << (isFinal[state] ? "ACCEPTED" : "REJECTED") << endl;
    return 0;
}
