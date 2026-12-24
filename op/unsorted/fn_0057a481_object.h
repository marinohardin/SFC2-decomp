//	fn_0057a481_object.h
//
//	The functions of this class are in unsorted/fn_0057A000.cpp.
//
#if !defined( fn_0057a481_object_h )
#define fn_0057a481_object_h

#include "Common/Database/DatabaseID.h"

class tServCharacter;

// HYPOTHESIS: the owning class of these 7-byte member-address getters is not known yet;
// the getters return the address of members at +0x340, +0x3b4, +0x4e8, +0x260, +0x270 and +0x1e4.
class fn_0057a481_object {
public:
    char *fn_0057a481();
    char *fn_0057a488();
    char *fn_0057a48f();
    char *fn_0057a496();
    char *fn_0057a49d();
    char *fn_0057a4a4();
    // HYPOTHESIS: the character with this ID, or NULL, from the call in 0x0057eb36.
    tServCharacter *fn_0057a3c5( nDatabase::tID id );

    char field_0[0x1e4];
    char field_1e4;
    char field_1e5[0x260 - 0x1e5];
    char field_260;
    char field_261[0x270 - 0x261];
    char field_270;
    char field_271[0x340 - 0x271];
    char field_340;
    char field_341[0x3b4 - 0x341];
    char field_3b4;
    char field_3b5[0x4e8 - 0x3b5];
    char field_4e8;
};

#endif
