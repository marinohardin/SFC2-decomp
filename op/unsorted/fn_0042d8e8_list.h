//	fn_0042d8e8_list.h: the destructor (0x0042d8e8) and the node allocation (0x0042d9c8) of a list.
// Evidence:  library (STL)

#ifndef fn_0042d8e8_list_h
#define fn_0042d8e8_list_h 1

#include <list>
#include <string>

// MATCH-ONLY: inline and shared, so that every unit's copy is this one; unsorted/fn_0042D5FF.cpp emits them.
// Its erase (0x0042da60) is defined in unsorted/fn_0042D5FF.cpp.
template<> std::list<std::string>::iterator std::list<std::string>::erase( iterator _P );

// HYPOTHESIS: the table names the list's element long, as tModelMgr declares it, but the node is
// 0x18 bytes: the element here is 16 bytes (the lists that call it share the body).
// MATCH-ONLY: the library's _Buynode written as a specialization with that node size.
// FUNCTION: STARFLEETOP 0x0042d9c8
template<> inline std::list<long>::_Nodeptr std::list<long>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 0x18 );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return _S;
}

// MATCH-ONLY: named out here; inside list's own scope "allocator" is its member.
typedef std::list<std::string> fn_0042d8e8_strings;

// HYPOTHESIS: the element type is long, as tModelMgr's list declares it.
// FUNCTION: STARFLEETOP 0x0042d8e8
template<> inline std::list<long>::~list()
{
	// MATCH-ONLY: the range erase, written out; the call goes to the body the linker shares with the
	// list of strings.
	iterator _F = begin(), _L = end();
	while (_F != _L)
	{
		iterator _P = _F++;
		( (fn_0042d8e8_strings*)this )->erase( *(fn_0042d8e8_strings::iterator*)&_P );
	}
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

#endif // fn_0042d8e8_list_h
