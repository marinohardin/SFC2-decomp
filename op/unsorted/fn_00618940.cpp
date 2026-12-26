// Unit:      unsorted/fn_00618940.cpp
// Functions: 0x00618940 to 0x00618ff0, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00618850_owner.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: three kinds of 0x00618850's class (vftables 0x007b6630, 0x007b6634, 0x007b663c),
// told apart by the number each gives its base; their names are not known.
class fn_00618950_owner : public fn_00618850_owner
{
public:
	fn_00618950_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
};

class fn_00618af0_owner : public fn_00618850_owner
{
public:
	fn_00618af0_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
};

class fn_00618f70_owner : public fn_00618850_owner
{
public:
	fn_00618f70_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00619080();

	char fPad[0x4c];
	std::vector< c_004329af_entry > m_70;
};

// FUNCTION: STARFLEETOP 0x00618950
fn_00618950_owner::fn_00618950_owner( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 1 )
{
}

// FUNCTION: STARFLEETOP 0x00618af0
fn_00618af0_owner::fn_00618af0_owner( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 2 )
{
}

// HYPOTHESIS: a global at 0x00c3b638 built from the empty string.
// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x00618d20
fn_0060f640_str g_00c3b638 = "";

// FUNCTION: STARFLEETOP 0x00618f70
fn_00618f70_owner::fn_00618f70_owner( const fn_00618850_elem* a1, int a2, const void* a3 )
	: fn_00618850_owner( a1, a2, a3, 4 )
{
	fn_00619080();
}
