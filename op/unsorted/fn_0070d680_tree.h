#ifndef fn_0070d680_tree_h
#define fn_0070d680_tree_h

#include "Common/Database/Database.h"

// The index's iterator increment.
// MATCH-ONLY: written inline, where op/xtree leaves it out of line: ReleaseObjectsFromMemory has it
// expanded in its first loop, and the other functions of its file call it (0x0070d680).
typedef std::map< nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >::_Imp fn_0070d680_tree;
// FUNCTION: STARFLEETOP 0x0070d680
template<> inline void fn_0070d680_tree::iterator::_Inc()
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

#endif
