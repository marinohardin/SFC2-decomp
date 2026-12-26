//	c_00546278.h: a class of unsorted/fn_00546000.cpp.

#if !defined( c_00546278_h )
#define c_00546278_h

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the object behind 0x00546278 keeps a byte at +0x58; 0x0056e40b queries tShip by
// that getter, so it is tShip, whose members are not recovered: this class gives the layout.
class c_00546278
{
public:
    // 0x00546278, the getter of this byte, is tShip's (below).
    void fn_0054627c(unsigned char param_1);
    void fn_005462f3(const nDatabase::tID& param_1);

    char field_0[0x48];
    // HYPOTHESIS: the database ID 0x005462f3 copies in; 0x10 bytes up to field_58.
    nDatabase::tID field_48;
    unsigned char field_58;
};

#endif
