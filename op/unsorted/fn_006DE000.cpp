// Unit:      unsorted/fn_006DE000.cpp
// Functions: 0x006de0c0 to 0x006deef0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_SERVERREQUESTOP_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see WONAPI__ServerRequestOp.h
// The deleting destructor of ServerOp (0x006de8f0) is claimed by symbol, so ServerOp keeps its implicit destructor here.
#define WONAPI_VFTABLES_BY_ADDRESS	// MATCH-ONLY: 0x006deef0 stores the vftable of RecvMsgOp by address: no copy of 0x005d7c44 from here
#include <new>
#define FN_0046DE63_EXPANDED_4	// MATCH-ONLY: 0x006ded20 expands the release twice and calls it twice
#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006de330_type.h"
#include "unsorted/fn_006de350_type.h"
// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006de910_owner.h"
#define WONAPI_RECVMSGOP_DTOR_DECLARED	// MATCH-ONLY: 0x006deef0 expands the constructor; another unit defines the destructor
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x006de100 calls these three, which other units define
#define XSTRING_OUT_OF_LINE_ERASE
#define XSTRING_OUT_OF_LINE_GROW
#include <list>
#include "unsorted/fn_006cf290_object.h"
#include "unsorted/fn_006cf770_owner.h"
#include "unsorted/fn_006dbd80_Value.h"
#include "unsorted/fn_006e0530_lock.h"
#include "unsorted/fn_006dc5c0_tree.h"	// above every function, or VC6 expands begin()
#define WONAPI_TRACKER_SLOT_DECLARED
#define WONAPI_SOCKETOP_DTOR_DECLARED	// as below: this header includes WONAPI__SocketOp.h first
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#define FN_005D9200_OBJECT_CONSTRUCTOR
#include "unsorted/WONAPI__AsyncOpWithTracker.h"

// HYPOTHESIS: the tree's value as a pair of a key and a counted pointer.
struct fn_006de0c0_ref
{
	fn_006de0c0_ref(const fn_006de0c0_ref& other)
	{
		mPtr = other.mPtr ? other.mPtr->fn_addref() : 0;
	}

	fn_006deaf0_object* mPtr;
};

struct fn_006de0c0_pair
{
	unsigned long first;
	fn_006de0c0_ref second;
};

// HYPOTHESIS: the library's _Construct(pointer, value).
// FUNCTION: STARFLEETOP 0x006de0c0
void fn_006de0c0(fn_006d3290_tree::value_type *_P, const fn_006d3290_tree::value_type& _V)
{
	new ((void*)_P) fn_006de0c0_pair((const fn_006de0c0_pair&)_V);
}

namespace std
{
// MATCH-ONLY: the original calls assign for the first of two strings and expands it for the second;
// the constructor below is the second's, and this is the body of assign( _X, 0, npos ).
template<> inline wstring& wstring::assign( const wstring& _X )
{
	const size_type _P = 0, _M = (size_type)-1;
	if ( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if ( _M < _N )
		_N = _M;
	if ( this == &_X )
		erase( (size_type)( _P + _N ), (size_type)-1 ), erase( 0, _P );
	else if ( 0 < _N && _N == _X.size() && _Refcnt( _X.c_str() ) < _FROZEN - 1
		&& allocator == _X.allocator )
	{
		_Tidy( true );
		_Ptr = (wchar_t*)_X.c_str();
		_Len = _X.size();
		_Res = _X.capacity();
		++_Refcnt( _Ptr );
	}
	else if ( _Grow( _N, true ) )
	{
		char_traits<wchar_t>::copy( _Ptr, &_X.c_str()[_P], _N );
		_Eos( _N );
	}
	return ( *this );
}
template<> inline wstring::basic_string( const wstring& _X ) : allocator( _X.allocator )
{
	_Tidy(), assign( _X );
}
}

// HYPOTHESIS: the value 0x006dbcb0 destroys, as the two wide strings it holds.
struct fn_006de100_pair
{
	fn_006de100_pair( const fn_006de100_pair& other ) :
		first( other.first, 0, (std::wstring::size_type)-1, (const std::allocator<wchar_t>&)other.first ), second( other.second )
	{
	}

