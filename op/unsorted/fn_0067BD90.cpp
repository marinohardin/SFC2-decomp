// Unit:      unsorted/fn_0067BD90.cpp
// Functions: 0x0067bd90 to 0x0067bd90, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/less_ps.h"

// MATCH-ONLY: never called; reaches the protected member so that VC6 emits the specialization below.
struct fn_0067bd90_use : public fn_00675ec0_map::_Imp
{
	void use( const tString* const& key )
	{
		_Nodeptr ( fn_0067bd90_use::*bound )( const tString* const& ) const = &fn_0067bd90_use::_Lbound;
		( this->*bound )( key );
	}
};

void fn_0067bd90_emit( fn_0067bd90_use *tree, const tString* const& key )
{
	tree->use( key );
}

// FUNCTION: STARFLEETOP 0x0067bd90
template<> fn_00675ec0_map::_Imp::_Nodeptr fn_00675ec0_map::_Imp::_Lbound( const tString* const& _Kv ) const
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Key( _X ), _Kv ) )
			_X = _Right( _X );
		else
			_Y = _X, _X = _Left( _X );
	return ( _Y );
}
