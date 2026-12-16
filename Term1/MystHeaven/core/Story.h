#ifndef MYSTHEAVEN_STORY_H_INCLUDED
#define MYSTHEAVEN_STORY_H_INCLUDED
#include <cstddef>

using namespace std;

class Story
{
  public:
    static const char *Title(int scene);
    static const char *Text(int scene);
    static float NoteX(int level);
};

#endif