	std::wstring first;
	std::wstring second;
};

namespace std {	// the library's _Construct( pointer, value ), which 0x006dd980 calls
// FUNCTION: STARFLEETOP 0x006de100
template<> void _Construct( fn_006dbcb0_Value* _P, const fn_006dbcb0_Value& _V )
{
	new ((void*)_P) fn_006de100_pair( (const fn_006de100_pair&)_V );
} }

// The counted pointer whose constructor 0x006dc760 is defined in unsorted/fn_006DC000.cpp.
// MATCH-ONLY: a specialization that only declares, so that this unit emits no copy of that
// constructor; throw(), because the original has no cleanup around the call.
class fn_006dc760_Value;
namespace WONAPI
{
template< class T > class SmartPtr;
template<> class SmartPtr< fn_006dc760_Value >
{
public:
	SmartPtr( fn_006dc760_Value* value ) throw();

private:
	fn_006dc760_Value* m_value;
};
}

// HYPOTHESIS: the list's element, a counted pointer whose copy takes its own reference.
struct fn_006de240_elem
{
	fn_006de240_elem( const fn_006de240_elem& other ) throw() : mPtr( *(fn_006dc760_Value* const*)&other ) {}

	WONAPI::SmartPtr< fn_006dc760_Value > mPtr;
};

// The list's insert of one element (<list>).
// MATCH-ONLY: _Buynode spelled out, as at 0x006dcd00.
template<> inline std::list< fn_006de240_elem >::iterator std::list< fn_006de240_elem >::insert( iterator _P, const fn_006de240_elem& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Nodeptr _Parg = _Acc::_Prev( _S );
	_Nodeptr _N = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _N ) = _S;
	_Acc::_Prev( _N ) = _Parg != 0 ? _Parg : _N;
	_Acc::_Prev( _S ) = _N;
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// HYPOTHESIS: the value 0x006dbd80 destroys: a 20-byte key, four bytes and a list.
struct fn_006de240_mapped
{
	unsigned long field_0;
	std::list< fn_006de240_elem > mList;
};

struct fn_006de240_pair
{
	fn_006cf290_object first;
	fn_006de240_mapped second;
};

// HYPOTHESIS: the library's _Construct(pointer, value).
// FUNCTION: STARFLEETOP 0x006de240
void fn_006de240( fn_006dbd80_Value* _P, const fn_006dbd80_Value& _V )
{
	new ((void*)_P) fn_006de240_pair( (const fn_006de240_pair&)_V );
}

// HYPOTHESIS: a deleting destructor written out, as its callers name it.
// FUNCTION: STARFLEETOP 0x006de330
void* fn_006de330_type::fn_006de330(unsigned int flags)
{
	((fn_006dbcb0_Value*)this)->fn_006dbcb0();
	if (flags & 1)
		operator delete(this);
	return this;
}

// HYPOTHESIS: a deleting destructor written out, as its callers name it.
// FUNCTION: STARFLEETOP 0x006de350
void* fn_006de350_type::fn_006de350(unsigned int flags)
{
	((fn_006d6200_Value*)this)->fn_006d6200();
	if (flags & 1)
		operator delete(this);
	return this;
}

// The library's _Construct at 0x006e0250.
// MATCH-ONLY: declared as a specialization, so that this unit calls it and emits no copy.

namespace std { template<> void _Construct( fn_006cf290_object* _P, const fn_006cf290_object& _V ); }

// The list's insert of one element (<list>).
// MATCH-ONLY: _Buynode spelled out, as at 0x006dcd00, and _Construct called by that name.
template<> inline std::list< fn_006cf290_object >::iterator std::list< fn_006cf290_object >::insert( iterator _P, const fn_006cf290_object& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Nodeptr _Parg = _Acc::_Prev( _S );
	_Nodeptr _N = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _N ) = _S;
	_Acc::_Prev( _N ) = _Parg != 0 ? _Parg : _N;
	_Acc::_Prev( _S ) = _N;
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	std::_Construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006df940_tree.h"













































// The list, with the library's insert as 0x006de710 expands it.
class fn_006de710_list : public std::list< fn_006cf290_object >
{
public:
	// MATCH-ONLY: the insert above at the end of the list, with _Construct expanded as well.
	iterator append( const fn_006cf290_object& _X )
	{
		_Nodeptr _S = _Head;
		_Nodeptr _Parg = _Acc::_Prev( _S );
		_Nodeptr _N = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
		_Acc::_Next( _N ) = _S;
		_Acc::_Prev( _N ) = _Parg != 0 ? _Parg : _N;
		_Acc::_Prev( _S ) = _N;
		_S = _Acc::_Prev( _S );
		_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
		new( (void*)&_Acc::_Value( _S ) ) fn_006cf290_object( _X );
		++_Size;
		return ( iterator( _S ) );
	}
};

// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006de3a0_owner.h"











extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global that is not identified; its destructor is the empty
// one at 0x004bd431. Defining such a global puts an empty initializer piece, which has no address
// here, before the registration in the stack, so the registration is written out.
// FUNCTION: STARFLEETOP 0x006de390
void fn_006de390()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x006de3a0
bool fn_006de3a0_owner::fn_006de3a0( const fn_006cf290_object& address )
{
	if ( ( (fn_006cf770_owner*)&address )->fn_006cf770() )
	{
		fn_006e0530_lock lock( &m_0c );
		fn_006df940_tree::_Pairib result = m_24.fn_006df940( fn_006df940_tree::value_type( address, m_38.end() ) );
		if ( result.second )
		{
			result.first->second = m_38.insert( m_38.end(), address );
			return true;
		}
	}
	return false;
}

#include <algorithm>
#include <stdlib.h>
#include <time.h>
#include <vector>
#include "unsorted/fn_005d6b60_tree.h"
#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_006dfc10_vector.h"

// MATCH-ONLY: the library functions 0x006de4b0 calls, by the names the symbol table has for the
// copies the original shares; declared as specializations, so that this unit emits none of them.
class tCoopThread; namespace CryptoPP { struct EC2NPoint; }
namespace std { template<> class vector< CryptoPP::EC2NPoint > { public: unsigned int size() const; }; }	// 0x0067c710
typedef std::vector< tCoopThread* > fn_006de4b0_pointers;
struct fn_006de4b0_address : public fn_006cf290_object {};	// MATCH-ONLY: the element by a second name, for the members that are expanded
typedef std::vector< fn_006de4b0_address > fn_006de4b0_vector;
typedef std::vector< CryptoPP::EC2NPoint > fn_006de4b0_points;
// The class of addresses declares its insert only: the library's would emit a copy here.
namespace std { template<> class vector< fn_006cf290_object > { public: fn_006cf290_object* insert( fn_006cf290_object* _P, const fn_006cf290_object& _X ); }; }	// 0x006dfc40
typedef std::vector< fn_006cf290_object > fn_006dfc40_vector;
template<> void fn_006de4b0_pointers::_Destroy( iterator _F, iterator _L );	// 0x006dfe40
namespace std { template<> void _Random_shuffle( fn_006cf290_object* _F, fn_006cf290_object* _L, int* ); }	// 0x006e0290

// MATCH-ONLY: the list's erase and assignment on classes of their own: VC6 emits its own copies of these
// two whether or not a specialization is declared.
class fn_00450bff_list
{
public:
	std::list< int >::iterator fn_00450bff( std::list< int >::iterator _F, std::list< int >::iterator _L );
};
class fn_006de4b0_addresses
{
public:
	fn_006de4b0_addresses& fn_006df850( const fn_006de4b0_addresses& _X );
};

struct fn_006de4b0_destroy : public fn_006de4b0_pointers
{
	void destroyRange( void* _F, void* _L ) { _Destroy( (iterator)_F, (iterator)_L ); }
};

// MATCH-ONLY: the members of the vector of addresses that forward to those copies.
template<> __forceinline void fn_006de4b0_vector::_Destroy( iterator _F, iterator _L )
{
	( (fn_006de4b0_destroy*)this )->destroyRange( _F, _L );
}
template<> __forceinline fn_006de4b0_vector::size_type fn_006de4b0_vector::size() const
{
	return ( (const fn_006de4b0_points*)this )->size();
}
template<> __forceinline fn_006de4b0_vector::size_type fn_006de4b0_vector::capacity() const
{
	return ( (fn_006dfc10_vector*)this )->fn_006dfc10();
}
template<> __forceinline void fn_006de4b0_vector::push_back( const fn_006de4b0_address& _X )
{
	( (fn_006dfc40_vector*)this )->insert( end(), _X );
}
template<> __forceinline void fn_006de4b0_vector::reserve( size_type _N )
{
	if ( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void*)0 );
		( (fn_006dfc10_vector*)this )->fn_006dfe50( (const fn_006dfc10_elem*)_First, (const fn_006dfc10_elem*)_Last, (fn_006dfc10_elem*)_S );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
}





