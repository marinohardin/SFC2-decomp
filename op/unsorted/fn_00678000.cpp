// Unit:      unsorted/fn_00678000.cpp
// Functions: 0x00678040 to 0x006780a0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tCastMgr.h"
#include "Tiger/tstring.h"
#include <utility>

// HYPOTHESIS: a vector of 0x34-byte elements whose destructor folds with the pair's below.
class fn_00678040_vector
{
public:
	int field_0;
	std::pair<const tString, int>* field_4;
	std::pair<const tString, int>* field_8;
	std::pair<const tString, int>* field_C;
	void fn_00678040();
};

// FUNCTION: STARFLEETOP 0x00678040
void fn_00678040_vector::fn_00678040()
{
	std::pair<const tString, int>* end = field_8;
	for (std::pair<const tString, int>* p = field_4; p != end; p = (std::pair<const tString, int>*)((char*)p + 0x34))
		p->~pair();
	operator delete(field_4);
	field_C = field_8 = field_4 = 0;
}

// FUNCTION: STARFLEETOP 0x00678080
void* tCastMgr::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tCastMgr::~tCastMgr();
	if (flags & 1)
		::operator delete(this);
	return this;
}

#include "unsorted/fn_0060fd00_tree.h"
#include "unsorted/fn_006786d0_Tree.h"

// HYPOTHESIS: the SDK library match names 0x006780a0 ~map of map<char, eMapObjectType>, as it does
// 0x0060fd00. Its _Erase, 0x006786d0, is a copy of its own, so the original's map differs in type;
// the key and value types are not recovered.
class fn_006780a0_map : public fn_0060fd00_tree<fn_006780a0_map>
{
public:
	void	fn_006780a0();
	void	eraseRight( _Nodeptr root ) { ( (fn_006786d0_Tree *)this )->fn_006786d0( (fn_006786d0_Node *)root ); }
};

// The map's destructor.
// FUNCTION: STARFLEETOP 0x006780a0
void fn_006780a0_map::fn_006780a0()
{
	destroy();
}
