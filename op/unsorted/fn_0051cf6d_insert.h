//	fn_0051cf6d_insert.h: the insert of the list of the captains' requests.
// Evidence:  0x0051cf6d, the library's single-element insert.

#ifndef fn_0051cf6d_insert_h
#define fn_0051cf6d_insert_h 1

#include <list>
#include "unsorted/tObject_0051c280_arg.h"

// HYPOTHESIS: the list's node allocator, as 0x00525bac; pointer-sized words stand in for the node
// type.
int* __stdcall fn_005d6b3c(int* a, int* b);

// HYPOTHESIS: the list is the one of the captains' requests (0x0051c2a0), by its 0x14-byte element.
// MATCH-ONLY: the library's single-element insert, the header's body written out as an
// inline specialization so that every unit that emits it calls 0x005d6b3c by its name.
// FUNCTION: STARFLEETOP 0x0051cf6d
template<> inline std::list<tObject_0051c280_arg>::iterator std::list<tObject_0051c280_arg>::insert( iterator _P, const tObject_0051c280_arg& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = (_Nodeptr)fn_005d6b3c( (int*)_S, (int*)_Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

#endif	// fn_0051cf6d_insert_h
