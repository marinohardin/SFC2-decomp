// Unit:      unsorted/fn_00703000.cpp
// Functions: 0x00703750 to 0x007038c0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include <ios>

#include <vector>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// The library's vector::_Ufill for bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as the
// library's template is, so that a linker takes it beside the copies other units emit.
// FUNCTION: STARFLEETOP 0x00703750
template<> inline void std::vector< unsigned char >::_Ufill( unsigned char* _F, size_type _N, const unsigned char& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		std::_Construct( _F, _X );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
class fn_00703750_use : public std::vector< unsigned char >
{
public:
	void use( unsigned char* first, const unsigned char& value )
	{
		void (fn_00703750_use::*fill)( unsigned char*, size_type, const unsigned char& ) = &fn_00703750_use::_Ufill;
		(this->*fill)( first, 1, value );
	}
};

void fn_00703750_emit( fn_00703750_use* v, const unsigned char& value )
{
	v->use( v->begin(), value );
}

void fn_007037e0();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x007037a0
void fn_007037a0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc55; its name is not known.
// FUNCTION: STARFLEETOP 0x007037c0
fn_0074d41f_Object g_00c7fc55;

// FUNCTION: STARFLEETOP 0x007037d0
void fn_007037d0()
{
	atexit(fn_007037e0);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7fc55.
// FUNCTION: STARFLEETOP 0x007037e0
void fn_007037e0()
{
	((std::ios_base::Init*)&g_00c7fc55)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc54; its name is not known.
// FUNCTION: STARFLEETOP 0x00703820
// FUNCTION: STARFLEETOP 0x00703810
// FUNCTION: STARFLEETOP 0x00703800
fn_0074d8ad_Object g_00c7fc54;

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00703850
void fn_00703850()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc59; its name is not known.
// FUNCTION: STARFLEETOP 0x00703890
// FUNCTION: STARFLEETOP 0x00703880
// FUNCTION: STARFLEETOP 0x00703870
fn_0074d41f_Object g_00c7fc59;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc58; its name is not known.
// FUNCTION: STARFLEETOP 0x007038d0
// FUNCTION: STARFLEETOP 0x007038c0
// FUNCTION: STARFLEETOP 0x007038b0
fn_0074d8ad_Object g_00c7fc58;
