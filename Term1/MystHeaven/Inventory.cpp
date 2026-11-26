#include "Inventory.h"
#include <fstream>

Inventory::Inventory() : entries(nullptr), count(0), difficulty(1), weapon(0), armor(-1), amulet(-1), buffTime(0), baseMaxHealth(100) {}
void Inventory::SetDifficulty(int value) { difficulty=value>=0 && value<=2 ? value:1; }
Inventory::~Inventory() { delete[] entries; }

bool Inventory::Add(const Entry& entry)
{
    if (FindId(entry.id) >= 0) return false;
    Entry* next = new Entry[count + 1];
    for (int i = 0; i < count; ++i) *(next+i) = *(entries+i);
    *(next+count) = entry;
    delete[] entries;
    entries = next;
    ++count;
    return true;
}
int Inventory::FindId(int id) const
{
    for (int i=0; i<count; ++i) if ((entries+i)->id==id) return i;
    return -1;
}
bool Inventory::Load(const char* path, const Warrior& player)
{
    delete[] entries; entries=nullptr; count=0;
    weapon=0; armor=amulet=-1; buffTime=0; baseMaxHealth=player.GetMaxHealth();
    Entry initial = {Equipment(EQUIP_WEAPON, "Old sword", player.GetWeaponPower()), 0,0,0,0,1,true};
    Add(initial);
    for (int i=0; i<player.GetEquipmentCount(); ++i)
    {
        const Equipment& item=player.GetEquipment(i);
        if (item.GetKind()==EQUIP_ELIXIR)
        {
            Entry potion = {Equipment(EQUIP_ELIXIR,"Ash blood elixir",item.GetPower()), -2-i,0,0,0,1,true};
            Add(potion);
        }
    }
    // Starting potions: 3 / 2 / 1. Each entry is individually usable.
    int wanted=3-difficulty;
    int potions=0;
    for(int i=0;i<count;++i) if((entries+i)->item.GetKind()==EQUIP_ELIXIR) ++potions;
    for(int i=potions;i<wanted;++i) { Entry extra={Equipment(EQUIP_ELIXIR,"Ash blood elixir",40),-100-i,0,0,0,1,true}; Add(extra); }
    std::ifstream input(path);
    if (!input) return false;
    char line[LINE_SIZE];
    int loaded=0;
    while (input.getline(line,LINE_SIZE))
    {
        if (*line=='#' || *line=='\0') continue;
        char parts[7*PART_SIZE];
        if (SplitText(line,'|',parts,7)!=7) continue;
        int id=TextToNumber(TextPart(parts,0));
        int level=TextToNumber(TextPart(parts,1));
        int enemyIndex=TextToNumber(TextPart(parts,2));
        int kind=TextToNumber(TextPart(parts,3));
        int power=TextToNumber(TextPart(parts,5));
        int extra=TextToNumber(TextPart(parts,6));
        if (id<1 || id>8 || level<1 || level>4 || enemyIndex<0 || enemyIndex>3 || kind<0 || kind>3 || power<0 || power>100 || extra<0 || extra>100) continue;
        Entry entry={Equipment(static_cast<EquipmentKind>(kind),TextPart(parts,4),power),id,level,enemyIndex,extra,0,false};
        if (Add(entry)) ++loaded;
    }
    return loaded==8;
}
void Inventory::Grant(int level,int enemyIndex)
{
    for (int i=0;i<count;++i)
    {
        Entry* entry=entries+i;
        if (!entry->granted && entry->level==level && entry->enemyIndex==enemyIndex)
        { entry->granted=true; entry->quantity=1; }
    }
}
int Inventory::GetCount() const
{
    int visible=0;
    for (int i=0;i<count;++i) if ((entries+i)->quantity>0) ++visible;
    return visible;
}
int Inventory::VisibleIndex(int index) const
{
    if (index<0) return -1;
    for (int i=0;i<count;++i) if ((entries+i)->quantity>0 && index--==0) return i;
    return -1;
}
bool Inventory::Describe(int index,char* text,int size) const
{
    if (size<=0) return false;
    *text='\0';
    int actual=VisibleIndex(index);
    if (actual<0) return false;
    const Entry& e=*(entries+actual);
    CopyText(text,e.item.GetName(),size);
    AppendText(text,"  |  ",size);
    if (e.item.GetKind()==EQUIP_WEAPON) AppendText(text,"DMG ",size);
    else if (e.item.GetKind()==EQUIP_ELIXIR) AppendText(text,"Heal ",size);
    else if (e.id==8) AppendText(text,"Max HP +",size);
    else if (e.item.GetKind()==EQUIP_ARMOR) AppendText(text,"Physical resist ",size);
    else AppendText(text,"Psychic resist ",size);
    AppendNumber(text,e.item.GetKind()==EQUIP_ELIXIR?e.item.GetPower()*(difficulty==0?125:(difficulty==2?80:100))/100:e.item.GetPower(),size);
    if (e.item.GetKind()==EQUIP_ARMOR || e.item.GetKind()==EQUIP_AMULET) AppendText(text,"%",size);
    if (e.id==5) AppendText(text," | Poison resist 25%",size);
    if (e.id==6) AppendText(text," | +10% DMG / 15s",size);
    if (e.id==7) AppendText(text," | Combo finisher +5",size);
    if (e.id==8) AppendText(text," | Low HP DMG +20%",size);
    if (actual==weapon || actual==armor || actual==amulet) AppendText(text,"  [EQUIPPED]",size);
    return true;
}
bool Inventory::Use(int index,Warrior& player)
{
    int actual=VisibleIndex(index);
    if (actual<0 || !player.IsAlive()) return false;
    Entry& e=*(entries+actual);
    switch (e.item.GetKind())
    {
    case EQUIP_WEAPON: weapon=actual; player.EquipWeapon(e.item); break;
    case EQUIP_ARMOR: armor=actual; break;
    case EQUIP_AMULET:
        amulet=actual;
        player.SetMaxHealth(baseMaxHealth+(e.id==8?baseMaxHealth*e.item.GetPower()/100:0));
        break;
    case EQUIP_ELIXIR:
        if (player.GetHealth()==player.GetMaxHealth() && e.extra==0) return false;
        player.Heal(e.item.GetPower()*(difficulty==0?125:(difficulty==2?80:100))/100);
        if (e.extra>0) buffTime=15.0f;
        --e.quantity;
        break;
    }
    return true;
}
bool Inventory::Heal(Warrior& player)
{
    if (!player.IsAlive() || player.GetHealth()>=player.GetMaxHealth()) return false;
    int visible=0;
    for(int i=0;i<count;++i)
    {
        const Entry& e=*(entries+i);
        if(e.quantity<=0) continue;
        if(e.item.GetKind()==EQUIP_ELIXIR) return Use(visible,player);
        ++visible;
    }
    return false;
}
void Inventory::Update(float dt) { if (dt>0 && buffTime>0) { buffTime-=dt; if(buffTime<0) buffTime=0; } }
int Inventory::ModifyDamage(int damage,int combo,const Warrior& player) const
{
    if (weapon>=0 && (entries+weapon)->id==7 && combo==3) damage+=(entries+weapon)->extra;
    if (buffTime>0) damage=damage*110/100;
    if (amulet>=0 && (entries+amulet)->id==8 && player.GetHealth()*5<player.GetMaxHealth()) damage=damage*120/100;
    return damage;
}
int Inventory::ReduceDamage(int damage,DamageType type) const
{
    int resist=0;
    if (type==DAMAGE_PHYSICAL && armor>=0) resist=(entries+armor)->item.GetPower();
    if (type==DAMAGE_PSYCHIC && amulet>=0 && (entries+amulet)->id==4) resist=(entries+amulet)->item.GetPower();
    int result=damage*(100-resist)/100;
    return result<1 && damage>0?1:result;
}
int Inventory::GetPoisonResistance() const { return armor>=0 && (entries+armor)->id==5 ? (entries+armor)->extra:0; }

