#pragma once
#include "TagStack.h"

class HtmlValidator
{
private:
    TagStack stack;

    static int StrLen(const char* str);
    static void StrCopy(char* dest, const char* src, int maxLen);
    static bool StrEqualsIgnoreCase(const char* s1, const char* s2);
    static void Trim(const char* src, char* dest, int maxLen);
    static void ExtractTagName(const char* tagContent, char* dest, int maxLen);
    static bool IsVoidTag(const char* tagName);
    static bool IsSelfClosing(const char* tagContent);
    static bool IsSpecialTag(const char* tagContent);
    static void CleanPath(const char* src, char* dest, int maxLen);

public:
    HtmlValidator();
    ~HtmlValidator();

    bool ValidateFile(const char* filePath);
};