int* __stdcall fn_005d6b3c( int* a, int* b );

// MATCH-ONLY: the library's clear and insert (<list>), with the shared copies by their names.
class fn_006de4b0_list : public std::list< fn_006cf290_object >
{
public:
	void clearAll()
	{
		std::list< int >* shared = (std::list< int >*)this;
		( (fn_00450bff_list*)this )->fn_00450bff( shared->begin(), shared->end() );
	}
	iterator insertAt( iterator _P, const fn_006cf290_object& _X )
	{
		// The list's _Buynode is a member, so ecx holds the list; its claimed copy is a plain function.
		union
		{
			int* ( __stdcall *plain )( int*, int* );
			_Nodeptr ( fn_006de4b0_list::*member )( _Nodeptr, _Nodeptr );
		} buynode;
		buynode.plain = fn_005d6b3c;
		_Nodeptr _S = _P._Mynode();
		_Acc::_Prev( _S ) = ( this->*buynode.member )( _S, _Acc::_Prev( _S ) );
		_S = _Acc::_Prev( _S );
		_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
		std::_Construct( &_Acc::_Value( _S ), _X );
		++_Size;
		return ( iterator( _S ) );
	}
};

// MATCH-ONLY: the library's clear, insert and operator[] (<map>), with the shared copies by their
// names.
class fn_006de4b0_map : public fn_006df940_tree
{
public:
	// The shared begin() through a pointer to the member, or VC6 expands it.
	void clearAll()
	{
		typedef fn_006dc5c0_tree::iterator ( fn_006dc5c0_tree::*iBegin )();
		iBegin begin = &fn_006dc5c0_tree::begin;
		( (fn_005d6b60_tree*)this )->fn_005d6b60(
			*(fn_005d6b60_tree::iterator*)&( ( (fn_006dc5c0_tree*)this )->*begin )(),
			fn_005d6b60_tree::iterator( (fn_005d6b60_node*)_Head ) );
	}
	fn_006724f0_pair insertValue( const value_type& _X )
	{
		_Pairib _Ans = fn_006df940( _X );
		return ( fn_006724f0_pair( *(fn_006dc5c0_tree::iterator*)&_Ans.first, _Ans.second ) );
	}
	std::list< fn_006cf290_object >::iterator& operator[]( const fn_006cf290_object& _Kv )
	{
		fn_006dc5c0_tree::iterator _P = insertValue( value_type( _Kv, std::list< fn_006cf290_object >::iterator() ) ).first;
		return ( ( *(iterator*)&_P )->second );
	}
};

