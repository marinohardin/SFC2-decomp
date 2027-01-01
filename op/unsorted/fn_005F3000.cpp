// Unit:      unsorted/fn_005F3000.cpp
// Functions: 0x005f34de to 0x005f3ea0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' members are called, never emitted here
#include <set>
#include "unsorted/fn_00485d3d_value.h"










// MATCH-ONLY: the original's library's _Min and _Max, which stop at a node's nil flag (+0x21);
// the toolchain's compare with a static nil node instead. Left is at +0x0, right at +0x8.
template<class _Np> inline _Np fn_TreeMin( _Np _P )
{
	while ( !*( (char*)*(_Np*)_P + 0x21 ) )
		_P = *(_Np*)_P;
	return ( _P );
}

template<class _Np> inline _Np fn_TreeMax( _Np _P )
{
	while ( !*( (char*)*( (_Np*)_P + 2 ) + 0x21 ) )
		_P = *( (_Np*)_P + 2 );
	return ( _P );
}

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00556ae8_tree.h"

// fn_005f3dfb_tree is in unsorted/fn_005f3dfb_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_005f3dfb_tree.h"


































#include "unsorted/fn_005f3c4f_tree.h"
#include "unsorted/fn_0042a3f3_object.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_00557334_map.h"
#include "unsorted/fn_005598e2_tree.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tAuctionItem.h"
#include "unsorted/tMetaClientShipPanelCreator.h"	// tMetaClientShipPanel
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// The SDK's inline tOptex destructor, the body unsorted/tClientCharacter.cpp claims (0x004296c8).
// MATCH-ONLY: the SDK declares no throw(); the original sets no unwind state before the call.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// MATCH-ONLY: the casts name the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}
template<> inline tAccessPointer< tMetaMapHex, tSingleAccessWrapper< tMetaMapHex > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

#include "unsorted/fn_00402fe2_sstream.h"
#include "Tiger/tstring.h"
#include "unsorted/tObject_0090b730.h"

void fn_004d33d4( long arg1, tString arg2 );
// Defined in unsorted/fn_004D2000.cpp; no header declares it.
int __stdcall fn_004d269b( int a, int b, char c );

// Declared only: the original calls the game's copies (0x0041a2f0, 0x00461164, 0x0042d292,
// 0x005ed7ac, 0x00604259), and 0x005f3b8e, defined below.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( long _X );
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;
template<> const char* std::string::c_str() const;
template<> std::vector<nDatabase::tID>::reference std::vector<nDatabase::tID>::at( size_type _P );
template<> int& tAccessPointer< int, int >::operator*();

