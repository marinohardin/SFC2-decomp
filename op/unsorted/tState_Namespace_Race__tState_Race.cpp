// Unit:      unsorted/tState_Namespace_Race__tState_Race.cpp
// Functions: 0x00479486 to 0x00479a75, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/tValueBase.h"

extern char *g_0084999c;	// HYPOTHESIS: the state's name

// HYPOTHESIS: derives from tGameState, as the other states do; members are not recovered, and
// only what the unit's claimed functions need is declared.
namespace tState_Namespace_Race { class tState_Race : public tGameState
{
public:
	tState_Race();
	// No destructor declared: the original's (0x004799f9) stores no vtable of this class, as
	// only VC6's implicit one does.
	virtual char *vfunction13();	// slot 12

	char m_0c[0x14];
	// HYPOTHESIS: a value object; the destructor stores tValueBase's vtable here before
	// tNotifier's destructor, so it is a tValueBase or a class derived from it.
	tValueBase m_20;
};

}

// FUNCTION: STARFLEETOP 0x00479486
char *tState_Namespace_Race::tState_Race::vfunction13()
{
	return g_0084999c;
}

// FUNCTION: STARFLEETOP 0x004799d9
tState_Namespace_Race::tState_Race g_00910d18;

// The implicit destructor. Its scalar deleting destructor (0x00479a75) is unclaimed: the unit
// emits it only with the vtable, which needs the constructor (0x00479a34) defined here.
// FUNCTION: STARFLEETOP 0x004799f9 ??1tState_Race@tState_Namespace_Race@@UAE@XZ
