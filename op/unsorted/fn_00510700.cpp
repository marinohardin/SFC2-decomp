// Unit:      unsorted/fn_00510700.cpp
// Functions: 0x00510700 to 0x00510955, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <utility>

// MATCH-ONLY: the library's node allocation of the list of long pairs, written out as a
// specialization with the header's body so that it has source lines in this unit.

namespace std
{

// FUNCTION: STARFLEETOP 0x00510955
template<> list< pair<long, long> >::_Nodeptr list< pair<long, long> >::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}

}

// MATCH-ONLY: a pointer to a public member that calls _Buynode, so that the specialization is
// emitted in this unit.
void (std::list< std::pair<long, long> >::*g_fn_00510955)( const std::pair<long, long>& ) = &std::list< std::pair<long, long> >::push_back;
