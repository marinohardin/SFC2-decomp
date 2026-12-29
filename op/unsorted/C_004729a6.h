// C_004729a6: a team description, destroyed by 0x004729a6.
// Evidence:  page (no unit or class evidence; original file unknown)

#ifndef C_004729a6_h
#define C_004729a6_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: the class of the vector's elements, whose non-virtual destructor is 0x004729a6;
// name and members unknown.
// HYPOTHESIS: an entry of the six at +0x40, one per ship (0x0060cb1b sends the strings and the
// id as a tNetMsg_kShipScriptDescription when m_00 is set).
struct C_004729a6_ship
{
    C_004729a6_ship();
    ~C_004729a6_ship();
    bool m_00;
    int m_04;
    tString m_08;
    tString m_30;
    int m_58;
};

// HYPOTHESIS: the class of the vector's elements, whose non-virtual destructor is 0x004729a6;
// name unknown. 0x0060cb1b reads a team description from it.
class C_004729a6
{
public:
    C_004729a6();
    ~C_004729a6();
    // HYPOTHESIS: a string (the destructor ends in tString's).
    tString m_00;
    char m_28[4];
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    C_004729a6_ship m_40[6];
};

#endif
