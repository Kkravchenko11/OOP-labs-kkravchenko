#include "TextUtils.h"

int TextLength(const char* text)
{
    int length = 0;
    while (*(text + length) != '\0')
    {
        ++length;
    }
    return length;
}

void CopyText(char* destination, const char* source, int destinationSize)
{
    if (destinationSize <= 0)
    {
        return;
    }
    int i = 0;
    while (i < destinationSize - 1 && *(source + i) != '\0')
    {
        *(destination + i) = *(source + i);
        ++i;
    }
    *(destination + i) = '\0';
}

void AppendText(char* destination, const char* source, int destinationSize)
{
    int length = TextLength(destination);
    if (length >= destinationSize - 1)
    {
        return;
    }
    CopyText(destination + length, source, destinationSize - length);
}

void AppendNumber(char* destination, int value, int destinationSize)
{
    char digits[16];
    int count = 0;
    bool negative = value < 0;
    long long rest = value;
    if (negative)
    {
        rest = -rest;
    }
    if (rest == 0)
    {
        *(digits + count) = '0';
        ++count;
    }
    while (rest > 0)
    {
        *(digits + count) = static_cast<char>('0' + rest % 10);
        rest /= 10;
        ++count;
    }
    char text[20];
    int length = 0;
    if (negative)
    {
        *(text + length) = '-';
        ++length;
    }
    for (int i = count - 1; i >= 0; --i)
    {
        *(text + length) = *(digits + i);
        ++length;
    }
    *(text + length) = '\0';
    AppendText(destination, text, destinationSize);
}

bool TextEquals(const char* first, const char* second)
{
    int i = 0;
    while (*(first + i) != '\0' && *(first + i) == *(second + i))
    {
        ++i;
    }
    return *(first + i) == *(second + i);
}

bool TextContains(const char* text, const char* part)
{
    int partLength = TextLength(part);
    if (partLength == 0)
    {
        return true;
    }
    int textLength = TextLength(text);
    for (int start = 0; start + partLength <= textLength; ++start)
    {
        int i = 0;
        while (i < partLength && *(text + start + i) == *(part + i))
        {
            ++i;
        }
        if (i == partLength)
        {
            return true;
        }
    }
    return false;
}

int TextToNumber(const char* text)
{
    int i = 0;
    while (*(text + i) == ' ')
    {
        ++i;
    }
    bool negative = false;
    if (*(text + i) == '-')
    {
        negative = true;
        ++i;
    }
    long long result = 0;
    while (*(text + i) >= '0' && *(text + i) <= '9' && result < 1000000000)
    {
        result = result * 10 + (*(text + i) - '0');
        ++i;
    }
    return static_cast<int>(negative ? -result : result);
}

int ClampValue(int value, int low, int high)
{
    if (value < low)
    {
        return low;
    }
    if (value > high)
    {
        return high;
    }
    return value;
}

int SplitText(const char* text, char separator, char* parts, int maxParts)
{
    if (maxParts <= 0)
    {
        return 0;
    }
    int count = 0;
    int position = 0;
    *TextPart(parts, 0) = '\0';
    for (int i = 0; *(text + i) != '\0'; ++i)
    {
        char symbol = *(text + i);
        if (symbol == separator)
        {
            *(TextPart(parts, count) + position) = '\0';
            if (count + 1 >= maxParts)
            {
                return count + 1;
            }
            ++count;
            position = 0;
            *TextPart(parts, count) = '\0';
        }
        else if (position < PART_SIZE - 1)
        {
            *(TextPart(parts, count) + position) = symbol;
            ++position;
        }
    }
    *(TextPart(parts, count) + position) = '\0';
    return count + 1;
}
