#include "Battle.h"
#include "Story.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <cstring>

using namespace std;

int main()
{
    Battle game;
    const char *save = "story_encounter_test.txt";
    const char *old = "story_encounter_old_test.txt";
    assert(game.Load("data/mystheaven.txt"));
    for (int level = 1; level <= 4; ++level)
    {
        const float marker = Story::NoteX(level);
        assert(!game.ShouldReadStory(marker - 80, 500));
        assert(!game.ShouldReadStory(game.GetEnemyX(level == 4 ? 0 : 3) + 20, 500));
        if (level < 4)
        {
            assert(game.ShouldReadStory(marker, 90));
            for (int i = 0; i < game.GetEnemyCount(); ++i)
                const_cast<Enemy *>(game.GetEnemy(i))->SetHealth(0);
        }
        assert(game.ShouldReadStory(marker, 500));
        game.MarkStoryRead();
        assert(!game.ShouldReadStory(marker + 120, 500));
        assert(game.SaveProgress(save, marker));
        Battle restored;
        float x = 0;
        assert(restored.LoadProgress(save, x));
        assert(!restored.ShouldReadStory(marker, 500));
        if (level == 1)
        {
            std::ifstream input(save);
            std::ofstream output(old);
            char line[8192]{};
            while (input.getline(line, sizeof line) && std::strncmp(line, "STORY_1", sizeof "STORY_1" - 1) != 0)
                output << line << '\n';
            output.close();
            assert(restored.LoadProgress(old, x));
            assert(restored.ShouldReadStory(marker, 500));
        }
        if (level < 4)
            assert(game.NextLevel());
    }
    std::remove(save);
    std::remove(old);
    std::cout << "Story encounters and legacy save: PASS\n";
}
