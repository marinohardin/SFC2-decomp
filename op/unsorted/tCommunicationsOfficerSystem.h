//	tCommunicationsOfficerSystem.h: the communications officer.
// Evidence:  class (RTTI, vftable 0x0079b6f8, base tOfficerSystem; original file unknown)

#ifndef tCommunicationsOfficerSystem_h
#define tCommunicationsOfficerSystem_h 1

#include <vector>
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tValueI.h"

// HYPOTHESIS: an element of the array at +0x1ac, 0x60 bytes; its real name is not recovered. The
// implicit constructor (0x0043acb4, 30 bytes) and destructor (0x0043acd2, 19 bytes) have the sizes
// of one array construction and destruction each, and two tStrings fit. 0x0043b0b6 sets one of the
// strings, the value that goes with it in field_54, and its bit in field_5c.
struct fn_0043acb4_Object
{
    long field_00;
    tString field_04[2];
    long field_54[2];
    long field_5c;
};

typedef char fn_0043acb4_Object_size_is_0x60[ sizeof( fn_0043acb4_Object ) == 0x60 ? 1 : -1 ];

// HYPOTHESIS: what the vector at +0xb0 points to; its real name is not recovered. The destructor
// (0x0043ace5) deletes each one: a tString at +0x4 is destroyed and the memory freed, with no
// virtual call. Members after the string, if any, are not known. 0x0043b23e uses field_00 as the
// index of a flag in field_18c. 0x0043ae3e expands the constructor.
struct fn_0043ace5_Object
{
    fn_0043ace5_Object(long param_1, const tString &param_2)
    {
        field_00 = param_1;
        field_04 = param_2;
    }

    long field_00;
    tString field_04;
};

class tCommunicationsOfficerSystem : public tOfficerSystem
{
public:
    tCommunicationsOfficerSystem(fn_owner_type *param_1, tIndividualShipSystem *param_2, const tShipSystemEntry *param_3, int param_4);
    // body at 0x0043ace5
    virtual ~tCommunicationsOfficerSystem();
    // Adds a message of the given kind; field_194 counts the messages of each kind, and past 18
    // the oldest one of the kind is deleted.
    void fn_0043ae3e(long param_1, const tString &param_2);
    // HYPOTHESIS: a member of this class: it reads the vector at +0xb0, the count at +0xc0 and the
    // five flags at +0x18c, and sets the value at +0xc4 to the text it builds.
    void dc_UpdateMessageText();
    // HYPOTHESIS: members of this class: tCommunicationsPanel's 0x0048acc0 calls them on the
    // officer, with the states of its four check buttons and with 0 or 1.
    // HYPOTHESIS: a member of this class by its use of the entries: clears a text's bit in the id's
    // entry, and frees the entry when none is left.
    void fn_0043b17f(long param_1, long param_2, long param_3);
    void dc_SetMessageFilter(char param_1,char param_2, char param_3, char param_4);
    void fn_0043b326(int param_1);
    // HYPOTHESIS: members of this class by their use of the array at +0x1ac: the entry whose
    // field_00 is the id, or null; the same, taking a free entry (field_00 is -1) when there is
    // none; and the release of the id's entry.
    fn_0043acb4_Object *fn_0043af3f(long param_1);
    fn_0043acb4_Object *fn_0043af72(long param_1);
    void fn_0043afb6(long param_1);
    // HYPOTHESIS: a member of this class: sets a text of the id's entry (param_2) and its value; a
    // negative index takes the first free text, unless a used one already has the value.
    void fn_0043b0b6(long param_1, long param_2, long param_3, const tString &param_4);
    void fn_0043b14b(long param_1);

    std::vector<fn_0043ace5_Object *> field_b0;
    long field_c0;
    tValueI<tString> field_c4;
    tValueI<tString> field_104;
    tValueI<tString> field_144;
    long field_184;
    long field_188;
    // char rather than bool: 0x0043b1eb stores its char arguments here untested.
    char field_18c[5];
    long field_194[5];
    long field_1a8;
    fn_0043acb4_Object field_1ac[20];
};

// 0x0043a591 allocates 0x930 bytes for it.
typedef char tCommunicationsOfficerSystem_size_is_0x930[ sizeof( tCommunicationsOfficerSystem ) == 0x930 ? 1 : -1 ];

#endif	// tCommunicationsOfficerSystem_h
