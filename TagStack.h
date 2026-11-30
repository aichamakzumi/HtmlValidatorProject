#pragma once

struct TagInfo
{
    char name[64];
    int line;
    int column;

    TagInfo();
    TagInfo(const char* name, int line, int column);
};

class TagStack
{
private:
    struct Node
    {
        TagInfo data;
        Node* next;

        Node(const TagInfo& data, Node* next = nullptr);
    };

    Node* top;
    int count;

public:
    TagStack();
    TagStack(const TagStack& other);
    ~TagStack();

    TagStack& operator=(const TagStack& other);

    void Push(const TagInfo& tag);
    TagInfo Pop();
    TagInfo Top() const;

    bool IsEmpty() const;
    int GetCount() const;
    void Clear();
};
