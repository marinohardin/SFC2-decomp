// Unit:      unsorted/tDropItem.cpp
// Functions: 0x004c1ef5 to 0x004c2190, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004b550b_owner.h"

#include "unsorted/t_004ce434.h"

// MATCH-ONLY: makes the member's cleanup, 0x004ce434, run as a member destructor.
class fn_004c2095_member : public t_004ce434
{
public:
	~fn_004c2095_member() { fn_004ce434(); }
};

// HYPOTHESIS: the class is not known; only its destructor's two callees are.
class fn_004c2095_object
{
public:
	~fn_004c2095_object();

	fn_004c2095_member m_00;
};

// MATCH-ONLY: the callee takes the object in ecx and nothing on the stack, as tFx_Base calls it.
typedef void (*fn_005d80e0_NoArg)();

// FUNCTION: STARFLEETOP 0x004c2095
fn_004c2095_object::~fn_004c2095_object()
{
	((fn_005d80e0_NoArg)fn_005d80e0)();
}
