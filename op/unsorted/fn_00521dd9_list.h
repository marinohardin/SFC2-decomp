//	fn_00521dd9_list.h: the library's destructor of std::list<void*> (0x00521dd9).
// Evidence:  library (STL)

#ifndef fn_00521dd9_list_h
#define fn_00521dd9_list_h 1

#include <list>

// MATCH-ONLY: the library's single-element erase (0x005220d5), a member of its own so that the
// destructor below calls it; the compiler expands the library's.
struct fn_005220d5_list
{
	std::list< void* >::iterator fn_005220d5( std::list< void* >::iterator _P );
};

// The library's destructor of std::list<void*>, with its range erase expanded.
// MATCH-ONLY: inline and shared, so that every unit's copy is this one; unsorted/fn_00521D73.cpp emits it.
// FUNCTION: STARFLEETOP 0x00521dd9
template<> inline std::list< void* >::~list()
{
	// MATCH-ONLY: the range erase, written out: the compiler does not expand its own copy here.
	iterator _F = begin(), _L = end();
	while (_F != _L)
		( (fn_005220d5_list*)this )->fn_005220d5( _F++ );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

#endif // fn_00521dd9_list_h
