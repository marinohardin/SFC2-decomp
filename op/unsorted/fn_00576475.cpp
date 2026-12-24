// Unit:      unsorted/fn_00576475.cpp
// Functions: 0x00576475 to 0x00576475, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "unsorted/tSFCFileDatabaseMgr.h"

// MATCH-ONLY: the SDK library's assignment, as unsorted/tPanelMgr__tClearOnNextClickScene.cpp claims it
// (0x0060a84f), so that this unit's copy is the original's; the compiler's own <memory> differs.
namespace std
{
template<> inline auto_ptr<tSFCFileDatabaseMgr>& auto_ptr<tSFCFileDatabaseMgr>::operator=( const auto_ptr<tSFCFileDatabaseMgr>& other )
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

// HYPOTHESIS: the std::auto_ptr at 0x00c38748 that owns the manager.
extern std::auto_ptr<tSFCFileDatabaseMgr> g_00c38748;


// FUNCTION: STARFLEETOP 0x00576475
tSFCFileDatabaseMgr *fn_00576475()
{
	if ( g_00c38748.get() == 0 )
		g_00c38748 = std::auto_ptr<tSFCFileDatabaseMgr>( new tSFCFileDatabaseMgr );
	return g_00c38748.get();
}
