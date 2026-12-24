// Unit:      unsorted/WONAPI__AsyncOpWithTracker.cpp
// Functions: 0x005d90f6 to 0x005d90f6, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_005d9200_object.h"

// HYPOTHESIS: a critical section that deletes itself; its name is not known.
class fn_005d90f6_section
{
public:
	~fn_005d90f6_section() { ::DeleteCriticalSection( &field_00 ); }

	CRITICAL_SECTION field_00;
};

// HYPOTHESIS: the member at +0x3c: the section and the trees it guards.
class fn_005d90f6_tracker
{
public:
	fn_005d90f6_section field_00;
	fn_005d9200_object field_18;
};

// The class declares no destructor: the original's stores no vftable.
namespace WONAPI { class AsyncOpWithTracker : public WONAPI::AsyncOp
	{
	private:
		fn_005d90f6_tracker field_3c;
	};
}

// FUNCTION: STARFLEETOP 0x005d90f6 ??1AsyncOpWithTracker@WONAPI@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the implicit destructor above (0x005d90f6),
// which no source line defines; not a function of the original.
void fn_emit_005d90f6( WONAPI::AsyncOpWithTracker* op )
{
	op->AsyncOpWithTracker::~AsyncOpWithTracker();
}