// HYPOTHESIS: for each of the four bid buttons, the kind of bid it places, the text of its label
// and the name 0x004d269b switches it by.
extern int g_00877fac[4];
extern const char* g_00877fbc[4];
extern const char* g_00877fcc[4];

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// stream's `vbase destructor' (0x00401fd2) is expanded, as in the original; what used that budget
// is not recovered.
inline int fn_005f34de_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Sets the texts of the bid buttons (or, outside state 5, only the one that buys) for the selected
// ship, and switches on those the character can pay for.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) by its one symbol and the map's
// operator[] by the class it is claimed with.
// FUNCTION: STARFLEETOP 0x005f34de
void tMetaClientShipPanel::fn_005f34de()
{
	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { int ( __stdcall *plain )( int, int, char ); int ( fn_004d2636_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;

	tOptex::tGuard guard( &field_b8 );

	bool selected = field_1c8 > -1 && field_1c8 < field_194.size();

	if( gObject_0090b730.fn_0060ca4f() == 5 )
	{
		int i;
		for( i = 0; i < 4; ++i )
		{
			fn_004d33d4( 0x11411 + i, g_00877fbc[i] );
		}
		for( i = 0; i < 4; ++i )
		{
			fn_004d33d4( 0x1140d + i, "" );
			( field_e0.*enable.member )( field_160, (int)g_00877fcc[i], false );
		}

		if( selected )
		{
			nDatabase::tID shipID = field_194.at( field_1c8 );
			tAuctionItem& item = ( (fn_00557334_map&)field_168 ).dc_GetOrInsertAuctionItem( shipID );
			for( int j = 0; j < 4; ++j )
			{
				std::stringstream stream;
				int32u bid = item.dc_GetBidForOption( g_00877fac[j], ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
				int32u cost = item.dc_GetCostOfBid( g_00877fac[j], ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
				bool canPay = ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aaab() >= cost;
				stream << (long)bid;
				if( canPay )
				{
					stream << " (" << (long)cost << ")";
				}
				fn_004d33d4( 0x1140d + j, stream.str().c_str() );
				( field_e0.*enable.member )( field_160, (int)g_00877fcc[j], canPay );
			}
		}
	}
	else
	{
		( field_e0.*enable.member )( field_160, (int)"BuyShip", false );

		if( selected )
		{
			nDatabase::tID shipID = field_194.at( field_1c8 );
			tAuctionItem& item = ( (fn_00557334_map&)field_168 ).dc_GetOrInsertAuctionItem( shipID );
			int32u cost = item.dc_GetCostOfBid( 0, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
			bool canPay = ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aaab() >= cost;
			( field_e0.*enable.member )( field_160, (int)"BuyShip", canPay );
		}
	}
	fn_005f34de_budget( (const int*)this ); fn_005f34de_budget( (const int*)this );
	fn_005f34de_budget( (const int*)this ); fn_005f34de_budget( (const int*)this );
	fn_005f34de_budget( (const int*)this ); fn_005f34de_budget( (const int*)this );
	fn_005f34de_budget( (const int*)this ); fn_005f34de_budget( (const int*)this );
	fn_005f34de_budget( (const int*)this ); fn_005f34de_budget( (const int*)this );
}

// Passes slot 20 whether the character's hex lists the character's number (or the character's own
// test holds) and has a planet or a star base, and 0x0042a3f3 says no.
// HYPOTHESIS: the map's value is an integer word, as in 0x005b8bb0.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) and the iterator's increment
// (0x0052e144) by their one symbol; 0x0042a3f3 is claimed as void, but this caller tests al.
// FUNCTION: STARFLEETOP 0x005f395e
void tMetaClientShipPanel::fn_005f395e()
{
	tOptex::tGuard guard( &field_b8 );

	bool (fn_0042a3f3_object::*test)() = (bool (fn_0042a3f3_object::*)()) &fn_0042a3f3_object::FUN_0042a3f3;
	fn_0042a480_object& character = (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
	tMetaMapHex& hex = (tMetaMapHex&)*(tAccessPointer< int, int >&)character.FUN_0042ab08();

	bool found = false;
	for( std::map< int32, float >::iterator it = hex.fn_0053a2fc().begin(); it != hex.fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
	{
		if( *(const int32*)&( *it ).second == character.FUN_0042aa4b() || character.FUN_0042a45f() )
		{
			found = true;
		}
	}

	fn_slot20( !( ( (fn_0042a3f3_object*)&character )->*test )() && found && ( hex.fn_0053a33c() > 0 || hex.fn_0053a35c() > 0 ) );
}

// Stores the ships of the answer into the wrapped tree.
// MATCH-ONLY: the casts name the folded Lock (0x0042c709) and operator* (0x00604259) by their one
// symbol; the container's inline assignment hands the tree to its own (0x005f3bbb).
// FUNCTION: STARFLEETOP 0x005f3a83
void tMetaClientShipPanel::fn_005f3a83( const fn_00556ab0_Member* ships )
{
	tOptex::tGuard guard( &field_b8 );

	(fn_00556ab0_Member&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_17c ).Lock() = *ships;
}

// Stores the item bid on among the panel's ships, or erases it when the answer's number is 3.
// MATCH-ONLY: the casts name the map's functions by the class they are claimed with.
// FUNCTION: STARFLEETOP 0x005f3afb
void tMetaClientShipPanel::fn_005f3afb( const tAuctionItem* item, int result )
{
	tOptex::tGuard guard( &field_b8 );

	if( item->dc_GetItemID().IsValid() )
	{
		if( result == 3 )
		{
			( (fn_00557334_map&)field_168 ).fn_005f3ce1( item->dc_GetItemID() );
		}
		else
		{
			( (fn_00557334_map&)field_168 ).dc_GetOrInsertAuctionItem( item->dc_GetItemID() ) = *item;
		}
		fn_005f2ea0();
	}
}

template<> void std::vector<nDatabase::tID>::_Xran() const;

// HYPOTHESIS: the library's at() of a vector of 16-byte elements, taken to be the panel's
// vector of database IDs.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005f3b8e
template<> std::vector<nDatabase::tID>::reference std::vector<nDatabase::tID>::at( size_type _P )
{
	if( size() <= _P )
		_Xran();
	return ( *( begin() + _P ) );
}
// MATCH-ONLY: exists only to make this unit emit the function above; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_005f3b8e( std::vector<nDatabase::tID>* v )
{
	v->at( 0 );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x005f3bbb
fn_00556ae8_tree& fn_00556ae8_tree::operator=( const fn_00556ae8_tree& other )
{
	if( this != &other )
	{
		erase( iterator( m_head->left ), iterator( m_head ) );
		// HYPOTHESIS: the byte at +1 is the tree's comparison object.
		m_00[1] = other.m_00[1];
		fn_00556b5c( other );
	}
	return *this;
}

// HYPOTHESIS: a map's operator[] over that tree; the node's value is the key and an integer.
// FUNCTION: STARFLEETOP 0x005f3bf1
int& fn_005f3dfb_tree::fn_005f3bf1( const nDatabase::tID& key )
{
	fn_005f3dfb_result r = fn_005f3dfb( std::pair<nDatabase::tID, int>( key, 0 ).first );
	return *(int*)( (char*)r.first.node + 0x1c );
}

// FUNCTION: STARFLEETOP 0x005f3c4f
void fn_005f3c4f_tree::fn_005f3c4f()
{
	fn_005f3d32(iterator(m_head->left), iterator(m_head));
	::operator delete(m_head);
	m_head = 0, m_size = 0;
	::operator delete(m_nil);
	m_nil = 0;
}

// HYPOTHESIS: the library's erase of a key: the equal range, its length, then the range erase.
// MATCH-ONLY: the casts name the tree's lower bound and range erase by the classes they are
// claimed with.
// The library's report of that at()'s subscript out of range.
// FUNCTION: STARFLEETOP 0x005f3c87
template<> void std::vector<nDatabase::tID>::_Xran() const
{
	throw std::out_of_range( "invalid vector<T> subscript" );
}

// FUNCTION: STARFLEETOP 0x005f3ce1
unsigned int fn_00557334_map::fn_005f3ce1( const nDatabase::tID& key )
{
	fn_00556ae8_tree::iterator last( (fn_00556ae8_tree::node*)m_0x00.fn_005f42c2( key ) );
	fn_00556ae8_tree::iterator first( (fn_00556ae8_tree::node*)( (const fn_005598e2_tree&)m_0x00 ).fn_0056eeb2( key ) );
	unsigned int count = 0;
	{
		for( fn_00556ae8_tree::iterator it = first; it != last; ( (fn_00557011_Iterator&)it ).dc_MoveToNext() )
			++count;
	}
	( (fn_00556ae8_tree&)m_0x00 ).erase( first, last );
	return count;
}

// HYPOTHESIS: the library's tree range erase; 0x005f410b erases a subtree and 0x005f3ea0 one
// element.
// FUNCTION: STARFLEETOP 0x005f3d32
fn_005f3c4f_tree::iterator fn_005f3c4f_tree::fn_005f3d32(iterator first, iterator last)
{
	if (m_size == 0 || first != iterator(m_head->left) || last != iterator(m_head))
	{
		while (first != last)
			fn_005f3ea0(first++);
		return first;
	}
	fn_005f410b(m_head->parent);
	m_head->parent = m_nil, m_size = 0;
	m_head->left = m_head, m_head->right = m_head;
	return iterator(m_head->left);
}

// HYPOTHESIS: empties the tree; a second body beside the destructor's (0x005f3c4f).
// FUNCTION: STARFLEETOP 0x005f3da6
void fn_005f3c4f_tree::fn_005f3da6()
{
	fn_005f3d32(iterator(m_head->left), iterator(m_head));
}

// FUNCTION: STARFLEETOP 0x005f3dba
fn_005f3dfb_iterator fn_005f3dfb_tree::fn_005f3dba(const nDatabase::tID& key)
{
	fn_005f3dfb_iterator p(fn_005f428d(key));
	return (p.node == end().node || key < p.node->value ? end() : p);
}

// HYPOTHESIS: the tree's single-element insert, as 0x005c72c4, for a database ID key.
// FUNCTION: STARFLEETOP 0x005f3dfb
fn_005f3dfb_result fn_005f3dfb_tree::fn_005f3dfb(const nDatabase::tID& value)
{
	fn_005f3dfb_node* x = m_head->parent;
	fn_005f3dfb_node* y = m_head;
	bool comp = true;
	while (x != m_nil)
	{
		y = x;
		comp = value < x->value;
		x = comp ? x->left : x->right;
	}
	if (m_multi)
		return fn_005f3dfb_result(fn_005f4143(x, y, value), true);
	fn_005f3dfb_iterator j(y);
	if (!comp)
		;
	else if (j.node == m_head->left)
		return fn_005f3dfb_result(fn_005f4143(x, y, value), true);
	else
		j.fn_0042dcfb();
	if (j.node->value < value)
		return fn_005f3dfb_result(fn_005f4143(x, y, value), true);
	return fn_005f3dfb_result(j, false);
}

// The game's out-of-line copy of the library's single-element tree erase.
// HYPOTHESIS: the tree is a set of the stand-in above; 0x00556fd0 and 0x00558526 are the rotations,
// 0x0052aad3 the iterator's increment.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005f3ea0
template<> std::_Tree<fn_00485d3d_value, fn_00485d3d_value, std::set<fn_00485d3d_value>::_Kfn, std::less<fn_00485d3d_value>, std::allocator<fn_00485d3d_value> >::iterator std::_Tree<fn_00485d3d_value, fn_00485d3d_value, std::set<fn_00485d3d_value>::_Kfn, std::less<fn_00485d3d_value>, std::allocator<fn_00485d3d_value> >::erase( iterator _P )
{
	// MATCH-ONLY: the nil node is read from the object (+0x8) and a node's nil flag from +0x21,
	// where the original's library kept them; the toolchain's xtree has neither.
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == *(_Nodeptr*)( (char*)this + 8 ) )
		_X = _Left( _Y );
	else
		_Y = fn_TreeMin( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( *( (char*)_Y + 0x20 ), *( (char*)_Z + 0x20 ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = fn_TreeMin( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == *(_Nodeptr*)( (char*)this + 8 ) )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = fn_TreeMax( _X );
	}
	// MATCH-ONLY: the colour is a byte at +0x20 (red 0, black 1) and the size sits at +0x10 in the
	// original's library.
	if ( *( (char*)_Y + 0x20 ) == 1 )
	{
		for ( ; _X != _Root() && *( (char*)_X + 0x20 ) == 1; _X = _Parent( _X ) )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( *( (char*)_Left( _W ) + 0x20 ) == 1 && *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Right( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Left( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Rrotate( _W );
					_W = _Right( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Right( _W ) + 0x20 ) = 1;
				_Lrotate( _Parent( _X ) );
				break;
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( *( (char*)_W + 0x20 ) == 0 )
				{
					*( (char*)_W + 0x20 ) = 1;
					*( (char*)_Parent( _X ) + 0x20 ) = 0;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( *( (char*)_Right( _W ) + 0x20 ) == 1 && *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_W + 0x20 ) = 0;
					continue;
				}
				else if ( *( (char*)_Left( _W ) + 0x20 ) == 1 )
				{
					*( (char*)_Right( _W ) + 0x20 ) = 1;
					*( (char*)_W + 0x20 ) = 0;
					_Lrotate( _W );
					_W = _Left( _Parent( _X ) );
				}
				*( (char*)_W + 0x20 ) = *( (char*)_Parent( _X ) + 0x20 );
				*( (char*)_Parent( _X ) + 0x20 ) = 1;
				*( (char*)_Left( _W ) + 0x20 ) = 1;
				_Rrotate( _Parent( _X ) );
				break;
			}
		*( (char*)_X + 0x20 ) = 1;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--*(size_type*)( (char*)this + 0x10 );
	return ( _P );
}
