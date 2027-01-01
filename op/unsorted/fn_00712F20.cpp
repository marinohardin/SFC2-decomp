// Unit:      unsorted/fn_00712F20.cpp
// Functions: 0x00712f20 to 0x00712f90, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <map>
#include <string>
#include "unsorted/tStats.h"
#include "unsorted/fn_00712f90_tree.h"

// The constructor of the map of shared memory blocks by name, from the library's header.
// FUNCTION: STARFLEETOP 0x00712f20
template<> std::map<std::string, tStats::tSharedMemoryInfo*>::map(
	const std::less<std::string>& pred, const std::allocator<tStats::tSharedMemoryInfo*>& al )
	: _Tr( pred, false, al )
{
}

// MATCH-ONLY: never called; it makes VC6 emit the constructor (0x00712f20) out of line.
#pragma inline_depth(0)
void fn_00712f20_use( void* at )
{
	new( at ) std::map<std::string, tStats::tSharedMemoryInfo*>;
}
#pragma inline_depth()

// MATCH-ONLY: never called; it makes VC6 emit the erase (0x00712f90) out of line.
#pragma inline_depth(0)
void fn_00712f90_use( fn_00712f90_tree* tree, const fn_00712f90_tree::iterator& at )
{
	tree->erase( at );
}
#pragma inline_depth()
