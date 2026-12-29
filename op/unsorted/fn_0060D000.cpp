// Unit:      unsorted/fn_0060D000.cpp
// Functions: 0x0060d066 to 0x0060d46f, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <typeinfo>
#include <vector>

#include "Tiger/tstring.h"
#include "Tiger/tcglue.h"
#include "dmp3d/common/texBmp.h"
#include "Source/Scripting/ScriptMapData.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_0052da2a_owner.h"
#include "unsorted/fn_00533b53_owner.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tMapObject.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: a short record with a name; -1 in m_00 marks an unused one.
struct C_0060d066_record
{
    short m_00;
    short m_02;
    char m_04[0x20];
};

// HYPOTHESIS: the class is unknown. One class for the unit's functions: the destructor's last
// member ends at +0x6c, where the ten records of 0x0060d204 start. Member names and the meaning
// of the strings are unknown.
class C_0060d066
{
public:
    ~C_0060d066();
    int fn_0060d0d4(tString &aName);
    int fn_0060d1bb(const char *aName);
    void fn_0060d204();
    void fn_0060d21e();
    void fn_0060d234();
    void fn_0060d333();
    void fn_0060d42f();
    void fn_0060d46f(int aIndex, bool aFlag);

    bool m_00;
    tMissionMap *m_04;
    tTexBmp *m_08;
    tString m_0c;
    std::string m_34;
    tString m_44;
    C_0060d066_record m_6c[10];
};

// FUNCTION: STARFLEETOP 0x0060d066
C_0060d066::~C_0060d066()
{
    if (m_08)
    {
        delete m_08;
        m_08 = 0;
    }
    if (m_04)
    {
        delete m_04;
        m_04 = 0;
    }
}

// HYPOTHESIS: the return type; the original leaves the map in eax.
// FUNCTION: STARFLEETOP 0x0060d0d4
int C_0060d066::fn_0060d0d4(tString &aName)
{
    m_04 = new tMissionMap;
    fn_0060d204();
    if (!m_08)
    {
        if (aName.mStrLen() > 0)
        {
            m_34 = aName.mCharStr(0);
            fn_0060d21e();
        }
    }
    else
    {
        if (m_08->mInit(m_0c.mCharStr(0)))
        {
            m_34 = aName.mCharStr(0);
            m_08->mLock();
            fn_0060d333();
            m_08->mDone();
        }
        else
            throw "Unable to open mission file";
    }
    return (int)m_04;
}

// FUNCTION: STARFLEETOP 0x0060d1bb
int C_0060d066::fn_0060d1bb(const char *aName)
{
    tString name(aName);
    return fn_0060d0d4(name);
}

// FUNCTION: STARFLEETOP 0x0060d204
void C_0060d066::fn_0060d204()
{
    for (int i = 0; i < 10; i++)
    {
        m_6c[i].m_00 = -1;
        m_6c[i].m_02 = -1;
        m_6c[i].m_04[0] = 0;
    }
}

// FUNCTION: STARFLEETOP 0x0060d21e
void C_0060d066::fn_0060d21e()
{
    fn_0060d234();
    if (m_00 == true)
        fn_0060d42f();
}

C_0060e11e *fn_0060e11e();

// MATCH-ONLY: fn_00967af4_type declares its slot 2 without the argument 0x0060d234 gives it.
class fn_0060d234_slots
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3(int a1);
};

void __stdcall fn_0060e9fa(int param_1);
void __stdcall fn_0060ea62(int param_1);

// MATCH-ONLY: the original loads ecx with the map before 0x0060e9fa and 0x0060ea62, as for members;
// their claimed symbols are free __stdcall functions, so they are called through a member pointer.
union fn_0060d234_call
{
    void (__stdcall *plain)(int);
    void (tMissionMap::*member)(tMapPoint);
};