// Copies the addresses out, after shuffling them when that is still to be done.
// FUNCTION: STARFLEETOP 0x006de4b0
void fn_006de3a0_owner::fn_006de4b0( std::list< fn_006cf290_object >& addresses )
{
	fn_006e0530_lock lock( &m_0c );
	if ( m_08 )
	{
		fn_006de4b0_vector shuffled;
		shuffled.reserve( m_38.size() );
		for ( std::list< fn_006cf290_object >::iterator it = m_38.begin(); it != m_38.end(); ++it )
			shuffled.push_back( (const fn_006de4b0_address&)*it );
		srand( time( 0 ) );
		std::random_shuffle( (fn_006cf290_object*)shuffled.begin(), (fn_006cf290_object*)shuffled.end() );
		( (fn_006de4b0_map&)m_24 ).clearAll();
		( (fn_006de4b0_list&)m_38 ).clearAll();
		for ( fn_006de4b0_vector::iterator next = shuffled.begin(); next != shuffled.end(); ++next )
			( (fn_006de4b0_map&)m_24 )[ *next ] = ( (fn_006de4b0_list&)m_38 ).insertAt( m_38.end(), *next );
		m_08 = false;
	}
	( (fn_006de4b0_addresses&)addresses ).fn_006df850( (const fn_006de4b0_addresses&)m_38 );
}

