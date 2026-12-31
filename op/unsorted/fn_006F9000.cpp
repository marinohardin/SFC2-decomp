// Unit:      unsorted/fn_006F9000.cpp
// Functions: 0x006f9640 to 0x006f9730, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <string>
#include <vector>
#include "Common/DataStore/Streamable.h"
#include "unsorted/tStats.h"

typedef nDataStore::tStreamable::iObjectIDInfoLookup fn_006f9640_map;
typedef std::pair<const std::string, tStats::tSharedMemoryInfo*> fn_006f96b0_pair;
typedef std::pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo> fn_006f96f0_pair;
typedef std::vector<unsigned char> fn_006f9730_vector;

// MATCH-ONLY: never called; the two pair destructors are first instantiated with inline expansion
// on, so that the string's destructor is expanded in them.
void fn_emit_006f96b0( fn_006f96b0_pair* shared, fn_006f96f0_pair* info )
{
	shared->~fn_006f96b0_pair();
	info->~fn_006f96f0_pair();
}

// The library's map constructor (<map>), written as a specialization so its body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f9640
template<> fn_006f9640_map::map( const key_compare& _Pred, const allocator_type& _Al )
	: _Tr( _Pred, false, _Al )
{
}

// FUNCTION: STARFLEETOP 0x006f96b0 ??1?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAVtSharedMemoryInfo@tStats@@@std@@QAE@XZ

// FUNCTION: STARFLEETOP 0x006f96f0 ??1?$pair@QBVtype_info@@VtObjectIDInfo@tStreamable@nDataStore@@@std@@QAE@XZ

// The library's _Ucopy (<vector>), written as a specialization so its body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f9730
template<> fn_006f9730_vector::iterator fn_006f9730_vector::_Ucopy( const_iterator _F, const_iterator _L, iterator _P )
{
	for ( ; _F != _L; ++_P, ++_F )
		allocator.construct( _P, *_F );
	return ( _P );
}

// MATCH-ONLY: opens the vector's protected _Ucopy to the function below.
struct fn_emit_006f9730_open : public fn_006f9730_vector
{
	void fn_emit_006f9730( const unsigned char* first, const unsigned char* last, unsigned char* to );
};

// MATCH-ONLY: never called; make the unit emit the functions claimed above, which the library
// defines inline.
#pragma inline_depth(0)
void fn_emit_006f9640( void* place, fn_006f96b0_pair* shared, fn_006f96f0_pair* info )
{
	new( place ) fn_006f9640_map;
	shared->~fn_006f96b0_pair();
	info->~fn_006f96f0_pair();
}

void fn_emit_006f9730_open::fn_emit_006f9730( const unsigned char* first, const unsigned char* last, unsigned char* to )
{
	_Ucopy( first, last, to );
}
#pragma inline_depth()
