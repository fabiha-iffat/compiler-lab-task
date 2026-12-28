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
void tokens(string token)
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

    string result = search(keywords, ksize, token, "keywords");

    if (result == "Unknown")
    {
        result = search(identifiers, isize, token, "identifiers");
    }
    if (result == "Unknown")
    {
        result = search(operators, osize, token, "operators");
    }
    if (result == "Unknown")
    {
        result = search(puntuations, psize, token, "puntuations");
    }
    if (result == "Unknown")
    {
        result = search(constant, csize, token, "constant");
    }
    if (result == "Unknown")
    {
        result = "constant";
    }

    cout << token << " : " << result << endl;
}
void show(int f, int l, string code)
{
    string token = "";
    for (int j = f; j < l; j++)
    {
        // cout << code[j];
        token += code[j];
    }
    tokens(token);
}
void checkToken(string code)
{
    int fpositon = 0;
    bool insideQuotes = false;

    for (int i = 0; i < code.length(); i++)
    {
        if (code[i] == '"')
        {
            insideQuotes = !insideQuotes;
        }

        if (code[i] == ' ' && insideQuotes == false)
        {
            show(fpositon, i, code);
            fpositon = i + 1;
        }
    }

    if (fpositon < code.length())
    {
        show(fpositon, code.length(), code);
    }
}
int main()
{
    string code;
    int line = 1;
    ifstream txt("../token.txt");

    while (getline(txt, code))
    {
        cout << endl
             << "Line" << line << " tokens:" << endl;
        checkToken(code);
        line++;
    }
    txt.close();
}