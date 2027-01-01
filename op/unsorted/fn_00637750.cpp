// Unit:      unsorted/fn_00637750.cpp
// Functions: 0x00637750 to 0x00637810, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tApplication.h"
#include <windows.h>
#include <map>
#define TWQUEUENAME_INLINE_COPY
#include "unsorted/twIORequest.h"

typedef std::map<twQueueName, twIORequestQueue *> fn_00637750_map;

// MATCH-ONLY: the library's iterator step written inline, where op/xtree leaves it out of line:
// 0x006377b0 has it expanded.
template<> inline void fn_00637750_map::_Imp::const_iterator::_Inc()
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

// MATCH-ONLY: the library's two function templates, written out so that each claim has a line of
// its own.
namespace std
{
// FUNCTION: STARFLEETOP 0x00637750
template<> inline void _Construct( fn_00637750_map::value_type *_P, const fn_00637750_map::value_type &_V )
{
	new ( (void *)_P ) fn_00637750_map::value_type( _V );
}

// FUNCTION: STARFLEETOP 0x006377b0
template<> inline void _Distance( fn_00637750_map::const_iterator _F, fn_00637750_map::const_iterator _L, unsigned int &_N, bidirectional_iterator_tag )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

// MATCH-ONLY: taking their addresses makes this unit emit the two library functions above. Not a
// function of the original.
void fn_emit_00637750( void (**construct)( fn_00637750_map::value_type *, const fn_00637750_map::value_type & ),
	void (**distance)( fn_00637750_map::const_iterator, fn_00637750_map::const_iterator, unsigned int &, std::bidirectional_iterator_tag ) )
{
	*construct = std::_Construct;
	*distance = std::_Distance;
}

// FUNCTION: STARFLEETOP 0x00637810
bool tApplication::fn_00637810()
{
	return true;
}