void Inventory::AddPotion(){int id=-1000;while(FindId(id)>=0)--id;Entry e={Equipment(EQUIP_ELIXIR,"Ash blood elixir",40),id,0,0,0,1,true};Add(e);}

bool Inventory::WriteState(std::ostream& out) const
{
    out << count << ' ' << (entries+weapon)->id << ' ' << (armor<0?-999:(entries+armor)->id) << ' ' << (amulet<0?-999:(entries+amulet)->id) << '\n';
    for(int i=0;i<count;++i){const Entry& e=*(entries+i);out<<e.id<<' '<<e.quantity<<' '<<e.granted<<'\n';}
    return !!out;
}
bool Inventory::ReadState(std::istream& in, Warrior& player)
{
    int n,w,a,m;
    if(!(in>>n>>w>>a>>m)||n<count||n>128)return false;
    int original=count;
    for(int i=0;i<n;++i){
        int id,q,g;if(!(in>>id>>q>>g)||q<0||q>1||g<0||g>1||q>g)return false;
        if(i<original){if((entries+i)->id!=id)return false;}
        else {if(id!=-1000-(i-original))return false;AddPotion();}
        Entry& e=*(entries+i);e.quantity=q;e.granted=g!=0;
        if(e.item.GetKind()!=EQUIP_ELIXIR&&g!=q)return false;
    }
    weapon=FindId(w);armor=a==-999?-1:FindId(a);amulet=m==-999?-1:FindId(m);
    if(weapon<0||(entries+weapon)->item.GetKind()!=EQUIP_WEAPON||!(entries+weapon)->quantity)return false;
    if(a!=-999&&(armor<0||(entries+armor)->item.GetKind()!=EQUIP_ARMOR||!(entries+armor)->quantity))return false;
    if(m!=-999&&(amulet<0||(entries+amulet)->item.GetKind()!=EQUIP_AMULET||!(entries+amulet)->quantity))return false;
    player.EquipWeapon((entries+weapon)->item);
    player.SetMaxHealth(baseMaxHealth+(amulet>=0&&(entries+amulet)->id==8?baseMaxHealth*(entries+amulet)->item.GetPower()/100:0));
    buffTime=0;return true;
}
