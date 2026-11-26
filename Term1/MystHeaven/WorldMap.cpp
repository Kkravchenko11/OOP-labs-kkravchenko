#include "WorldMap.h"
float WorldMap::Width(int level){return level==4?3000.0f:6000.0f+(level-1)*1000.0f;}
int WorldMap::GapCount(int level){return level==4?0:3;}
float WorldMap::GapX(int level,int index){return 1250.0f+index*(Width(level)-1800.0f)/3;}
float WorldMap::GapWidth(){return 105;}
bool WorldMap::IsGap(int level,float x){for(int i=0;i<GapCount(level);++i)if(x>GapX(level,i)&&x<GapX(level,i)+GapWidth())return true;return false;}
int WorldMap::PlatformCount(int level){return level==4?0:6;}
float WorldMap::PlatformX(int level,int index){return 440.0f+index*(Width(level)-1000)/6;}
float WorldMap::PlatformY(int index){return index%2?420.0f:430.0f;}
float WorldMap::PlatformWidth(){return 165;}
float WorldMap::CheckpointX(int level,int index){float x=index==0?180.0f:(level==4?650.0f:Width(level)*0.50f);while(IsGap(level,x))x+=20;return x;}
float WorldMap::EnemyX(int level,int index){if(level==4)return 1500;float x=700+index*(Width(level)-1400)/7;while(IsGap(level,x+20))x+=120;return x;}
