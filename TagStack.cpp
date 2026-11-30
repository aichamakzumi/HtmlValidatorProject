#include "TagStack.h"

TagInfo::TagInfo()
{
    this->name[0] = '\0';
    this->line = 0;
    this->column = 0;
}

TagInfo::TagInfo(const char* name, int line, int column)
{
    int i = 0;
    if (name)
    {
        while (name[i] != '\0' && i < 63)
        {
            this->name[i] = name[i];
            i++;
        }
    }
    this->name[i] = '\0';
    this->line = line;
    this->column = column;
}

TagStack::Node::Node(const TagInfo& data, Node* next)
{
    this->data = data;
    this->next = next;
}

TagStack::TagStack()
{
    this->top = nullptr;
    this->count = 0;
}

TagStack::TagStack(const TagStack& other)
{
    this->top = nullptr;
    this->count = 0;

    if (other.top == nullptr)
    {
        return;
    }

    Node* current = other.top;
    Node* newTop = nullptr;
    Node* last = nullptr;

    while (current != nullptr)
    {
        Node* newNode = new Node(current->data);
        if (newTop == nullptr)
        {
            newTop = newNode;
            last = newNode;
        }
        else
        {
            last->next = newNode;
            last = newNode;
        }
        current = current->next;
    }

    this->top = newTop;
    this->count = other.count;
}

TagStack::~TagStack()
{
    this->Clear();
}

TagStack& TagStack::operator=(const TagStack& other)
{
    if (this == &other)
    {
        return *this;
    }

    this->Clear();

    if (other.top == nullptr)
    {
        return *this;
    }

    Node* current = other.top;
    Node* newTop = nullptr;
    Node* last = nullptr;

    while (current != nullptr)
    {
        Node* newNode = new Node(current->data);
        if (newTop == nullptr)
        {
            newTop = newNode;
            last = newNode;
        }
        else
        {
            last->next = newNode;
            last = newNode;
        }
        current = current->next;
    }

    this->top = newTop;
    this->count = other.count;
    return *this;
}

void TagStack::Push(const TagInfo& tag)
{
    Node* newNode = new Node(tag, this->top);
    this->top = newNode;
    this->count++;
}

TagInfo TagStack::Pop()
{
    if (this->IsEmpty())
    {
        return TagInfo();
    }

    Node* temp = this->top;
    TagInfo data = temp->data;
    this->top = this->top->next;
    delete temp;
    this->count--;
    return data;
}

TagInfo TagStack::Top() const
{
    if (this->IsEmpty())
    {
        return TagInfo();
    }

    return this->top->data;
}

bool TagStack::IsEmpty() const
{
    return this->top == nullptr;
}

int TagStack::GetCount() const
{
    return this->count;
}

void TagStack::Clear()
{
    while (!this->IsEmpty())
    {
        this->Pop();
    }
}
