// Unit:      unsorted/fn_00713000.cpp
// Functions: 0x00713370 to 0x007134c0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the trees' single-element erases are called, never emitted here
#include "Common/AutoPtr.h"	// before any header that brings in the compiler's own <memory>
#include <map>
#include <string>
#include <utility>
#include "unsorted/tStats.h"
// MATCH-ONLY: the game's auto_ptr, which 0x007134c0 uses, has to be declared before <map> brings in
// the compiler's.
#include "Common/AutoPtr.h"
#include <map>
#include "Common/Database/DatabaseID.h"
// MATCH-ONLY: the two lines of unsorted/fn_007133b0_tree.h that the step below needs; with the whole
// header 0x007134c0 compiles differently.
namespace nDatabase { class tDatabaseObject; }
typedef std::map<nDatabase::tID, nDatabase::tDatabaseObject*>::_Imp fn_007133b0_tree;



typedef std::map<std::string, tStats::tSharedMemoryInfo*>::_Imp fn_00713370_tree;

// The library's _Erase of the tree of tStats' shared memory by name.
// FUNCTION: STARFLEETOP 0x00713370
template<> void fn_00713370_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

// MATCH-ONLY: never called; makes VC6 emit the function above.
void fn_emit_00713370( std::map<std::string, tStats::tSharedMemoryInfo*>& infos )
{
	infos.erase( infos.begin(), infos.end() );
}

// The step of the database's map of objects by ID, from the library's header.
// FUNCTION: STARFLEETOP 0x007133b0
template<> void fn_007133b0_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: a class with a virtual destructor, itself folded with the pair's above; only its
// deleting destructor is known.
class fn_00713400_class
{
public:
	void* fn_00713400(unsigned char flags);
};

// FUNCTION: STARFLEETOP 0x00713400
void* fn_00713400_class::fn_00713400(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	((std::pair<const std::string, tStats::tSharedMemoryInfo*>*)this)->~pair();
	if (flags & 1)
		::operator delete(this);
	return this;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00713440
void fn_00713440()
{
	atexit( fn_004bd431 );
}

#include "unsorted/tSwitchThreadState.h"

class fn_007134c0_Object;

// HYPOTHESIS: holds the one tSwitchThreadState, as tWinClockGlobal's does; a static member, for its
// destructor tests a guard byte (0x00c7fd78). The class that declares it is not known.
class g_00c7fd70_Owner
{
public:
	static std::auto_ptr<tSwitchThreadState> g_p00c7fd70;	// 0x00c7fd70
};

// FUNCTION: STARFLEETOP 0x00713480
// FUNCTION: STARFLEETOP 0x00713470
// FUNCTION: STARFLEETOP 0x00713460
std::auto_ptr<tSwitchThreadState> g_00c7fd70_Owner::g_p00c7fd70;

// FUNCTION: STARFLEETOP 0x007134c0
fn_007134c0_Object* dc_GetSwitchThreadState()
{
	if( g_00c7fd70_Owner::g_p00c7fd70.get() == 0 )
		g_00c7fd70_Owner::g_p00c7fd70 = std::auto_ptr<tSwitchThreadState>( new tSwitchThreadState );
	// MATCH-ONLY: the caller's view of the object is declared as fn_007134c0_Object.
	return (fn_007134c0_Object*)g_00c7fd70_Owner::g_p00c7fd70.get();
}
