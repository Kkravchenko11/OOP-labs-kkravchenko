#include "Story.h"
#include "WorldMap.h"
const char* Story::Title(int scene)
{
    switch(scene){case 1:return "THE GREAT FALL";case 2:return "THE SUNKEN CATHEDRAL";case 3:return "THE BLOODTHORN FOREST";case 4:return "THE CITADEL OF THE FALLEN";case 5:return "NEW KING";case 6:return "A CAPTAIN'S ORDERS";case 7:return "THE LAST PRAYER";case 8:return "THE BROKEN SEAL";case 9:return "THE KING'S CONFESSION";default:return "MYSTHEAVEN";}
}
const char* Story::Text(int scene)
{
    switch(scene){
    case 1:return "Seven gods once bound the Abyss beneath the Heart of Heaven.\n\nA king sought to save his dying kingdom and escape death itself. His ritual shattered the seal. The Great Fall began.\n\nYou awaken among the ashes, with no memory of your name. A broken sword and a distant cathedral are all that remain. Find the truth.";
    case 2:return "Beneath the drowned cathedral, the prayers of the dead still echo.\n\nThe monks guarded the secret of the Heart. Search their writings. You have walked these halls before, though you cannot remember when.";
    case 3:return "The forest drinks the blood of the fallen. Its roots carry fragments of the past.\n\nYou were the captain of the royal guard. You died during the king's ritual, and the broken seal brought you back.\n\nThe road to the citadel lies ahead.";
    case 4:return "The throne still stands above the abyss. The Fallen King waits within.\n\nKing: You returned, captain. I tried to save them all. I cannot hold the darkness any longer.\n\nWarrior: Then I will end what we began.";
    case 5:return "The king falls. The Heart of Heaven beats beneath the shattered throne.\n\nYou understand at last: destroying it would free the Abyss. Someone must bear the seal.\n\nYou take the fallen king's place. The darkness binds itself to your blood. MystHeaven lives, but its new ruler will never be free.\n\nTHE END - NEW KING";
    case 6:return "Royal orders, stained with ash: Captain, bring the guard to the citadel. The king's ritual must not be disturbed. The Heart will save us all.";
    case 7:return "A monk's final prayer: Seven gods forged the Heart not as a gift, but as a prison. The king must never open it. Forgive us for our silence.";
    case 8:return "A torn journal: I saw the captain fall beside the altar. When the seal broke, his body vanished. Something in the darkness refused to let him die.";
    case 9:return "The king's confession: I feared the end of my people, and I feared my own death. I mistook the prison for salvation. Now the throne demands a keeper.";
    default:return "";}
}
float Story::NoteX(int level){float x=level==4?900.0f:WorldMap::Width(level)*0.35f;while(WorldMap::IsGap(level,x))x+=20;return x;}
