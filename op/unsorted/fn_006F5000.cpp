// Unit:      unsorted/fn_006F5000.cpp
// Functions: 0x006f5040 to 0x006f53a0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/tGLSurfMgr.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// The deleting destructor of tCleanupGlobalPointer<tThreadPool>.
// ~tCleanupGlobalPointer is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x006f5280 ??_G?$tCleanupGlobalPointer@VtThreadPool@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCleanupGlobalPointer< tThreadPool >;

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id, written out: the compiler
// gives its own copy a stray library line, so it cannot be claimed by symbol. The destructor is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f52f0
void fn_006f52f0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f835; its name is not known.
// FUNCTION: STARFLEETOP 0x006f5330
// FUNCTION: STARFLEETOP 0x006f5320
// FUNCTION: STARFLEETOP 0x006f5310
fn_0074d41f_Object g_00c7f835;

// HYPOTHESIS: a global of an unnamed class at 0x00c7f834; its name is not known.
// FUNCTION: STARFLEETOP 0x006f5370
// FUNCTION: STARFLEETOP 0x006f5360
// FUNCTION: STARFLEETOP 0x006f5350
fn_0074d8ad_Object g_00c7f834;
// HYPOTHESIS: a pointer with a flag that says whether it is owned, as 0x006f55f0 releases it. mDone is
// the table's name for the empty body at 0x006c9980; the pointer's real type is not known.
class g_00c7f828_object
{
public:
	g_00c7f828_object() : field_0( false ), field_4( 0 ) {}
	~g_00c7f828_object()
	{
		if( field_0 )
		{
			tGLSurfMgr* object = field_4;
			if( object != 0 )
			{
				object->tGLSurfMgr::mDone();
				operator delete( object );
			}
		}
	}

	bool field_0;
	tGLSurfMgr* field_4;
};

// HYPOTHESIS: a static member, as its guarded destructor shows; its class is not known.
class g_00c7f828_Owner
{
public:
	static g_00c7f828_object g_00c7f828;
};

// FUNCTION: STARFLEETOP 0x006f53b0
// FUNCTION: STARFLEETOP 0x006f53a0
// FUNCTION: STARFLEETOP 0x006f5390
g_00c7f828_object g_00c7f828_Owner::g_00c7f828;
