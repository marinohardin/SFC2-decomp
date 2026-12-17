// Unit:      unsorted/fn_005CD000.cpp
// Functions: 0x005cd17c to 0x005cde70, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <new>

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x005cde02.
struct fn_005cde02_elem
{
	fn_005cde02_elem(const fn_005cde02_elem&);
};

// FUNCTION: STARFLEETOP 0x005cdcdc
void fn_005cdcdc(fn_005cde02_elem* _P, const fn_005cde02_elem& _V)
{
	new ((void*)_P) fn_005cde02_elem(_V);
}

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x005cddb9.
struct fn_005cddb9_elem
{
	fn_005cddb9_elem(const fn_005cddb9_elem&);
};

// MATCH-ONLY: opens std::map<int, int>'s protected tree members to the copy below: its fields
// and its _Init (0x0055fd14).
struct fn_005cdd09_tree : std::map<int, int>::_Imp
{
	void fn_Fields(const fn_005cdd09_tree& _X)
		{allocator = _X.allocator;
		key_compare = _X.key_compare;
		_Multi = _X._Multi; }
	void fn_Init() {_Init(); }
};

// HYPOTHESIS: a std::map<int, int>, whose copy constructor calls the tree's _Init (0x0055fd14,
// std::map<int, int>'s) and then a second copy of the tree's _Copy at 0x005ce0a0; the exe's
// other copy is 0x0055fcb2, which keeps the library's name.
struct fn_005cdd09_map
{
	fn_005cdd09_map(const fn_005cdd09_map& _X)
		{((fn_005cdd09_tree*)this)->fn_Fields(*(const fn_005cdd09_tree*)&_X);
		((fn_005cdd09_tree*)this)->fn_Init();
		fn_005ce0a0(_X); }
	void fn_005ce0a0(const fn_005cdd09_map& _X);

	char m00[sizeof (std::map<int, int>)];
};

// HYPOTHESIS: the library allocator construct() instantiation for std::map<int, int>.
// FUNCTION: STARFLEETOP 0x005cdd09
void fn_005cdd09( fn_005cdd09_map* _P, const fn_005cdd09_map& _V )
{
	new ( (void*)_P ) fn_005cdd09_map( _V );
}

// FUNCTION: STARFLEETOP 0x005cdd54
void fn_005cdd54(fn_005cddb9_elem* _P, const fn_005cddb9_elem& _V)
{
	new ((void*)_P) fn_005cddb9_elem(_V);
}
