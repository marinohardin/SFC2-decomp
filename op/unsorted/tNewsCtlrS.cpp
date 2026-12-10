// Unit:      unsorted/tNewsCtlrS.cpp
// Functions: 0x005a5c89 to 0x005a5cf2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Object.h"
#include "Common/Thread/Optex.h"

// Name from the exe's RTTI.
tThreadState *fn_005d4c97();

class tNewsCtlrS : public tObject
{
public:
	tNewsCtlrS();
	virtual ~tNewsCtlrS();

private:
	tOptex fOptex;	// HYPOTHESIS: member name
};

// FUNCTION: STARFLEETOP 0x005a5c89
tNewsCtlrS::tNewsCtlrS()
	: fOptex( fn_005d4c97()->DefaultThreadObjectUse() )
{
}

// FUNCTION: STARFLEETOP 0x005a5cd6
// FUNCTION: STARFLEETOP 0x005a5cf2
tNewsCtlrS::~tNewsCtlrS()
{
	// Waits for any holder of the lock before the members go.
	fOptex.Enter();
	fOptex.Leave();
}
