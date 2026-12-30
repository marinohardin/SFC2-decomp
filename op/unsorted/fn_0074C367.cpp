// Unit:      unsorted/fn_0074C367.cpp
// Functions: 0x0074c367 to 0x0074c5d3, 11 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>

#include "unsorted/fn_00402b22_Inner.h"

// FUNCTION: STARFLEETOP 0x0074c3a0
const std::locale::facet* std::locale::_Getfacet( size_t id, bool useGlobal ) const
{
	std::_Lockit lock;
	const facet* found = id < _Ptr->_Nfv ? _Ptr->_Fv[id] : 0;
	if ( !found && useGlobal && _Ptr->_Xpar )
		found = id < _Locimp::_Global->_Nfv ? _Locimp::_Global->_Fv[id] : 0;
	return found;
}

// FUNCTION: STARFLEETOP 0x0074c3f6
bool std::locale::_Iscloc() const
{
	std::_Lockit lock;
	return _Ptr == _Locimp::_Clocptr ||
		( _Ptr->_Xpar && _Locimp::_Global == _Locimp::_Clocptr );
}

// MATCH-ONLY: a template, because the compiler lets a template name std::locale::_Locimp::_Global,
// which the library's header keeps to its own classes. The release step is the one at 0x00402b3a.
template<class T>
inline fn_00402b22_Inner* fn_emit_0074c4fb( T* )
{
	return (fn_00402b22_Inner*)std::locale::_Locimp::_Global;
}

// FUNCTION: STARFLEETOP 0x0074c4fb
void fn_0074c4fb()
{
	std::_Lockit lock;
	fn_00402b22_Inner* global = fn_emit_0074c4fb( (int*)0 );
	if ( global )
		delete global->fn_00402b3a();
}