// Fills the mission map from the script's map that has the name in m_34.
// FUNCTION: STARFLEETOP 0x0060d234
void C_0060d066::fn_0060d234()
{
    C_0060e11e *script = fn_0060e11e();
    if (!script)
        return;
    // HYPOTHESIS: the elements are tScriptMapData; m_94 of the script is the end of their vector.
    fn_00533b53_owner *last = *(fn_00533b53_owner **)script->m_94;
    fn_00533b53_owner *map = (fn_00533b53_owner *)script->m_90;
    for (; map != last; ++map)
        if (map->fn_00533b53(m_34))
            break;
    if (map == *(fn_00533b53_owner **)script->m_94)
        return;

    tMapObjectPoint size = ((const tScriptMapData *)map)->mGetMapDimension();
    m_04->fn_0060e7a5(size.fY, size.fX);
    tMapPoint first;
    tMapPoint second;
    first.x = (short)(size.fX - 1);
    first.y = 0;
    second.x = 0;
    second.y = (short)(size.fY - 1);
    fn_0060d234_call start;
    start.plain = fn_0060e9fa;
    (m_04->*start.member)(first);
    fn_0060d234_call end;
    end.plain = fn_0060ea62;
    (m_04->*end.member)(second);
    if (g_00967af4->vfunction4())
        ((fn_0060d234_slots *)g_00967af4)->vfunction3(0);

    // MATCH-ONLY: the call goes to 0x00533b6b, which returns the address of the member at 0x08 and
    // is named type_info::raw_name in the symbol table (identical bodies fold to one address).
    const std::vector<tMapObject> &items = *(const std::vector<tMapObject> *)((const type_info *)map)->raw_name();
    for (unsigned int i = 0; i < items.size(); i++)
    {
        const tMapObject &item = items[i];
        m_04->dc_PlaceObject(item.m04, item.m20.m_field0, item.m20.m_field4);
    }
}

// Finds the corners of the area that the bitmap marks with 1.
// FUNCTION: STARFLEETOP 0x0060d333
void C_0060d066::fn_0060d333()
{
    if (m_08->field_110 != 0x100 || m_08->field_114 != 0x100)
        return;
    m_04->fn_0060e7a5(0x100, 0x100);
    tMapPoint first;
    tMapPoint second;
    first.x = -1;
    first.y = 0x101;
    second.x = 0x101;
    second.y = -1;
    const char *pixel = (const char *)m_08->field_13c;
    for (unsigned short y = 0; y < 0x100; y++)
    {
        for (unsigned short x = 0; x < 0x100; x++)
        {
            char kind = *pixel;
            if (kind != 0 && kind == 1)
            {
                if (first.x < x)
                    first.x = x;
                if (first.y > y)
                    first.y = y;
                if (second.x > x)
                    second.x = x;
                if (second.y < y)
                    second.y = y;
            }
            pixel++;
        }
    }
    if (first.x < 0)
    {
        first.x = 0x100;
        first.y = -1;
        second.x = -1;
        second.y = 0x100;
    }
    fn_0060d234_call start;
    start.plain = fn_0060e9fa;
    (m_04->*start.member)(first);
    fn_0060d234_call end;
    end.plain = fn_0060ea62;
    (m_04->*end.member)(second);
    if (m_00 == true)
        fn_0060d42f();
}

// FUNCTION: STARFLEETOP 0x0060d42f
void C_0060d066::fn_0060d42f()
{
    bool first = true;
    int i = 9;
    do
    {
        if (m_6c[i].m_00 != -1 && !m_6c[i].m_04[0])
        {
            fn_0060d46f(i, first);
            first = false;
        }
    } while (i--);
}

// MATCH-ONLY: 0x0052da2a and 0x0052da42 are declared void, but they return the text their callee
// leaves in eax; the call goes through this type to use it.
typedef const tString &(fn_0052da2a_owner::*fn_0060d46f_text)(bool);

// FUNCTION: STARFLEETOP 0x0060d46f
void C_0060d066::fn_0060d46f(int aIndex, bool aFlag)
{
    fn_0052da2a_owner *owner = (fn_0052da2a_owner *)&gObject_0096ed60;
    tString text;
    text = aIndex >= 7 ? (owner->*(fn_0060d46f_text)&fn_0052da2a_owner::fn_0052da2a)(aFlag)
                       : (owner->*(fn_0060d46f_text)&fn_0052da2a_owner::fn_0052da42)(aFlag);
    clib::strcpy(m_6c[aIndex].m_04, text.mCharStr(0));
}
