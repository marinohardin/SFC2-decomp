#define DATASTORE_OUT_OF_LINE_READ_STRING
#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
// The class is in unsorted/tFighterSpecEntry.h.
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/fn_0053434b_object.h"
#include "unsorted/tNotify.h"
long __fastcall fn_0054deec(char* param_1);
// 0x00547a1c is claimed on tNotify.

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0058a0f4 _$E26
fn_004bd431_Object g_0058a0f4_object;

// HYPOTHESIS: the callees below are claimed on five different classes; the argument's real class,
// which has them all, is not identified, hence the casts.
// FUNCTION: STARFLEETOP 0x0058a100
tFighterSpecEntry::tFighterSpecEntry(const void* param_1)
{
    if (param_1 != 0)
    {
        field_0c = ((tCurrentTime*)param_1)->fn_0055f269();
        field_10 = ((tSpecEntry*)param_1)->fn_0055d2b3();
        field_38 = fn_0054deec((char*)param_1);
        field_40 = ((const fn_0053434b_object*)param_1)->fn_0053434b();
        field_44 = (int)((const tNotify*)param_1)->fn_00547a1c();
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

// MATCH-ONLY: defined here because StreamOut inlines the signed write but calls the unsigned one
// (0x00535919); DATASTORE_INLINE_NUMBER_WRITE in DataStoreOutput.h makes both inline.
inline nDataStore::tOutput& nDataStore::tOutput::operator<<( int32s value )
{
	Write( (const byte*)&value, sizeof( value ) );

	return *this;
}

// FUNCTION: STARFLEETOP 0x0058a32b
void tFighterSpecEntry::StreamOut(nDataStore::tOutput& output) const
{
    // HYPOTHESIS: the casts; the original inlines the write of field_0c and field_20 and calls the
    // unsigned writer (0x00535919) for the others, which are signed here because StreamIn reads
    // them through the long operator.
    output << field_0c << field_10 << field_20 << (int32u)field_24 << (int32u)field_28
           << (int32u)field_2c << (int32u)field_30 << (int32u)field_34 << (int32u)field_38
           << (int32u)field_3c << (int32u)field_40 << (int32u)field_44 << (int32u)field_48
           << (int32u)field_4c << field_50 << field_60;
    for (int i = 0; i < 5; ++i)
    {
        output << (int32u)field_70[i].field_00 << field_70[i].field_04 << field_70[i].field_14
               << (int32u)field_70[i].field_24;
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

// MATCH-ONLY: the library's _Construct (<xmemory>) for this class, instantiated by name so that VC6
// emits the implicit copy constructor below.
// HYPOTHESIS: the original gets both from a vector of these entries (0x0058d0c4 is the _Construct of
// a 0x138-byte element), whose functions are not written for this class yet.
template void std::_Construct( tFighterSpecEntry*, const tFighterSpecEntry& );

// FUNCTION: STARFLEETOP 0x0058d1b2 ??0tFighterSpecEntry@@QAE@ABV0@@Z
