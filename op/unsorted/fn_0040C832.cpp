#include <memory>
#include "unsorted/tCommonSettings.h"
#include "unsorted/fn_00607364_holder.h"

#include <stdlib.h>

// HYPOTHESIS: a global at 0x00898c40, a byte and a dword cleared by its constructor; its
// destructor is the folded ~auto_ptr at 0x00607364.
class fn_0040c832_Object
{
public:
	fn_0040c832_Object();
	~fn_0040c832_Object();
	bool field_0;
	long field_4;
};

inline fn_0040c832_Object::fn_0040c832_Object()
{
	field_0 = 0;
	field_4 = 0;
}

inline fn_0040c832_Object::~fn_0040c832_Object()
{
	( (fn_00607364_holder *)this )->fn_00607364();
}

// HYPOTHESIS: the atexit destructor tests a guard byte, so the object is a static data member; the
// class that owns it is not known.
class g_00898c40_Owner
{
public:
	static fn_0040c832_Object g_00898c40;
};

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040c81c
void fn_0040c81c()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0040c84d
// FUNCTION: STARFLEETOP 0x0040c841
// FUNCTION: STARFLEETOP 0x0040c832
fn_0040c832_Object g_00898c40_Owner::g_00898c40;

// HYPOTHESIS: the global at 0x00898c40 is the std::auto_ptr that owns the common settings.
// FUNCTION: STARFLEETOP 0x0040c868
tSettings *fn_0040c868()
{
	if ( reinterpret_cast<std::auto_ptr<tCommonSettings> &>( g_00898c40_Owner::g_00898c40 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<tCommonSettings> &>( g_00898c40_Owner::g_00898c40 ) = std::auto_ptr<tCommonSettings>( new tCommonSettings );
	return reinterpret_cast<std::auto_ptr<tCommonSettings> &>( g_00898c40_Owner::g_00898c40 ).get();
}
