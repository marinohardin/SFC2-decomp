// Unit:      unsorted/fn_0060D000.cpp
// Functions: 0x0060d066 to 0x0060d46f, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Tiger/tstring.h"
#include "Tiger/tcglue.h"
#include "unsorted/fn_0052da2a_owner.h"
#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: an owned object whose virtual destructor is in slot 0.
class C_0060d066_first
{
public:
    virtual ~C_0060d066_first();
};

// HYPOTHESIS: an owned object whose virtual destructor is in slot 5.
class C_0060d066_second
{
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual ~C_0060d066_second();
};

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
    void fn_0060d42f();
    void fn_0060d46f(int aIndex, bool aFlag);

    int m_00;
    C_0060d066_first *m_04;
    C_0060d066_second *m_08;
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
