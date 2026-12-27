// Unit:      unsorted/fn_00723700.cpp
// Functions: 0x00723700 to 0x00723f80, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"

#include <new>

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

#include "unsorted/fn_00723b90_owner.h"
#include "unsorted/nSwitch__tCentralObjectDirectory.h"
#include "unsorted/nSwitch__tUniqueName.h"

#include <map>

class fn_00727a40_owner;
typedef std::map< nSwitch::tUniqueName, fn_00727a40_owner* > fn_00723b10_map;

namespace nSwitch
{
// FUNCTION: STARFLEETOP 0x00723ac0
void tCentralObjectDirectory::fn_slot5( int32u arg1, int32u arg2 )
{
	switch( arg1 )
	{
	default:
		tObjectDirectory::fn_slot5( arg1, arg2 );
		break;
	case 2:
		fn_007232f0( (const nDataStore::tBuffer*)arg2 );
		break;
	case 1:
		fn_00723700( (const nDataStore::tBuffer*)arg2 );
		break;
	case 0:
		fn_007230b0( (const nDataStore::tBuffer*)arg2 );
		break;
	}
}
}

// The library's find of the directory's map of names.
// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit,
// and taking its address makes the unit emit it.
// FUNCTION: STARFLEETOP 0x00723b10
template<> inline fn_00723b10_map::_Imp::iterator fn_00723b10_map::_Imp::find( const nSwitch::tUniqueName& _Kv )
{
	iterator _P = lower_bound( _Kv );
	return ( _P == end() || key_compare( _Kv, _Key( _P._Mynode() ) ) ? end() : _P );
}

void* fn_00723b10_use()
{
	static fn_00723b10_map::_Imp::iterator (fn_00723b10_map::_Imp::*address)( const nSwitch::tUniqueName& ) = &fn_00723b10_map::_Imp::find;
	return &address;
}

// FUNCTION: STARFLEETOP 0x00723b90
void fn_00723b90_owner::fn_00723b90()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_00723b90_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_00723b90_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00723c10 is not defined in a unit yet.
void fn_00723c10();

// FUNCTION: STARFLEETOP 0x00723c00
void fn_00723c00()
{
	atexit(fn_00723c10);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdbc; its name is not known.
// FUNCTION: STARFLEETOP 0x00723c40
// FUNCTION: STARFLEETOP 0x00723c30
fn_0074d8ad_Object g_00c7fdbc;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the unit expands both.
inline tOptex::~tOptex()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else {
			--fpSharedInfo->fRecurseCount;
			if (fpSharedInfo->fRecurseCount > 0) {
				::InterlockedDecrement(&fpSharedInfo->fLockCount);
			} else {
				fpSharedInfo->fThreadId = 0;
				if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
					::SetEvent(fEvent);
			}
		}
	}
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00723c60_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_00723c60_owner
{
public:
	~fn_00723c60_owner();

	tOptex fOptex;
	int f14;
	fn_00723c60_node* f18;
};

// FUNCTION: STARFLEETOP 0x00723c60
fn_00723c60_owner::~fn_00723c60_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00723db0_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_00723db0_owner
{
public:
	~fn_00723db0_owner();

	tOptex fOptex;
	int f14;
	fn_00723db0_node* f18;
};

// FUNCTION: STARFLEETOP 0x00723db0
fn_00723db0_owner::~fn_00723db0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// FUNCTION: STARFLEETOP 0x00723f50
void fn_00723f50()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00723f60
void fn_00723f60()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00723f70
void fn_00723f70()
{
	atexit(fn_004bd431);
}
