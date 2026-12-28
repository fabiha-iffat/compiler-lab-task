#include <iostream>
#include <fstream>
using namespace std;

string search(string arr[], int size, string token, string arrName)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == token)
        {
            return arrName;
        }
    }
    return "Unknown";
}

void verify_tokens(string tokens)
{
    string keywords[] = {"int", "float", "return", "cout"};
    string identifiers[] = {"main", "x", "y"};
    string operators[] = {"+", "=", "-", "/", "<<", "/"};
    string puntuations[] = {"(", ")", "{", "}", ";"};
    string constant[] = {"0", "10"};

    int ksize = sizeof(keywords) / sizeof(keywords[0]);
    int isize = sizeof(identifiers) / sizeof(identifiers[0]);
    int osize = sizeof(operators) / sizeof(operators[0]);
    int psize = sizeof(puntuations) / sizeof(puntuations[0]);
    int csize = sizeof(constant) / sizeof(constant[0]);

    string result = search(keywords, ksize, tokens, "Keywords");
    if (result == "Unknown")
    {
        result = search(identifiers, isize, tokens, "identifiers");
    }
    if (result == "Unknown")
    {
        result = search(operators, osize, tokens, "operators");
    }
    if (result == "Unknown")
    {
        result = search(puntuations, psize, tokens, "puntuations");
    }
    if (result == "Unknown")
    {
        result = search(constant, csize, tokens, "constant");
    }
    if (result == "Unknown")
    {
        result = "constant";
    }
    cout << tokens << " --> " << result << endl;
}
void show(string token, int fpoint, int lpoint)
{
    string tokens = "";
    for (int i = fpoint; i < lpoint; i++)
    {
        tokens += token[i];
    }

    verify_tokens(tokens);
}
void check_token(string code)
{
    int fposion = 0;
    bool isQuatation = false;
    for (int i = 0; i < code.length(); i++)
    {
        if (code[i] == '"')
        {
            isQuatation = !isQuatation;
        }
        if (code[i] == ' ' && isQuatation == false)
        {
            show(code, fposion, i);
            fposion = i + 1;
        }
    }
    if (fposion < code.length())
    {
        show(code, fposion, code.length());
    }
}
int main()
{
    string code = "";
    int line = 1;

    ifstream txt("../token.txt");

    while (getline(txt, code))
    {
        cout << endl
             << "Tokens in line " << line << endl;
        check_token(code);
        line++;
    }
}