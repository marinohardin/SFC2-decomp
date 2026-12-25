// Unit:      unsorted/fn_00679000.cpp
// Functions: 0x00679a30 to 0x00679a30, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

#include "Tiger/tFSCookiePart.h"
#include "Tiger/tstring.h"
#include "unsorted/twIORequest.h"
#include "unsorted/fn_00678aa0_Tree.h"

typedef std::map<twQueueName, twIORequestQueue *>::_Imp fn_00684120_tree;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and does not expand them.
template<> void fn_00684120_tree::iterator::_Inc();
template<> fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _P );

#include "unsorted/fn_00679a30_tree.h"









































// The tree's destructor.
// FUNCTION: STARFLEETOP 0x00679a30
void fn_00679a30_tree::fn_00679a30()
{
	eraseAll4();
	operator delete( _Head );
	_Head = 0, _Size = 0;
	operator delete( _Nil );
	_Nil = 0;
}
