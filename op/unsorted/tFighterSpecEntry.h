//	tFighterSpecEntry.h: tFighterSpecEntry, a fighter's entry in a specification table.
// Evidence:  class (RTTI: base nDataStore::tStreamable, vftable 0x007b3328; original file unknown)

#ifndef tFighterSpecEntry_h
#define tFighterSpecEntry_h 1

#include <string>

#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: the array at tFighterSpecEntry +0x70 has five elements of size 0x28.
struct fn_0058a1f6_element
{
    fn_0058a1f6_element();

    long field_00;
    std::string field_04;
    std::string field_14;
    long field_24;
};

// RTTI names the class and its base. Constructor 0x0058a100 gives the string positions and array extent.
// HYPOTHESIS: the remaining fields are longs at the offsets written by the initializer.
class tFighterSpecEntry : public nDataStore::tStreamable
{
public:
    // body at 0x0058a100 (ret 4): copies fields of the ship its argument points at (slots 3 and 9
    // and 0x0055d2b3, 0x0054deec and 0x0053434b on it), or calls 0x0058a2e5 when that is null.
    // HYPOTHESIS: a pointer to the class of the 0x300-byte records 0x0058c20c walks, which is not
    // identified yet.
    tFighterSpecEntry(const void* param_1);
    // body at 0x0058d1b2: the memberwise copy the compiler writes, so it stays undeclared.
    virtual ~tFighterSpecEntry();
    // slots 1 and 2 (0x0058a32b, 0x0058a42d).
    virtual void StreamOut(nDataStore::tOutput& output) const;
    virtual void StreamIn(nDataStore::tInput& input);
    void fn_0058a2e5();
    // HYPOTHESIS: reads the members from one line of text; the members it fills are this class's.
    bool fn_0058a589(const std::string& text);
    // 0x0058a589 calls it on itself; it does not read the entry.
    int fn_0058a522(const std::string& name);
    // 0x0058d0f1 is the memberwise assignment the compiler writes, so it stays undeclared too.

    // Public: 0x0058c202 compares field_0c and field_40 directly.
    long field_0c;

    std::string field_10;	// read in place by 0x005897d4

    long field_20;
    long field_24;
    long field_28;
    long field_2c;
    long field_30;
    long field_34;
    long field_38;
    long field_3c;
    long field_40;
    long field_44;
    long field_48;
    long field_4c;
    std::string field_50;
    std::string field_60;
    fn_0058a1f6_element field_70[5];
};

// 0x0058c20c walks an array of them in steps of 0x138 bytes.
typedef char tFighterSpecEntry_size_is_0x138[sizeof(tFighterSpecEntry) == 0x138 ? 1 : -1];

#endif	// tFighterSpecEntry_h
