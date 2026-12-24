// Unit:      unsorted/fn_0050D000.cpp
// Functions: 0x0050d0fa to 0x0050deb5, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

#include "Tiger/tbasicfile.h"

// HYPOTHESIS: the list's element, 0x24 bytes by the copy in 0x0050de56; nothing shows its members.
struct fn_0050de56_element
{
	int field_0[9];
};

// FUNCTION: STARFLEETOP 0x0050d976
void fn_0050d976( tBasicFile *param_1, unsigned short param_2 )
{
	char buffer[512];

	while ( param_2 )
	{
		unsigned long count = param_2;
		if ( count > 512 )
			count = 512;
		param_1->mRead( buffer, count );
		param_2 -= count;
	}
}

// HYPOTHESIS: the list's node allocator, defined below.
int* __stdcall fn_0050de91(int* a, int* b);

// MATCH-ONLY: the library's single-element insert, the header's body written out as a
// specialization so that it has source lines in this unit and calls 0x0050de91 by its name.
// FUNCTION: STARFLEETOP 0x0050de56
template<> std::list<fn_0050de56_element>::iterator std::list<fn_0050de56_element>::insert( iterator _P, const fn_0050de56_element& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = (_Nodeptr)fn_0050de91( (int*)_S, (int*)_Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
std::list<fn_0050de56_element>::iterator (std::list<fn_0050de56_element>::*g_fn_0050de56)( std::list<fn_0050de56_element>::iterator, const fn_0050de56_element& ) = &std::list<fn_0050de56_element>::insert;

// HYPOTHESIS: a tree-node allocator, as 0x0052090a, for a node of 0x2c bytes.
// FUNCTION: STARFLEETOP 0x0050de91
int* __stdcall fn_0050de91(int* a, int* b)
{
	int* node = (int*)operator new(0x2c);
	node[0] = (int)(a ? a : node);
	node[1] = (int)(b ? b : node);
	return node;
}
