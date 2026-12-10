#pragma once

const int NAME_SIZE = 64;
const int TEXT_SIZE = 256;
const int LINE_SIZE = 1024;
const int DESCRIBE_SIZE = 4096;
const int PART_SIZE = LINE_SIZE;

int TextLength(const char* text);
void CopyText(char* destination, const char* source, int destinationSize);
void AppendText(char* destination, const char* source, int destinationSize);
void AppendNumber(char* destination, int value, int destinationSize);
bool TextEquals(const char* first, const char* second);
bool TextContains(const char* text, const char* part);
int TextToNumber(const char* text);
int ClampValue(int value, int low, int high);

int SplitText(const char* text, char separator, char* parts, int maxParts);

inline char* TextPart(char* parts, int index)
{
    return parts + index * PART_SIZE;
}

inline const char* TextPart(const char* parts, int index)
{
    return parts + index * PART_SIZE;
}
