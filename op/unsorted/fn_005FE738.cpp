#include <stdlib.h>
#include <string>

#include "Common/Thread/Optex.h"
#include "Tiger/tvectormath.h"
#include "unsorted/g_00c39d68_Owner.h"

void fn_004bd431();

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x005fe70b
void fn_005fe70b()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005fe71c
tMatrix g_00c39d80;

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()
// FUNCTION: STARFLEETOP 0x005fe765
// FUNCTION: STARFLEETOP 0x005fe759
// HYPOTHESIS: a static optex at 0x00c39d68; the original's name is not known.
// FUNCTION: STARFLEETOP 0x005fe738
tOptex g_00c39d68_Owner::g_00c39d68 = DEFAULT_THREAD_USE;

// HYPOTHESIS: the three strings are static data members (guarded destructors); the owning
// classes are not known.
class g_00c39d50_Owner
{
public:
	static std::string g_00c39d50;
};

class g_00c39d40_Owner
{
public:
	static std::string g_00c39d40;
};

class g_00c39d30_Owner
{
public:
	static std::string g_00c39d30;
};

// FUNCTION: STARFLEETOP 0x005fe7c9
// FUNCTION: STARFLEETOP 0x005fe7bd
// FUNCTION: STARFLEETOP 0x005fe78a
std::string g_00c39d50_Owner::g_00c39d50 = "Ship1Health";
// FUNCTION: STARFLEETOP 0x005fe82f
// FUNCTION: STARFLEETOP 0x005fe823
// FUNCTION: STARFLEETOP 0x005fe7f0
std::string g_00c39d40_Owner::g_00c39d40 = "Ship2Health";
// FUNCTION: STARFLEETOP 0x005fe895
// FUNCTION: STARFLEETOP 0x005fe889
// FUNCTION: STARFLEETOP 0x005fe856
std::string g_00c39d30_Owner::g_00c39d30 = "Ship3Health";

// MATCH-ONLY: the panel's locked pointer under the class its constructor (0x00583828) is claimed on.
#define TPLAYERINFOPANEL_LOCKED_POINTER
#include "unsorted/tPlayerInfoPanel.h"
#include "unsorted/fn_00402d77_Obj.h"
#include "unsorted/tCurrentTime.h"

// MATCH-ONLY: the casts name the folded push_back (0x00402d77) as it is claimed.
// FUNCTION: STARFLEETOP 0x005fe8b2
tPlayerInfoPanel::tPlayerInfoPanel()
	: field_108( new tCurrentTime )
{
	( (fn_00402d77_Obj*)&field_e8 )->fn_00402d77( g_00c39d50_Owner::g_00c39d50 );
	( (fn_00402d77_Obj*)&field_e8 )->fn_00402d77( g_00c39d40_Owner::g_00c39d40 );
	( (fn_00402d77_Obj*)&field_e8 )->fn_00402d77( g_00c39d30_Owner::g_00c39d30 );
}
