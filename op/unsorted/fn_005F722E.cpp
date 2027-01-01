// Unit:      unsorted/fn_005F722E.cpp
// Functions: 0x005f722e to 0x005f72ab, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include <stdlib.h>
#include "unsorted/fn_00607364_holder.h"

void fn_004bd431();

// HYPOTHESIS: a global of a byte-sized flag and a dword, both zeroed by its inline constructor.
class fn_005f722e_Object
{
public:
	fn_005f722e_Object() : field_0(false), field_4(0) {}
	// HYPOTHESIS: the object is an fn_00607364_holder, by the destructor its atexit wrapper (0x005f7249)
	// jumps to.
	~fn_005f722e_Object() { ((fn_00607364_holder*)this)->fn_00607364(); }

	bool field_0;
	long field_4;
};

// HYPOTHESIS: the two objects below are static members of classes not identified: the optex's atexit
// destructor tests bit 2 of a guard byte, which VC6 writes only for static data members.
class g_00c399c0_Owner
{
public:
	static fn_005f722e_Object g_00c399c0;
};

class g_00c399a8_Owner
{
public:
	static tOptex g_00c399a8;
};

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f7218
void fn_005f7218()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005f7249
// FUNCTION: STARFLEETOP 0x005f723d
// FUNCTION: STARFLEETOP 0x005f722e
fn_005f722e_Object g_00c399c0_Owner::g_00c399c0;
// HYPOTHESIS: a global optex at 0x00c399a8; the original's name is not known.
// FUNCTION: STARFLEETOP 0x005f7290
// FUNCTION: STARFLEETOP 0x005f7284
// FUNCTION: STARFLEETOP 0x005f726e
tOptex g_00c399a8_Owner::g_00c399a8;

#include <memory>
#include "unsorted/fn_00607364_holder.h"
#include "unsorted/tClientChatData.h"

#include "unsorted/tSFCFileDatabaseMgr.h"

// MATCH-ONLY: the SDK library's assignment, as unsorted/tPanelMgr__tClearOnNextClickScene.cpp claims it
// (0x0060a84f), so that this unit's copy is the original's. The original sets no unwind state for the
// temporary; here that takes the throw().
namespace std
{
template<> inline auto_ptr<tSFCFileDatabaseMgr>& auto_ptr<tSFCFileDatabaseMgr>::operator=( const auto_ptr<tSFCFileDatabaseMgr>& other ) throw()
{
	if( _Ptr != other.get() )
	{
		if( _Owns )
			delete _Ptr;
		_Owns = other._Owns;
		_Ptr = other.release();
	}
	else if( other._Owns )
	{
		_Owns = true;
		other.release();
	}
	return *this;
}
}

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: a std::auto_ptr<tClientChatData>, whose destructor the linker folded into 0x00607364;
// written out so that the call has the name claimed there.
struct fn_005f72ab_ptr
{
	explicit fn_005f72ab_ptr( tClientChatData* _P ) : _Owns( _P != 0 ), _Ptr( _P ) {}
	~fn_005f72ab_ptr() { ( (fn_00607364_holder*)this )->fn_00607364(); }

	bool	_Owns;
	tClientChatData*	_Ptr;
};

// HYPOTHESIS: the global at 0x00c399c0 is the std::auto_ptr that owns the chat data, under the optex
// before it; its assignment is folded with the one claimed at 0x0060a84f.
// FUNCTION: STARFLEETOP 0x005f72ab
fn_005f745f_object* fn_005f72ab()
{
	tOptex::tGuard guard( &g_00c399a8_Owner::g_00c399a8 );

	if( g_00c399c0_Owner::g_00c399c0.field_4 == 0 )
		(std::auto_ptr<tSFCFileDatabaseMgr>&)g_00c399c0_Owner::g_00c399c0 = (const std::auto_ptr<tSFCFileDatabaseMgr>&)fn_005f72ab_ptr( new tClientChatData );
	return (fn_005f745f_object*)g_00c399c0_Owner::g_00c399c0.field_4;
}
