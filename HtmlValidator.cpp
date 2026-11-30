#include "HtmlValidator.h"
#include <iostream>

using namespace std;

HtmlValidator::HtmlValidator()
{
}

HtmlValidator::~HtmlValidator()
{
    this->stack.Clear();
}

int HtmlValidator::StrLen(const char* str)
{
    if (!str) return 0;
    int len = 0;
    while (str[len] != '\0')
    {
        len++;
    }
    return len;
}

void HtmlValidator::StrCopy(char* dest, const char* src, int maxLen)
{
    if (!dest || maxLen <= 0) return;
    if (!src)
    {
        dest[0] = '\0';
        return;
    }
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1)
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool HtmlValidator::StrEqualsIgnoreCase(const char* s1, const char* s2)
{
    if (!s1 || !s2) return false;
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0')
    {
        char c1 = (s1[i] >= 'A' && s1[i] <= 'Z') ? (s1[i] + ('a' - 'A')) : s1[i];
        char c2 = (s2[i] >= 'A' && s2[i] <= 'Z') ? (s2[i] + ('a' - 'A')) : s2[i];
        if (c1 != c2)
        {
            return false;
        }
        i++;
    }
    return s1[i] == '\0' && s2[i] == '\0';
}

void HtmlValidator::Trim(const char* src, char* dest, int maxLen)
{
    if (!dest || maxLen <= 0) return;
    dest[0] = '\0';
    if (!src) return;

    int start = 0;
    while (src[start] == ' ' || src[start] == '\t' || src[start] == '\r' || src[start] == '\n')
    {
        start++;
    }

    if (src[start] == '\0')
    {
        dest[0] = '\0';
        return;
    }

    int end = StrLen(src) - 1;
    while (end >= start && (src[end] == ' ' || src[end] == '\t' || src[end] == '\r' || src[end] == '\n'))
    {
        end--;
    }

    int count = 0;
    for (int i = start; i <= end && count < maxLen - 1; ++i)
    {
        dest[count++] = src[i];
    }
    dest[count] = '\0';
}

void HtmlValidator::ExtractTagName(const char* tagContent, char* dest, int maxLen)
{
    if (!dest || maxLen <= 0) return;
    dest[0] = '\0';
    if (!tagContent) return;

    char trimmed[512];
    Trim(tagContent, trimmed, sizeof(trimmed));

    int i = 0;
    while (trimmed[i] == ' ' || trimmed[i] == '\t' || trimmed[i] == '/')
    {
        i++;
    }

    int count = 0;
    while (trimmed[i] != '\0' &&
           trimmed[i] != ' ' &&
           trimmed[i] != '\t' &&
           trimmed[i] != '\r' &&
           trimmed[i] != '\n' &&
           trimmed[i] != '/' &&
           trimmed[i] != '>' &&
           count < maxLen - 1)
    {
        dest[count++] = trimmed[i++];
    }
    dest[count] = '\0';
}

bool HtmlValidator::IsVoidTag(const char* tagName)
{
    const char* voidTags[] = {
        "area", "base", "br", "col", "embed", "hr",
        "img", "input", "link", "meta", "param", "source", "track", "wbr"
    };

    for (int i = 0; i < 14; ++i)
    {
        if (StrEqualsIgnoreCase(tagName, voidTags[i]))
        {
            return true;
        }
    }
    return false;
}

bool HtmlValidator::IsSelfClosing(const char* tagContent)
{
    char trimmed[512];
    Trim(tagContent, trimmed, sizeof(trimmed));
    int len = StrLen(trimmed);
    if (len == 0) return false;
    return trimmed[len - 1] == '/';
}

bool HtmlValidator::IsSpecialTag(const char* tagContent)
{
    char trimmed[512];
    Trim(tagContent, trimmed, sizeof(trimmed));
    if (trimmed[0] == '\0') return false;
    return trimmed[0] == '!' || trimmed[0] == '?';
}

void HtmlValidator::CleanPath(const char* src, char* dest, int maxLen)
{
    Trim(src, dest, maxLen);
    int len = StrLen(dest);
    if (len >= 2 && dest[0] == '"' && dest[len - 1] == '"')
    {
        for (int i = 0; i < len - 2; ++i)
        {
            dest[i] = dest[i + 1];
        }
        dest[len - 2] = '\0';
    }
}

