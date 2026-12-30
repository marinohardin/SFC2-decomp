// Unit:      unsorted/fn_0074C367.cpp
// Functions: 0x0074c367 to 0x0074c5d3, 11 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <locale>
#include <stdlib.h>

#include "unsorted/fn_00402b22_Inner.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0074c367
void fn_0074c367()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: as above.
// FUNCTION: STARFLEETOP 0x0074c373
void fn_0074c373()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the class and name of this global are not known; no code names it. Its constructor
// does nothing and its destructor is out of line (the function pushed at 0x0074c38a).
class fn_0074c389_Global
{
public:
	~fn_0074c389_Global();
};

// FUNCTION: STARFLEETOP 0x0074c38a
// FUNCTION: STARFLEETOP 0x0074c389
fn_0074c389_Global g_0074c389;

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
