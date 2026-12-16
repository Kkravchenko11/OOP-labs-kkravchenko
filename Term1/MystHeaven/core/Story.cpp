#include "Story.h"
#include "WorldMap.h"
#include <cstddef>

using namespace std;

const char *Story::Title(int scene)
{
    switch (scene)
    {
    case 1:
        return "THE GREAT FALL";
    case 2:
        return "THE SUNKEN CATHEDRAL";
    case 3:
        return "THE BLOODTHORN FOREST";
    case 4:
        return "THE CITADEL OF THE FALLEN";
    case 5:
        return "NEW KING";
    case 6:
        return "ROYAL ORDERS";
    case 7:
        return "THE LAST PRAYER";
    case 8:
        return "THE BROKEN SEAL";
    case 9:
        return "THE KING'S CONFESSION";
    default:
        return "MYSTHEAVEN";
    }
}
const char *Story::Text(int scene)
{
    switch (scene)
    {
    case 1:
        return "Seven gods once bound the Abyss beneath the Heart of Heaven.\n\nA king sought to "
               "save his dying kingdom and escape death itself. His ritual shattered the seal. The "
               "Great Fall began.\n\nYou awaken among the ashes, with no memory of your name. A "
               "broken sword and a distant cathedral are all that remain. Find the truth.";
    case 2:
        return "Beneath the drowned cathedral, the prayers of the dead still echo.\n\nThe monks "
               "guarded the secret of the Heart. Search their writings. You have walked these "
               "halls before, though you cannot remember when.";
    case 3:
        return "The forest drinks the blood of the fallen. Its roots carry fragments of the "
               "past.\n\nYou were the royal assassin. You died during the king's ritual, and the "
               "broken seal brought you back.\n\nThe road to the citadel lies ahead.";
    case 4:
        return "The throne still stands above the abyss. The Fallen King waits within.\n\nKing: "
               "You returned, assassin. I tried to save them all. I cannot hold the darkness any "
               "longer.\n\nAssassin: Then I will end what we began.";
    case 5:
        return "The king falls. The Heart of Heaven beats beneath the shattered throne.\n\nYou "
               "understand at last: destroying it would free the Abyss. Someone must bear the "
               "seal.\n\nYou take the fallen king's place. The darkness binds itself to your "
               "blood. MystHeaven lives, but its new ruler will never be free.\n\nTHE END - NEW "
               "KING";
    case 6:
        return "Assassin, return to the citadel before the last bell. Bring the key I gave you. "
               "When the monks begin to sing, lock the chapel doors from the outside. "
               "Even if you hear my voice begging you to open them.";
    case 7:
        return "Water rose over the altar steps. We sang until only Brother Ilan could still draw breath. "
               "Through the door I heard a key turn. The assassin had come back for us. "
               "Gods, forgive me. I told him where the king had hidden the Heart.";
    case 8:
        return "The roots still hold the shape of his hand. I found a chapel key between the fingers. "
               "I watched the assassin die at the altar. I closed those fingers myself. "
               "This morning the roots opened. A trail of wet footprints led back to the ashes.";
    case 9:
        return "I heard you turn the key. For one breath I thought you had come to kill me. "
               "You carried the monks out first. I had forgotten a man could disobey me out of kindness. "
               "The Heart needs a keeper. If you take my place, leave the doors open.";
    default:
        return "";
    }
}
float Story::NoteX(int level)
{
    // The king advances as soon as the player enters the hall.
    float x = level == 4 ? 360.0f : WorldMap::Width(level) * 0.35f;
    while (WorldMap::IsGap(level, x))
        x += 20;
    return x;
}