bool HtmlValidator::ValidateFile(const char* rawFilePath)
{
    char filePath[512];
    CleanPath(rawFilePath, filePath, sizeof(filePath));

    cout << "\n========================================================" << endl;
    cout << "Checking file: " << filePath << endl;
    cout << "========================================================" << endl;

    FILE* file = nullptr;
    fopen_s(&file, filePath, "r");
    if (!file)
    {
        cout << "[ERROR] Could not open file: " << filePath << endl;
        cout << "Please verify the file path and accessibility." << endl;
        return false;
    }

    stack.Clear();

    int currentLine = 1;
    int currentCol = 0;
    int errorCount = 0;
    int tagCount = 0;

    bool insideTag = false;
    char tagContent[512];
    int tagContentLen = 0;
    tagContent[0] = '\0';

    int tagStartLine = 0;
    int tagStartCol = 0;

    int ch;
    while ((ch = fgetc(file)) != EOF)
    {
        char c = (char)ch;
        currentCol++;

        if (c == '<')
        {
            if (insideTag)
            {
                cout << "[ERROR] Line " << currentLine << ", Position " << currentCol
                     << ": Found '<' before previous tag was closed with '>' "
                     << "(started at Line " << tagStartLine << ", Position " << tagStartCol << ")." << endl;
                errorCount++;
            }
            insideTag = true;
            tagContentLen = 0;
            tagContent[0] = '\0';
            tagStartLine = currentLine;
            tagStartCol = currentCol;
        }
        else if (c == '>')
        {
            if (!insideTag)
            {
                cout << "[ERROR] Line " << currentLine << ", Position " << currentCol
                     << ": Found closing '>' without opening '<'." << endl;
                errorCount++;
            }
            else
            {
                insideTag = false;
                tagCount++;

                char trimmed[512];
                Trim(tagContent, trimmed, sizeof(trimmed));

                if (trimmed[0] == '\0')
                {
                    cout << "[ERROR] Line " << tagStartLine << ", Position " << tagStartCol
                         << ": Empty tag <>." << endl;
                    errorCount++;
                }
                else if (IsSpecialTag(trimmed))
                {
                }
                else if (trimmed[0] == '/')
                {
                    char tagName[64];
                    ExtractTagName(trimmed + 1, tagName, sizeof(tagName));

                    if (tagName[0] == '\0')
                    {
                        cout << "[ERROR] Line " << currentLine << ", Position " << currentCol
                             << ": Invalid closing tag </ >." << endl;
                        errorCount++;
                    }
                    else if (stack.IsEmpty())
                    {
                        cout << "[ERROR] Line " << currentLine << ", Position " << currentCol
                             << ": Unexpected closing tag </" << tagName
                             << "> - no open tags." << endl;
                        errorCount++;
                    }
                    else
                    {
                        TagInfo topTag = stack.Top();
                        if (StrEqualsIgnoreCase(topTag.name, tagName))
                        {
                            stack.Pop();
                        }
                        else
                        {
                            cout << "[ERROR] Line " << currentLine << ", Position " << currentCol
                                 << ": Tag mismatch! Expected closing tag </" << topTag.name
                                 << "> (opened at Line " << topTag.line << ", Position " << topTag.column
                                 << "), but found </" << tagName << ">." << endl;
                            errorCount++;
                            stack.Pop();
                        }
                    }
                }
                else if (IsSelfClosing(trimmed))
                {
                }
                else
                {
                    char tagName[64];
                    ExtractTagName(trimmed, tagName, sizeof(tagName));

                    if (tagName[0] == '\0')
                    {
                        cout << "[ERROR] Line " << tagStartLine << ", Position " << tagStartCol
                             << ": Failed to determine tag name." << endl;
                        errorCount++;
                    }
                    else if (IsVoidTag(tagName))
                    {
                    }
                    else
                    {
                        stack.Push(TagInfo(tagName, tagStartLine, tagStartCol));
                    }
                }
            }
        }
        else
        {
            if (insideTag)
            {
                if (tagContentLen < (int)sizeof(tagContent) - 1)
                {
                    tagContent[tagContentLen++] = c;
                    tagContent[tagContentLen] = '\0';
                }
            }
        }

        if (c == '\n')
        {
            currentLine++;
            currentCol = 0;
        }
    }

    fclose(file);

    if (insideTag)
    {
        cout << "[ERROR] End of file: Tag opened at Line " << tagStartLine
             << " (Position " << tagStartCol << ") was not closed with '>'." << endl;
        errorCount++;
    }

    if (!stack.IsEmpty())
    {
        cout << "\n[ERROR] The following open tags were not closed before end of file:" << endl;
        while (!stack.IsEmpty())
        {
            TagInfo unclosed = stack.Pop();
            cout << "  - Tag <" << unclosed.name << "> (opened at Line "
                 << unclosed.line << ", Position " << unclosed.column << ")" << endl;
            errorCount++;
        }
    }

    cout << "\n------------------ VALIDATION SUMMARY ------------------" << endl;
    cout << "Total lines processed: " << currentLine << endl;
    cout << "Total tags found:      " << tagCount << endl;
    cout << "Total errors:          " << errorCount << endl;

    if (errorCount == 0)
    {
        cout << "RESULT: FILE IS VALID! All tags properly closed, '<' and '>' are balanced." << endl;
    }
    else
    {
        cout << "RESULT: FILE IS INVALID! Please fix the errors listed above." << endl;
    }
    cout << "========================================================\n" << endl;

    return (errorCount == 0);
}