// FUNCTION: STARFLEETOP 0x006de710
void fn_006de3a0_owner::fn_006de710( const fn_006cf290_object& address )
{
	fn_006e0530_lock lock( &m_0c );
	fn_006df940_tree::place where = m_24.fn_006dfb90( address );
	if ( where._Ptr == m_24._Head )
		return;
	m_38.erase( where->second );
	where->second = ( (fn_006de710_list&)m_38 ).append( where->first );
}

#include "unsorted/WONAPI__ServerOp.h"

// FUNCTION: STARFLEETOP 0x006de820
WONAPI::ServerOp::ServerOp() :
	field_90( 60000 ),
	field_94( 60000 ),
	field_98( 60000 )
{
}

// HYPOTHESIS: a slot of this class's vftable that refuses; the parameters' types are not known.
// FUNCTION: STARFLEETOP 0x006de8e0
bool WONAPI::AsyncOpWithTracker::fn_006de8e0( long a1, long a2 )
{
	return false;
}

// The implicit deleting destructor, emitted with the vftable that the constructor stores.
// FUNCTION: STARFLEETOP 0x006de8f0 ??_GServerOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006de910
void fn_006de910_owner::fn_006de910(int a1, int a2, int a3)
{
	m_90 = a1;
	m_94 = a2;
	m_98 = a3;
}

// HYPOTHESIS: same class as 0x006de910, which writes these two members.
// FUNCTION: STARFLEETOP 0x006de940
unsigned int fn_006de910_owner::fn_006de940()
{
	unsigned int limit = m_90;
	if (m_2c != 1 && ((fn_006e0520_owner*)this)->fn_006e0920() < limit)
		return ((fn_006e0520_owner*)this)->fn_006e0920();
	return limit;
}

// FUNCTION: STARFLEETOP 0x006de970
unsigned int fn_006de910_owner::fn_006de970()
{
	unsigned int limit = m_94;
	if (m_2c != 1 && ((fn_006e0520_owner*)this)->fn_006e0920() < limit)
		return ((fn_006e0520_owner*)this)->fn_006e0920();
	return limit;
}

// HYPOTHESIS: same class as 0x006de910, which writes the member read here
// FUNCTION: STARFLEETOP 0x006de9a0
unsigned int fn_006de910_owner::fn_006de9a0()
{
	unsigned int limit = m_98;
	if (m_2c != 1 && ((fn_006e0520_owner*)this)->fn_006e0920() < limit)
		return ((fn_006e0520_owner*)this)->fn_006e0920();
	return limit;
}

// FUNCTION: STARFLEETOP 0x006de9d0
void fn_006de910_owner::fn_006de9d0(fn_006de910_owner* other)
{
	fn_006de910(other->m_90, other->m_94, other->m_98);
}

// FUNCTION: STARFLEETOP 0x006dea00
void fn_006de910_owner::fn_006dea00()
{
	m_8c = 4;
	m_88 = 0;
	m_90 = 20000;
	m_94 = 20000;
	m_98 = 20000;
	m_cc = 0x186a4;
	m_c8 = false;
}

