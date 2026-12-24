// Unit:      unsorted/fn_005BB000.cpp
// Functions: 0x005bb183 to 0x005bbfda, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005bc161_tree.h"
#include "unsorted/fn_005bc1d5_tree.h"

#include <map>
#include <vector>

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the class of the callee 0x005a9959 and its argument type are unknown.
class fn_005a9959_object
{
public:
	void fn_005a9959( int value );
};

// HYPOTHESIS: the owner is unknown; the optex at +0x18 guards the access below.
class fn_005bbcab_owner
{
public:
	// HYPOTHESIS: 0x005bb7d9 is taken to be this class's: it locks the same optex at +0x18.
	int fn_005bb7d9( unsigned long mask );
	// HYPOTHESIS: taken to be this class's: same optex at +0x18, same member at +0x7e0.
	void fn_005bbc61( int value );
	int *fn_005bbcab();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0x7b4];
	int	m_7e0;
};

// FUNCTION: STARFLEETOP 0x005bb7d9
int fn_005bbcab_owner::fn_005bb7d9( unsigned long mask )
{
	m_18.Enter();

	// Counts the shifts it takes to move every set bit out of the mask.
	int count = 0;
	for( ; mask != 0; mask <<= 1 )
	{
		count++;
	}

	m_18.Leave();

	return count;
}

// FUNCTION: STARFLEETOP 0x005bbc61
void fn_005bbcab_owner::fn_005bbc61( int value )
{
	tOptex::tGuard guard( &m_18 );

	((fn_005a9959_object *)&m_7e0)->fn_005a9959( value );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005bbcab
int *fn_005bbcab_owner::fn_005bbcab()
{
	tOptex::tGuard guard( &m_18 );

	return &m_7e0;
}

// HYPOTHESIS: this and the four like it below are the library tree's destructor.
// FUNCTION: STARFLEETOP 0x005bbccb
void fn_005bc161_tree::FUN_005bbccb()
{
	FUN_005bc161(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// HYPOTHESIS: the element type is not known; the placeholder takes this function's address.
class fn_005bbd03_elem;

// MATCH-ONLY: the library's vector assign for a pointer vector, written out so that it has source
// lines in this unit.
// FUNCTION: STARFLEETOP 0x005bbd03
template<> void std::vector<fn_005bbd03_elem *>::assign( size_type _N, const value_type &_X ) { if ( size() < _N ) insert( end(), _N - size(), _X ); else if ( _N < size() ) erase( begin() + _N, end() ); }

// MATCH-ONLY: never read; taking the address makes VC6 emit the function above.
void (std::vector<fn_005bbd03_elem *>::*fn_005bbd03_use)( std::vector<fn_005bbd03_elem *>::size_type, fn_005bbd03_elem * const & ) = &std::vector<fn_005bbd03_elem *>::assign;

// FUNCTION: STARFLEETOP 0x005bbe0a
void fn_005bc1d5_tree::FUN_005bbe0a()
{
	FUN_005bc1d5(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// FUNCTION: STARFLEETOP 0x005bbf18
void fn_005bc161_tree::FUN_005bbf18()
{
	FUN_005bc347(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// MATCH-ONLY: the node insert is specialised in unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
template<> std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::iterator std::_Tree<int, std::pair<const int, long>, std::map<int, long>::_Kfn, std::less<int>, std::allocator<long> >::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V );

// The game's out-of-line copy of the library's std::map operator[], for a map of two 4-byte types,
// with the map's insert inlined into it.
// HYPOTHESIS: key is int and value long; the insert it calls (0x0057f946) does not tell 4-byte
// types apart.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005bbf50
template<> long& std::map<int, long>::operator[]( const int& _Kv )
{
	iterator _P = insert( value_type( _Kv, long() ) ).first;
	return ( ( *_P ).second );
}

// FUNCTION: STARFLEETOP 0x005bbf79
void fn_005bc161_tree::FUN_005bbf79()
{
	FUN_005bc404(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// HYPOTHESIS: the owner is unknown; it is a map of 4-byte types, or holds one at +0x0, and this
// member has the body of the map's operator[] with the insert left out of line.
class fn_005bbfb1_owner
{
public:
	long& fn_005bbfb1( const int& key );

	std::map<int, long>	m_00;
};

// FUNCTION: STARFLEETOP 0x005bbfb1
long& fn_005bbfb1_owner::fn_005bbfb1( const int& key )
{
	std::map<int, long>::iterator p = m_00.insert( std::map<int, long>::value_type( key, long() ) ).first;
	return ( ( *p ).second );
}

// FUNCTION: STARFLEETOP 0x005bbfda
void fn_005bc161_tree::FUN_005bbfda()
{
	FUN_005bc49b(begin(), end());
	::operator delete(_Head);
	_Head = 0, _Size = 0;
	::operator delete(_Nil);
	_Nil = 0;
}

// MATCH-ONLY: the caller of 0x005bbf50 is not written yet; VC6 emits the specialization only
// once the class is instantiated. Drop this line when the caller lands.
template class std::map<int, long>;

#include <vector>

#include "unsorted/fn_005bc938_elem.h"

// MATCH-ONLY: the library's copy constructor of std::vector< fn_005bc938_elem > (0x20-byte
// elements), written out as the instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x005bbe42
template<>
std::vector< fn_005bc938_elem >::vector( const std::vector< fn_005bc938_elem >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	fn_005bc938_elem* last = x._Last;
	fn_005bc938_elem* src = x._First;
	fn_005bc938_elem* dst = _First;
	for( ; src != last; ++dst, ++src )
		FUN_005ab4ac( dst, *src );
	_Last = dst;
	_End = dst;
}

// MATCH-ONLY: never called; it makes the compiler emit the copy constructor above out of line.
std::vector< fn_005bc938_elem > fn_005bbe42_use( const std::vector< fn_005bc938_elem >& x )
{
	return x;
}
