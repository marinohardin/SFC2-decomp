// Unit:      unsorted/fn_005D5000.cpp
// Functions: 0x005d5377 to 0x005d5a0f, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Thread/Optex.h"
#include "unsorted/tShip.h"

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: class and member names are not recovered; the object is a tOptex with a member at
// +0x64 whose address is taken under the lock.
class fn_005d580b_owner : public tOptex
{
public:
	int*		fn_005d580b();

	char		pad0[0x64 - sizeof(tOptex)];
	int			field_64;
};

// HYPOTHESIS: the 0x1b4-byte object 0x005d4ee3 constructs; its name is not settled.
#include "unsorted/fn_005d4ee3_class.h"
// The class is in unsorted/fn_005d4ee3_class.h; empty lines keep the line numbers.
// MATCH-ONLY: the library member claimed at 0x005d6ad5, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_005d6ad5_owner { std::auto_ptr<fn_005d4ee3_class>& fn_005d6ad5(
	const std::auto_ptr<fn_005d4ee3_class>& _Y ) throw(); };






// HYPOTHESIS: the std::auto_ptr at 0x00c38958 that owns it.
extern std::auto_ptr<fn_005d4ee3_class> g_00c38958;

// FUNCTION: STARFLEETOP 0x005d5643
fn_005d4ee3_class *fn_005d5643()
{
	if ( g_00c38958.get() == 0 )
		( (fn_005d6ad5_owner*)&g_00c38958 )->fn_005d6ad5( std::auto_ptr<fn_005d4ee3_class>( new fn_005d4ee3_class ) );
	return g_00c38958.get();
}

// FUNCTION: STARFLEETOP 0x005d580b
int* fn_005d580b_owner::fn_005d580b()
{
	tGuard guard(this);
	return &field_64;
}

// FUNCTION: STARFLEETOP 0x005d58e4
void tShip::fn_005d58e4( int a1 )
{
	field_0x5c = a1;
}