#define WONAPI_SERVERREQUESTOP_MEMBERS
#include "unsorted/WONAPI__ServerRequestOp.h"

// HYPOTHESIS: fn_006de910_owner and fn_006deaf0_object are this class and its argument's; the casts
// call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006dea40
WONAPI::ServerRequestOp::ServerRequestOp( fn_0046de63_Object* param_1 )
{	WONAPI_STORE_SERVERREQUESTOP_VFTABLE	// MATCH-ONLY: see WONAPI__ServerRequestOp.h
	reinterpret_cast< fn_006de910_owner* >( this )->fn_006dea00();
	reinterpret_cast< fn_006de910_owner* >( this )->fn_006deaf0( reinterpret_cast< fn_006deaf0_object* >( param_1 ) );
}

// FUNCTION: STARFLEETOP 0x006deaf0
void fn_006de910_owner::fn_006deaf0(fn_006deaf0_object* object)
{
	m_d0 = object;
}

// FUNCTION: STARFLEETOP 0x006deb50
void fn_006de910_owner::fn_006deb50(int a1)
{
	((fn_006e0520_owner*)this)->fn_006e0530(a1);
	if (m_88 == 1)
		m_84->fn_006d5300(m_b4, m_ac.mPtr);
	m_ac = 0;
}

// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006deec0_owner.h"
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/WONAPI__CryptTransform.h"

// FUNCTION: STARFLEETOP 0x006debc0
bool fn_006de910_owner::fn_006debc0()
{
	if (m_ac.get()) {
		m_80->fn_006cdd40(new WONAPI::CryptTransform(reinterpret_cast<fn_0046de63_Object*>(m_ac.get())));
		m_b0 = true;
	}
	if (m_2c == 1) {
		WONAPI::ConnectOp* op = new WONAPI::ConnectOp(*(const fn_006cf290_object*)m_b4, 0);
		((fn_006deec0_owner*)this)->fn_006deec0(reinterpret_cast<int>(op), fn_006de940());
		fn_006df3b0();
		return true;
	}
	fn_006d0110_owner* target = m_80;
	bool connected = target->fn_006ceb80(*(const fn_006cf290_object*)m_b4, fn_006de940()) == 0;
	return connected;
}

#include "unsorted/WONAPI__PeerAuthOp.h"
#include "unsorted/fn_006cefc0_ref.h"
#include "unsorted/tObject_006e3000_shared.h"

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the first
// two releases in 0x006ded20 stay calls and the last two are expanded, as in the original; what used
// that budget is not recovered.
inline int fn_006ded20_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// MATCH-ONLY: never called. The listing names this file again only before a function without unwind
// data, and without that record the verifier does not find 0x006ded20 after the functions
// CryptTransform.h leaves here.
void fn_006ded20_listing()
{
}

// MATCH-ONLY: through inline functions 0x006ded20 loads these two pointers before the other arguments,
// and the operation's result into eax.
inline fn_006d5300_store* fn_006ded20_store( fn_006d5300_store* store ) { return store; }
inline fn_006d0110_owner* fn_006ded20_socket( fn_006d0110_owner* socket ) { return socket; }
inline int fn_006ded20_result( int result ) { return result; }

