#define DATASTORE_OUT_OF_LINE_READ_STRING
#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreInput.h"
// The class is in unsorted/tFighterSpecEntry.h.
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/fn_0055d2b3_owner.h"
#include "unsorted/fn_0053434b_object.h"
#include "unsorted/tState_Tactical.h"
long __fastcall fn_0054deec(char* param_1);
using tState_Namespace_Tactical::tCameraMgrEx;

// HYPOTHESIS: the callees below are claimed on five different classes; the argument's real class,
// which has them all, is not identified, hence the casts.
// FUNCTION: STARFLEETOP 0x0058a100
tFighterSpecEntry::tFighterSpecEntry(const void* param_1)
{
    if (param_1 != 0)
    {
        field_0c = ((tCurrentTime*)param_1)->fn_0055f269();
        field_10 = *(const std::string*)((fn_0055d2b3_owner*)param_1)->fn_0055d2b3();
        field_38 = fn_0054deec((char*)param_1);
        field_40 = ((const fn_0053434b_object*)param_1)->fn_0053434b();
        field_44 = ((tCameraMgrEx*)param_1)->tCameraMgrEx::vfunction9();
    }
    else
    {
        fn_0058a2e5();
    }
}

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

// FUNCTION: STARFLEETOP 0x0058a42d
void tFighterSpecEntry::StreamIn(nDataStore::tInput& input)
{
    input >> field_0c >> field_10 >> field_20 >> field_24 >> field_28 >> field_2c >> field_30
          >> field_34 >> field_38 >> field_3c >> field_40 >> field_44 >> field_48 >> field_4c
          >> field_50 >> field_60;
    for (int i = 0; i < 5; ++i)
    {
        input >> field_70[i].field_00 >> field_70[i].field_04 >> field_70[i].field_14
              >> field_70[i].field_24;
    }
}
