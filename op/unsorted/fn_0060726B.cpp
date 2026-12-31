#include "unsorted/c_auto_ptr.h"
#include "unsorted/tClientSettings.h"

#include "unsorted/fn_00607364_holder.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: a flag and a dword that its inline constructor clears, as an auto_ptr does; its
// inline destructor is the holder's at 0x00607364. Its class is unnamed.
class fn_00c3a498_Object
{
public:
	fn_00c3a498_Object() : field_0(false), field_4(0) {}
	~fn_00c3a498_Object() { reinterpret_cast<fn_00607364_holder *>( this )->fn_00607364(); }

	bool field_0;
	long field_4;
};

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00607255
void fn_00607255()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a stand-in; the guarded destructor shows a static member, of a class not known.
class g_00c3a498_Owner
{
public:
	static fn_00c3a498_Object g_00c3a498;
};

// FUNCTION: STARFLEETOP 0x00607286
// FUNCTION: STARFLEETOP 0x0060727a
// FUNCTION: STARFLEETOP 0x0060726b
fn_00c3a498_Object g_00c3a498_Owner::g_00c3a498;

// MATCH-ONLY: the exe calls the assignment at 0x0060a84f and the destructor at 0x00607364 for this
// global; other types' instances are folded there.
// FUNCTION: STARFLEETOP 0x006072a1
tClientSettings *fn_006072a1()
{
	c_auto_ptr<tClientSettings> &owner = reinterpret_cast<c_auto_ptr<tClientSettings> &>( g_00c3a498_Owner::g_00c3a498 );
	if ( owner.get() == 0 )
		owner = c_auto_ptr<tClientSettings>( new tClientSettings );
	return owner.get();
}
