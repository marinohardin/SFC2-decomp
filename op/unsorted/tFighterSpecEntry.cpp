#include "Common/DataStore/Streamable.h"

// The class is in unsorted/tFighterSpecEntry.h; empty lines keep the line numbers.
#include "unsorted/tFighterSpecEntry.h"









// FUNCTION: STARFLEETOP 0x0058a1f6
fn_0058a1f6_element::fn_0058a1f6_element() : field_04(), field_14()
{
}

// FUNCTION: STARFLEETOP 0x0058a239 ??1fn_0058a1f6_element@@QAE@XZ

// MATCH-ONLY: without this unused array construction, VC6 does not emit the implicit
// destructor at 0x0058a239 out of line for its array construction helper.
void fn_0058a239_emit_array_destructor()
{
    fn_0058a1f6_element elements[5];
}





























// FUNCTION: STARFLEETOP 0x0058a1da
// FUNCTION: STARFLEETOP 0x0058a273
tFighterSpecEntry::~tFighterSpecEntry()
{
}

// FUNCTION: STARFLEETOP 0x0058a2e5
void tFighterSpecEntry::fn_0058a2e5()
{
    field_0c = 0;
    field_24 = 1;
    field_38 = 1;
    field_48 = 1;
    field_20 = 0;
    field_28 = 0;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    field_3c = 0;
    field_40 = 0;
    field_44 = 999;
    field_4c = 0;
    for (int i = 0; i < 5; ++i)
    {
        field_70[i].field_00 = 0;
        field_70[i].field_24 = -1;
    }
}
