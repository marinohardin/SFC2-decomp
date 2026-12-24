// Unit:      unsorted/fn_0046A000.cpp
// Functions: 0x0046ad61 to 0x0046ad85, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

// Defined in unsorted/fn_00520000.cpp; declared here so that it stays a call.
template<> std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// HYPOTHESIS: a list owner with its head pointer at +4 and an element count at +8; each node is
// next, previous. The function unlinks and frees the node before the head.
class fn_0046ad61_object
{
public:
	void fn_0046ad61();

	int pad00;
	int* m04;
	int m08;
};

// FUNCTION: STARFLEETOP 0x0046ad61
void fn_0046ad61_object::fn_0046ad61()
{
	int* node = (int*)m04[1];
	*(int*)node[1] = *node;
	*(int*)(*node + 4) = node[1];
	delete node;
	m08--;
}

// The library's std::list<int>::insert.
// MATCH-ONLY: the library's body written as an inline specialization, so that it has source lines.
// FUNCTION: STARFLEETOP 0x0046ad85
template<> inline std::list<int>::iterator std::list<int>::insert( iterator _P, const int& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = _Buynode( _S, _Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return (iterator( _S ));
}

// MATCH-ONLY: never called; taking the address makes VC6 emit the function above.
void fn_0046ad85_use()
{
	std::list<int>::iterator (std::list<int>::*p)( std::list<int>::iterator, const int& ) = &std::list<int>::insert;
	std::list<int> l;
	(l.*p)( l.begin(), 0 );
}
