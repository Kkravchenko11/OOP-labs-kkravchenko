#ifndef MYSTHEAVEN_TEXTUTILS_H_INCLUDED
#define MYSTHEAVEN_TEXTUTILS_H_INCLUDED
#include <cstddef>

using namespace std;

const int NAME_SIZE = 64;
const int TEXT_SIZE = 256;
const int LINE_SIZE = 1024;
const int DESCRIBE_SIZE = 4096;
const int PART_SIZE = LINE_SIZE;

class TextUtils
{
  public:
    static int TextLength(const char *text);
    static void CopyText(char *destination, const char *source, int destinationSize);
    static void AppendText(char *destination, const char *source, int destinationSize);
    static void AppendNumber(char *destination, int value, int destinationSize);
    static bool TextEquals(const char *first, const char *second);
    static bool TextContains(const char *text, const char *part);
    static int TextToNumber(const char *text);
    static int ClampValue(int value, int low, int high);
    static int SplitText(const char *text, char separator, char *parts, int maxParts);
    static char *TextPart(char *parts, int index);
    static const char *TextPart(const char *parts, int index);
};
#endif
