#include "WorldMap.h"
float WorldMap::Width(int level){return level==4?3000.0f:6000.0f+(level-1)*1000.0f;}
int WorldMap::GapCount(int level){return level==4?0:3;}
float WorldMap::GapX(int level,int index){return 1250.0f+index*(Width(level)-1800.0f)/3;}
float WorldMap::GapWidth(){return 105;}
bool WorldMap::IsGap(int level,float x){for(int i=0;i<GapCount(level);++i)if(x>GapX(level,i)&&x<GapX(level,i)+GapWidth())return true;return false;}
int WorldMap::PlatformCount(int level){return level==4?0:18;}
float WorldMap::PlatformX(int level,int index){if(index<6)return 440.0f+index*(Width(level)-1000)/6;
    int group=(index-6)/6, step=(index-6)%6;
    return Width(level)*(group==0?0.25f:0.58f)+step*115.0f;}
float WorldMap::PlatformY(int index){return index<6?(index%2?420.0f:430.0f):410.0f-80.0f*((index-6)%6);}
float WorldMap::PlatformWidth(){return 165;}
float WorldMap::CheckpointX(int level,int index){float x=index==0?180.0f:(level==4?650.0f:Width(level)*0.50f);while(IsGap(level,x))x+=20;return x;}
float WorldMap::EnemyX(int level,int index){if(level==4)return 1500;float x=700+index*(Width(level)-1400)/7;while(IsGap(level,x+20))x+=120;return x;}

int WorldMap::GateCount(int level){return level==4?1:level==3?3:2;}
int WorldMap::GateTarget(int level,int index){
    if(index<0||index>=GateCount(level))return 0;
    if(level==1)return index==0?2:3;
    if(level==2)return index==0?1:3;
    if(level==3)return index==0?1:index==1?2:4;
    return level==4?3:0;
}
float WorldMap::GateX(int level,int index){
    if(level==1&&index==0)return Width(level)-100;
    if(level==2&&index==1)return Width(level)-100;
    if(level==3&&index==2)return Width(level)-100;
    if((level==1&&index==1)||(level==3&&index==1)){
        float x=Width(level)*0.72f;while(IsGap(level,x)||IsGap(level,x+40)||IsGap(level,x-40))x+=50;return x;
    }
    return 65;
}
float WorldMap::ArrivalX(int from,int to){
    for(int i=0;i<GateCount(to);++i)if(GateTarget(to,i)==from){float x=GateX(to,i);
        float arrival=x>Width(to)-250?x-135:x<200?x+220:x-145;
        // Arrival coordinates are the left edge of the player, not its center.
        for(int attempt=0;attempt<30;++attempt){
            if(arrival>=0 && arrival<=Width(to)-40 && !IsGap(to,arrival+20))return arrival;
            arrival-=20;
        }
        return 100;}
    return 100;
}

int WorldMap::SecretCount(int level){return level>=1&&level<=3?2:0;}
float WorldMap::SecretX(int level,int index){return PlatformX(level,index==0?10:16)+82.5f;}
float WorldMap::SecretFeet(int index){return PlatformY(index==0?10:16);}
