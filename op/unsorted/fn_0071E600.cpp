// Unit:      unsorted/fn_0071E600.cpp
// Functions: 0x0071e600 to 0x0071e890, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"
#include <vector>

extern "C" int atexit(void (*func)(void));

// MATCH-ONLY: declared only, so that the library's _Construct stays a call (0x006f89e0).
namespace std { template<> void _Construct( unsigned char* _P, const unsigned char& _V ); }

// The library's vector::insert( iterator, const T& ) for bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as the
// library's template is, so that a linker takes it beside the copies other units emit.
// FUNCTION: STARFLEETOP 0x0071e600
template<> inline std::vector< unsigned char >::iterator std::vector< unsigned char >::insert( iterator _P, const unsigned char& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return begin() + _O;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0071e600_use( std::vector< unsigned char >* v, const unsigned char& value )
{
	unsigned char* (std::vector< unsigned char >::*insert)( unsigned char*, const unsigned char& ) = &std::vector< unsigned char >::insert;
	(v->*insert)( v->end(), value );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb1; its name is not known.
// FUNCTION: STARFLEETOP 0x0071e7b0
fn_0074d41f_Object g_00c7fdb1;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0071e7d0 is not defined in a unit yet.
void fn_0071e7d0();

// FUNCTION: STARFLEETOP 0x0071e7c0
void fn_0071e7c0()
{
	atexit(fn_0071e7d0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb0; its name is not known.
// FUNCTION: STARFLEETOP 0x0071e810
// FUNCTION: STARFLEETOP 0x0071e800
// FUNCTION: STARFLEETOP 0x0071e7f0
fn_0074d8ad_Object g_00c7fdb0;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071e870
void fn_0071e870()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071e880
void fn_0071e880()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071e890
void fn_0071e890()
{
	atexit(fn_004bd431);
}
