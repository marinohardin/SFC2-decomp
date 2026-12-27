// Unit:      unsorted/fn_006DE000.cpp
// Functions: 0x006de0c0 to 0x006deef0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006de330_type.h"
#include "unsorted/fn_006de350_type.h"

// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006de910_owner.h"

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x006de100 calls these three, which other units define
#define XSTRING_OUT_OF_LINE_ERASE
#define XSTRING_OUT_OF_LINE_GROW
#include <list>
#include "Common/Database/Database.h"

#include "unsorted/fn_006cf290_object.h"
#include "unsorted/fn_006cf770_owner.h"
#include "unsorted/fn_006dbd80_Value.h"
#include "unsorted/fn_006e0530_lock.h"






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

// HYPOTHESIS: the library's _Construct(pointer, value). One instruction differs: after _Grow the
// original tests the source's buffer pointer with test edi, edi, this build with cmp edi, ebp, which
// holds 0. The pointer read by itself, _P and _M as parameters or variables, and the range check
// left out give the same.
// FUNCTION: STARFLEETOP 0x006de100
void fn_006de100( fn_006dbcb0_Value* _P, const fn_006dbcb0_Value& _V )
{
	new ((void*)_P) fn_006de100_pair( (const fn_006de100_pair&)_V );
}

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

// The library's _Construct at 0x006e0250, by the name the symbol evidence gives it.
// HYPOTHESIS: the original's element is another type; the list's nodes hold 20 bytes, tBlock 0x28.
typedef nDatabase::tStreamDatabaseStorage::tBlock fn_006e0250_block;
namespace std { template<> void _Construct( fn_006e0250_block* _P, const fn_006e0250_block& _V ); }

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
	std::_Construct( (fn_006e0250_block*)&_Acc::_Value( _S ), (const fn_006e0250_block&)_X );
	++_Size;
	return ( iterator( _S ) );
}

// HYPOTHESIS: the map from an address to its place in the list; 0x006df940 is its insert.
class fn_006df940_tree
{
public:
	struct value_type
	{
		value_type( const fn_006cf290_object& key, const std::list< fn_006cf290_object >::iterator& where ) :
			first( key ), second( where )
		{
		}

		fn_006cf290_object first;
		std::list< fn_006cf290_object >::iterator second;
	};
	struct node
	{
		node* _Left;
		node* _Parent;
		node* _Right;
		value_type _Value;
	};
	struct iterator
	{
		value_type* operator->() const { return &_Ptr->_Value; }

		node* _Ptr;
	};
	// HYPOTHESIS: the iterator as find returns it, through memory.
	struct place : public iterator
	{
		place( node* ptr ) { _Ptr = ptr; }
	};
	struct _Pairib
	{
		iterator first;
		bool second;
	};

	_Pairib fn_006df940( const value_type& value );
	// HYPOTHESIS: the library's find.
	place fn_006dfb90( const fn_006cf290_object& key );

	char	field_0[4];
	node*	_Head;
	char	field_8[0xc];
};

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

// HYPOTHESIS: a set of addresses that keeps the order they were added in; its class is not known.
class fn_006de3a0_owner
{
public:
	bool fn_006de3a0( const fn_006cf290_object& address );
	void fn_006de710( const fn_006cf290_object& address );

	char	pad00[0xc];
	CRITICAL_SECTION	m_0c;
	fn_006df940_tree	m_24;
	std::list< fn_006cf290_object >	m_38;
};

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

// FUNCTION: STARFLEETOP 0x006de910
void fn_006de910_owner::fn_006de910(int a1, int a2, int a3)
{
	m_90 = a1;
	m_94 = a2;
	m_98 = a3;
}

// HYPOTHESIS: same class as 0x006de910, which writes these two members. In these three the
// original jumps to 0x006e0920 for its second call; this build calls it and returns.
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

// FUNCTION: STARFLEETOP 0x006deaf0
void fn_006de910_owner::fn_006deaf0(fn_006deaf0_object* object)
{
	m_d0 = object;
}

// HYPOTHESIS: not exact in one place only: the original pushes a1 before it copies this to edi;
// VC6 here copies first. A cast, a local pointer to the base and an inline wrapper give the same.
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

// FUNCTION: STARFLEETOP 0x006deec0
void fn_006deec0_owner::fn_006deec0(int a1, int a2)
{
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110(fn_006e13f0(a1, 1), a2);
}