// Opens a session with the peer and keeps what the operation got from it.
// HYPOTHESIS: not exact by one instruction: in the last release the original pushes the constant 1,
// where VC6 here pushes ebp, which still holds a 1.
// FUNCTION: STARFLEETOP 0x006ded20
bool fn_006de910_owner::fn_006ded20()
{
	WONAPI::SmartPtr< WONAPI::PeerAuthOp > op( new WONAPI::PeerAuthOp( *(const fn_006cf290_object*)m_b4, fn_006ded20_store( m_84 ), m_88, fn_006ded20_socket( m_80 ), m_c8 ) );
	((fn_006de910_owner*)op.get())->fn_006de9d0(this);
	if (m_2c == 1) {
		((fn_006deec0_owner*)this)->fn_006e13f0(reinterpret_cast<int>(op.get()), 2);
		((tObject_006e3000_shared*)op.get())->fn_006e08f0(-1);
		return true;
	}
	if ((unsigned char)((fn_006e0520_owner*)op.get())->fn_006e0900(((fn_006e0520_owner*)this)->fn_006e0920())) {
		reinterpret_cast<fn_006cefc0_ref&>(m_ac) = op.get()->field_2230;
		fn_006ded20_budget((const int*)this); fn_006ded20_budget((const int*)this); fn_006ded20_budget((const int*)this);
		fn_006ded20_budget((const int*)this); fn_006ded20_budget((const int*)this); fn_006ded20_budget((const int*)this);
		fn_006ded20_budget((const int*)this); fn_006ded20_budget((const int*)this); fn_006ded20_budget((const int*)this);
		fn_006ded20_budget((const int*)this); fn_006ded20_budget((const int*)this);
		return true;
	}
	if (op.get()->field_30 == 0x186d0) {
		m_cc = fn_006ded20_result( op.get()->field_b0 );
		((fn_006e0520_owner*)this)->fn_006e0530(0x186d8);
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x006deec0
void fn_006deec0_owner::fn_006deec0(int a1, int a2)
{
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110(fn_006e13f0(a1, 1), a2);
}

// Goes on with the request when one of the operations it started has ended: 1 is a message received,
// 2 a session opened with the peer.
// HYPOTHESIS: fn_006de910_owner, fn_006deec0_owner and fn_006e0520_owner are this class; the casts
// call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006deef0
bool WONAPI::ServerRequestOp::fn_006deef0( WONAPI::AsyncOp* op, int kind )
{
	long error = op->field_30;
	if ( error == 0x186a2 )
	{
		reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0520();
		return true;
	}
	if ( error != 0 )
	{
		if ( kind == 2 && error == 0x186d0 )
		{
			field_cc = static_cast< WONAPI::PeerAuthOp* >( op )->field_b0;
			reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 0x186d8 );
			return true;
		}
		reinterpret_cast< fn_006de910_owner* >( this )->fn_006df130();
		return true;
	}
	switch ( kind )
	{
	case 2:
		reinterpret_cast< fn_006cefc0_ref& >( field_ac ) = static_cast< WONAPI::PeerAuthOp* >( op )->field_2230;
		reinterpret_cast< fn_006de910_owner* >( this )->fn_006df3b0();
		break;
	case 1:
		{
			WONAPI::RecvMsgOp* receive = dynamic_cast< WONAPI::RecvMsgOp* >( op );
			if ( receive )
			{
				reinterpret_cast< fn_006cefc0_ref& >( field_d8 ) = receive->fn_005d86d8().get();
				if ( reinterpret_cast< fn_006de910_owner* >( this )->fn_006df560() )
					reinterpret_cast< fn_006de910_owner* >( this )->fn_006df130();
				else
				{
					try
					{
						int result = reinterpret_cast< fn_006de910_owner* >( this )->fn_vfunction5();
						if ( result == 0x186d4 )
							reinterpret_cast< fn_006de910_owner* >( this )->fn_006df130();
						else if ( result == 0x186d5 )
							reinterpret_cast< fn_006de910_owner* >( this )->fn_006df3b0();
						else if ( result == 0x186d6 )
							reinterpret_cast< fn_006deec0_owner* >( this )->fn_006deec0( reinterpret_cast< int >( new WONAPI::RecvMsgOp( 0, 0 ) ), reinterpret_cast< fn_006de910_owner* >( this )->fn_006de9a0() );
						else
							reinterpret_cast< fn_006de910_owner* >( this )->fn_006deb50( result );
					}
					catch ( ... )
					{
						reinterpret_cast< fn_006de910_owner* >( this )->fn_006df130();
					}
				}
			}
		}
		break;
	default:
		return false;
	}
	return true;
}
