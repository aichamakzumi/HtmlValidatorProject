#include "HtmlValidator.h"
#include <iostream>

using namespace std;

void ShowMenu()
{
    cout << "\n========================================" << endl;
    cout << "        HTML FILE VALIDATOR             " << endl;
    cout << "========================================" << endl;
    cout << "1. Validate an HTML file by path" << endl;
    cout << "2. Run demo tests" << endl;
    cout << "0. Exit" << endl;
    cout << "Your choice: ";
}

void RunDemoTests(HtmlValidator& validator)
{
    cout << "\n>>> Running Demo Tests <<<\n" << endl;

    cout << "\n--- Test 1: Valid HTML file ---" << endl;
    validator.ValidateFile("test_valid.html");

    cout << "\n--- Test 2: File with bracket errors '<' and '>' ---" << endl;
    validator.ValidateFile("test_invalid_brackets.html");

    cout << "\n--- Test 3: File with tag mismatch and unclosed tags ---" << endl;
    validator.ValidateFile("test_invalid_tags.html");
}

int main()
{
    HtmlValidator validator;
    char input[256];

    cout << "Welcome to HTML File Validator!" << endl;

    while (true)
    {
        ShowMenu();
        if (!cin.getline(input, sizeof(input)))
        {
            break;
        }

        int start = 0;
        while (input[start] == ' ' || input[start] == '\t' || input[start] == '\r' || input[start] == '\n')
        {
            start++;
        }

        char choice = input[start];

        if (choice == '0')
        {
            cout << "Thank you for using HTML Validator. Goodbye!" << endl;
            break;
        }
        else if (choice == '1')
        {
            cout << "\nEnter HTML file path: ";
            char path[512];
            cin.getline(path, sizeof(path));

            int pathStart = 0;
            while (path[pathStart] == ' ' || path[pathStart] == '\t')
            {
                pathStart++;
            }

            if (path[pathStart] == '\0')
            {
                cout << "File path cannot be empty!" << endl;
            }
            else
            {
                validator.ValidateFile(path);
            }
        }
        else if (choice == '2')
        {
            RunDemoTests(validator);
        }
        else
        {
            cout << "Unknown option. Please choose 1, 2, or 0." << endl;
        }
    }

    return 0;
}
