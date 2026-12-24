// Unit:      unsorted/fn_0060F600.cpp
// Functions: 0x0060f600 to 0x0060ff40, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   sdk-release (harness/units.json)

class c_tNetControl_8D00;

extern c_tNetControl_8D00 *g_00c3b628;

// HYPOTHESIS: the parameter is unused; its type follows the caller in tNetControl.cpp.
// FUNCTION: STARFLEETOP 0x0060f880
c_tNetControl_8D00 *fn_0060f880( int n )
{
	return g_00c3b628;
}

// HYPOTHESIS: a global at 0x00c3b478 of an unnamed class; its constructor 0x0060f950 and destructor 0x00610000 are out of line.
class fn_0060f950_Object
{
public:
	fn_0060f950_Object();
	~fn_0060f950_Object();
};
// FUNCTION: STARFLEETOP 0x0060f8e0
// FUNCTION: STARFLEETOP 0x0060f8d0
fn_0060f950_Object g_00c3b478;

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: a global at 0x00c3b468 built from the empty string.
// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x0060f910
fn_0060f640_str g_00c3b468 = "";

#include "unsorted/MapObject.h"
#include "unsorted/fn_006dc5c0_tree.h"

#include "unsorted/fn_0060fd00_tree.h"















































class fn_0060fd00_map : public fn_0060fd00_tree<fn_0060fd00_map>
{
public:
	void	fn_0060fd00();
	void	fn_006137d0( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_006137d0( root ); }
};

class fn_0060fdc0_map : public fn_0060fd00_tree<fn_0060fdc0_map>
{
public:
	void	fn_0060fdc0();
	void	eraseRight( _Nodeptr root ) { _Erase( root ); }
};

// HYPOTHESIS: the SDK library match gives 0x00613280, 0x00613810 and 0x006138b0 one name, this
// tree's _Erase. Only one of them can be it; which one is not known. It is taken to be the first,
// called above, and the other two keep their addresses as names.
class fn_0060fe80_map : public fn_0060fd00_tree<fn_0060fe80_map>
{
public:
	void	fn_0060fe80();
	void	fn_00613810( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_00613810( root ); }
};

class fn_0060ff40_map : public fn_0060fd00_tree<fn_0060ff40_map>
{
public:
	void	fn_0060ff40();
	void	fn_006138b0( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_006138b0( root ); }
};

// The maps' destructors.
// FUNCTION: STARFLEETOP 0x0060fd00
void fn_0060fd00_map::fn_0060fd00()
{
	destroy();
}

// FUNCTION: STARFLEETOP 0x0060fdc0
void fn_0060fdc0_map::fn_0060fdc0()
{
	destroy();
}

// FUNCTION: STARFLEETOP 0x0060fe80
void fn_0060fe80_map::fn_0060fe80()
{
	destroy();
}

// FUNCTION: STARFLEETOP 0x0060ff40
void fn_0060ff40_map::fn_0060ff40()
{
	destroy();
}
