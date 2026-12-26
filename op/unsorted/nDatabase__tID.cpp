// Unit:      unsorted/nDatabase__tID.cpp
// Functions: 0x0055beb5 to 0x0055c152, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/tStoresState.h"

// fn_0055bf8c_Pair is in unsorted/fn_0055bf8c_Pair.h; empty lines keep the line numbers.
#include "unsorted/fn_0055bf8c_Pair.h"

#include "unsorted/fn_0055beb5_elem.h"
#include "unsorted/fn_0055c1a4_tree.h"
#include "unsorted/fn_0055b247_tree.h"
#include "unsorted/fn_0055b36d_tree.h"
#include "unsorted/fn_0055bf76_value.h"

// FUNCTION: STARFLEETOP 0x0055beb5
fn_0055beb5_elem::fn_0055beb5_elem( const fn_0055beb5_elem& source ) : first( source.first ), second( source.second )
{
}

// FUNCTION: STARFLEETOP 0x0055bf23
fn_0055bf8c_Pair::fn_0055bf8c_Pair( const fn_0055bf8c_Pair& source ) : first( source.first ), second( source.second )
{
}

// HYPOTHESIS: the value is the (tID, string) pair of fn_0055beb5_elem, by its members.
// FUNCTION: STARFLEETOP 0x0055bf76
void fn_0055bf76_value::fn_0055bf76()
{
	// MATCH-ONLY: the members' destructors in turn; the pair's own is not expanded here.
	((fn_0055beb5_elem*)this)->second.~basic_string();
	using nDatabase::tID;
	((fn_0055beb5_elem*)this)->first.tID::~tID();
}

// FUNCTION: STARFLEETOP 0x0055bf8c
fn_0055bf8c_Pair::~fn_0055bf8c_Pair()
{
}

// HYPOTHESIS: the operator[] of the map from tID to string whose tree insert is 0x0055c1a4.
class fn_0055bfc1_map
{
public:
	std::string& fn_0055bfc1( const nDatabase::tID& key );

	fn_0055c1a4_tree m_0x00;
};

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw() as in
// unsorted/fn_0055B1D7.cpp: the original sets no exception state before the two strings of
// 0x0055bfc1 are destroyed.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if ( !_Built || _Ptr == 0 )
		;
	else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// FUNCTION: STARFLEETOP 0x0055bfc1
std::string& fn_0055bfc1_map::fn_0055bfc1( const nDatabase::tID& key )
{
	fn_0055c1a4_tree::_Pairib r = m_0x00.fn_0055c1a4( fn_0055beb5_elem( key, std::string() ).first );
	return ((fn_0055beb5_elem*)&r.first._Ptr->_Value)->second;
}

#include "unsorted/fn_0055c249_tree.h"

// HYPOTHESIS: the map's value type, a (tID, tStoresState) pair as fn_0055bf8c_Pair, whose
// destructor is inlined here; the symbol table names its constructor nDatabase::tID::tID.
struct fn_0055c152_Pair
{
	fn_0055c152_Pair( const nDatabase::tID& a, const tStoresState& b );
	nDatabase::tID first;
	tStoresState second;
};

// fn_0055c039_map is in unsorted/fn_0055c039_map.h; empty lines keep the line numbers.
#include "unsorted/fn_0055c039_map.h"








// FUNCTION: STARFLEETOP 0x0055c039
tStoresState& fn_0055c039_map::fn_0055c039( const nDatabase::tID& key )
{
	fn_0055c249_tree::_Pairib r = m_0x00.fn_0055c249( fn_0055c152_Pair( key, tStoresState() ).first );
	return ((fn_0055c152_Pair*)&r.first._Ptr->_Value)->second;
}

// FUNCTION: STARFLEETOP 0x0055c0bc
void fn_0055b247_tree::fn_0055c0bc()
{
	erase( iterator( m_head->left ), iterator( m_head ) );
}

// FUNCTION: STARFLEETOP 0x0055c0d0
fn_0055beb5_elem::fn_0055beb5_elem( const nDatabase::tID& a, const std::string& b ) : first( a ), second( b )
{
}

// FUNCTION: STARFLEETOP 0x0055c13e
void fn_0055b36d_tree::fn_0055c13e()
{
	erase( iterator( m_head->left ), iterator( m_head ) );
}

// FUNCTION: STARFLEETOP 0x0055c152
fn_0055c152_Pair::fn_0055c152_Pair( const nDatabase::tID& a, const tStoresState& b )
	: first( a ), second( b )
{
}
