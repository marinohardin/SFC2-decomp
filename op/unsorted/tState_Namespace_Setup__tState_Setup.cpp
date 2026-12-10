// Unit:      unsorted/tState_Namespace_Setup__tState_Setup.cpp
// Functions: 0x0047bc96 to 0x0047c155, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: tState_Namespace_Setup is a namespace, and the state derives from tGameState as
// the other states do; only the members the unit's claimed functions need are declared.
namespace tState_Namespace_Setup { class tState_Setup : public tGameState
{
public:
	// No constructor or destructor declared: the original's destructor (0x0047c120) stores no
	// vtable of this class, as only VC6's implicit one does.
	virtual char *vfunction13();	// slot 12

	char m_0c[0x08];
	// HYPOTHESIS: a vector of pointers, destroyed through the folded 0x00571a7a.
	fn_005717f7_vector m_14;
};

}

// FUNCTION: STARFLEETOP 0x0047bc96
char *tState_Namespace_Setup::tState_Setup::vfunction13()
{
    return "CS_setup";
}

// FUNCTION: STARFLEETOP 0x0047c100
tState_Namespace_Setup::tState_Setup g_009132a8;

// The implicit destructor. Its scalar deleting destructor (0x0047c17b) belongs to another unit.
// FUNCTION: STARFLEETOP 0x0047c120 ??1tState_Setup@tState_Namespace_Setup@@UAE@XZ

// HYPOTHESIS: the implicit constructor too; it lies among the functions VC6 emits after the
// global's initializer, not in source order.
// FUNCTION: STARFLEETOP 0x0047c155 ??0tState_Setup@tState_Namespace_Setup@@QAE@XZ
