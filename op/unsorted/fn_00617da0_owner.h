#ifndef UNSORTED_FN_00617DA0_OWNER_H
#define UNSORTED_FN_00617DA0_OWNER_H

#include <map>

// HYPOTHESIS: the value kept in 0x00617da0's map; +0x20 is a number no two entries share.
struct fn_00617da0_Entry
{
	long f0;	// HYPOTHESIS: what 0x00618480 returns for a number
	char fPad[0x1c];
	long f20;
};

// The library's lower_bound of that map is 0x00613240, in another unit.
typedef std::map< unsigned long, fn_00617da0_Entry* > fn_00617da0_map;
template<> fn_00617da0_map::_Imp::const_iterator fn_00617da0_map::_Imp::lower_bound( const unsigned long& _Kv ) const;

// MATCH-ONLY: the library's iterator step written inline, where op/xtree leaves it out of line:
// 0x00617da0 and 0x00618480 have it expanded.
template<> inline void fn_00617da0_map::_Imp::const_iterator::_Inc()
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

// HYPOTHESIS: the owner is not known.
class fn_00617da0_owner
{
public:
	long fn_00617da0( unsigned long key ) const;
	long fn_00618480( long number ) const;
	char fPad[0x80];
	fn_00617da0_map f80;
};

#endif
