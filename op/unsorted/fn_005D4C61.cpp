// Unit:      unsorted/fn_005D4C61.cpp
// Functions: 0x005d4c61 to 0x005d4c97, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Thread/ThreadState.h"

// HYPOTHESIS: only what 0x005d4c97 needs; 0x005d4d01 is its constructor.
class tSFCThreadState : public tThreadState
{
	friend tThreadState *fn_005d4c97();

	tSFCThreadState();
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c38918;
extern int g_00c3891c;

class fn_005d4c61_owner
{
public:
	void fn_005d4c61();
};

// FUNCTION: STARFLEETOP 0x005d4c61
void fn_005d4c61_owner::fn_005d4c61()
{
	g_00c38918 = 0;
	g_00c3891c = 0;
}

// HYPOTHESIS: the two globals above are one std::auto_ptr (owner flag, then the pointer).
// FUNCTION: STARFLEETOP 0x005d4c97
tThreadState *fn_005d4c97()
{
	if ( reinterpret_cast<std::auto_ptr<tSFCThreadState> &>( g_00c38918 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<tSFCThreadState> &>( g_00c38918 ) = std::auto_ptr<tSFCThreadState>( new tSFCThreadState );
	return reinterpret_cast<std::auto_ptr<tSFCThreadState> &>( g_00c38918 ).get();
}
