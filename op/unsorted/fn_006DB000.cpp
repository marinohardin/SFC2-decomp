// Unit:      unsorted/fn_006DB000.cpp
// Functions: 0x006db040 to 0x006dbff0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_VFTABLES_BY_ADDRESS	// MATCH-ONLY: see WONAPI__SocketOp.h
#define FN_0046DE63_EXPANDED_6	// MATCH-ONLY: 0x006db110, 0x006db1f0 and 0x006db260 expand the release, 0x006db340 also calls it
#include "unsorted/fn_006db000_string.h"





















































































































































#include <list>
#include <set>
#include "unsorted/fn_006dbb20_vector.h"

#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/tElement_006d56b0.h"
#include "unsorted/tElement_006dbc40.h"

#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006d0110_owner.h"
#include "unsorted/fn_006de910_owner.h"
#include "unsorted/fn_006deec0_owner.h"

#include "unsorted/WONAPI__LightGetCertOp.h"
// The class is in the header above; empty lines keep the line numbers.










#include "unsorted/fn_006db040_owner.h"
// The classes are in the header above; empty lines keep the line numbers.


































// FUNCTION: STARFLEETOP 0x006db040
void fn_006db040_owner::fn_006db040()
{
	WONAPI::ConnectOp* op = new WONAPI::ConnectOp( m_9c, 0 );
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110( fn_006e13f0( reinterpret_cast< int >( op ), 1 ),
		reinterpret_cast< fn_006de910_owner* >( this )->fn_006de940() );
}

// FUNCTION: STARFLEETOP 0x006db110
void fn_006db040_owner::fn_006db110()
{
	m_b0 = 100000;
	WONAPI::SmartPtr< WONAPI::LightGetCertOp > op( new WONAPI::LightGetCertOp );
	fn_006e13f0( reinterpret_cast< int >( op.get() ), 2 );
	m_84->fn_006d5090( reinterpret_cast< int >( op.get() ), -1 );
}

// FUNCTION: STARFLEETOP 0x006db1d0 ??_GLightGetCertOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006db1f0 ??1LightGetCertOp@WONAPI@@UAE@XZ

// FUNCTION: STARFLEETOP 0x006db260
void fn_006db040_owner::fn_006db260()
{
	m_b0 = 100004;
	if( m_88 )
	{
		if( m_b4->fn_006d7360( 120 ) )
			fn_006db110();
		if( m_b4->fn_006d7360( 30 ) )
			return;
	}
	fn_006db040();
	if( m_88 )
	{
		fn_006d7360_owner* session = m_b4;
		fn_006daf10( m_b8.fn_006da560( session, m_88, m_8c ).get() );
	}
}

#define WONAPI_PEERAUTHOP_MEMBERS
#include "unsorted/WONAPI__PeerAuthOp.h"
#include "unsorted/fn_006cdd30_owner.h"
#include "unsorted/fn_006ceb80_owner.h"
#include "unsorted/fn_006d6780_owner.h"
#include "unsorted/fn_006db870_owner.h"
#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/tObject_006e3240.h"

// MATCH-ONLY: the pointer's destructor over the release that has an address of its own (0x0046de63):
// 0x006db340 calls it in two places and expands it in the third.
template<> inline fn_006d4b60_ref< fn_0046de63_Object >::~fn_006d4b60_ref()
{
	if( m_00 )
		m_00->fn_0046de63();
}

// HYPOTHESIS: a received block's data and length, or nothing where there is no block.
inline const void* fn_006db340_data( const tRef_006e15b0& block )
{
	return block.get() ? block.get()->m08 : 0;
}

inline unsigned long fn_006db340_size( const tRef_006e15b0& block )
{
	return block.get() ? block.get()->m0c : 0;
}

// MATCH-ONLY: nothing, for 0x006db340, as in 0x006da080. VC6 shares its limit on inlining among the
// calls still to come; these make it call the release where the first answer's error ends the function,
// and expand it in the later places, as the original does.
inline void fn_006db340_nothing()
{
}

// Opens the session and waits for each step: connects, sends the first message, takes the answer and
// sends the last message. When the other side refuses the certificates it gets new ones and starts
// again, once.
// HYPOTHESIS: the classes in the casts are this one, its base, its socket and its store under other
// names; the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006db340
void WONAPI::PeerAuthOp::fn_006db340()
{
	fn_006e0520_owner* self = reinterpret_cast< fn_006e0520_owner* >( this );
	fn_006de910_owner* times = reinterpret_cast< fn_006de910_owner* >( this );

	field_8c = reinterpret_cast< fn_006cdd30_owner* >( field_80.get() )->fn_006cdd30();
	if( field_88 != 0 )
		reinterpret_cast< fn_006e7f40_ref& >( field_b4 ).fn_006e7f40( reinterpret_cast< fn_006e0520_owner* >(
			reinterpret_cast< fn_006d6780_owner* >( field_84.get() )->fn_006d6780().get() ) );
	if( self->m2c == 1 )
	{
		reinterpret_cast< fn_006db040_owner* >( this )->fn_006db260();
		return;
	}
	if( field_88 != 0 && field_b4->fn_006d7360( 30 ) )
	{
		field_b0 = reinterpret_cast< fn_006d4b60_owner* >( field_84.get() )->fn_006d5240( self->fn_006e0920() );
		if( field_b0 != 0 )
		{
			self->fn_006e0530( 100048 );
			return;
		}
		reinterpret_cast< fn_006e7f40_ref& >( field_b4 ).fn_006e7f40( reinterpret_cast< fn_006e0520_owner* >(
			reinterpret_cast< fn_006d6780_owner* >( field_84.get() )->fn_006d6780().get() ) );
	}
	for( int tries = 0; tries < 2; tries++ )
	{
		if( self->fn_006dae50( reinterpret_cast< fn_006ceb80_owner* >( field_80.get() )->fn_006ceb80(
			field_9c, times->fn_006de940() ) ) )
			return;
		if( field_88 == 0 )
		{
			self->fn_006e0530( 0 );
			return;
		}
		tRef_006e15b0 message = field_b8.fn_006da560( field_b4.operator->(), field_88, field_8c );
		if( self->fn_006dae50( reinterpret_cast< fn_006ceb80_owner* >( field_80.get() )->fn_006cedb0(
			reinterpret_cast< fn_0046de63_object* >( message.get() ), times->fn_006de970() ) ) )
			return;
		tRef_006e15b0 received;
		if( self->fn_006dae50( reinterpret_cast< fn_006ceb80_owner* >( field_80.get() )->fn_006cee90(
			reinterpret_cast< fn_006cee90_ref& >( received ), times->fn_006de9a0() ) ) )
			return;
		int result = field_b8.fn_006da6f0( fn_006db340_data( received ), fn_006db340_size( received ), message );
		if( tries != 0 || ( result != -4 && result != -19 ) )
		{
			if( self->fn_006dae50( result ) )
				return;
			if( self->fn_006dae50( reinterpret_cast< fn_006ceb80_owner* >( field_80.get() )->fn_006cedb0(
				reinterpret_cast< fn_0046de63_object* >( message.get() ), times->fn_006de970() ) ) )
				return;
			if( self->fn_006dae50( reinterpret_cast< fn_006ceb80_owner* >( field_80.get() )->fn_006cee90(
				reinterpret_cast< fn_006cee90_ref& >( received ), times->fn_006de9a0() ) ) )
				return;
			if( self->fn_006dae50( field_b8.fn_006da6f0( fn_006db340_data( received ), fn_006db340_size( received ), message ) ) )
				return;
			reinterpret_cast< fn_006db870_owner* >( this )->fn_006db870();
			return;
		}
		field_b8.fn_006d9b10();
		field_b0 = reinterpret_cast< fn_006d4b60_owner* >( field_84.get() )->fn_006d5240( self->fn_006e0920() );
		if( field_b0 != 0 )
		{
			self->fn_006e0530( 100048 );
			return;
		}
		reinterpret_cast< fn_006e7f40_ref& >( field_b4 ).fn_006e7f40( reinterpret_cast< fn_006e0520_owner* >(
			reinterpret_cast< fn_006d6780_owner* >( field_84.get() )->fn_006d6780().get() ) );
		fn_006db340_nothing();
		fn_006db340_nothing();
		fn_006db340_nothing();
		fn_006db340_nothing();
		fn_006db340_nothing();
		fn_006db340_nothing();
	}
}

// The two classes are in this header; empty lines keep the line numbers.
#include "unsorted/WONAPI__CryptTransform.h"
#include "unsorted/fn_006d7a50_owner.h"















#include "unsorted/fn_006db870_owner.h"
// The class is in the header above; empty lines keep the line numbers.












// FUNCTION: STARFLEETOP 0x006db870
void fn_006db870_owner::fn_006db870()
{
	if( m_88 == 1 || m_88 == 2 )
		m_80->fn_006cdd40( new WONAPI::CryptTransform( m_2230.get() ) );
	reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 0 );
}

// The base's inline destructor, by the vftable it stores.
// FUNCTION: STARFLEETOP 0x006db900 ??_GMsgTransform@WONAPI@@UAEPAXI@Z

// HYPOTHESIS: the object the transform counts is the session of 0x006d7a50; the casts call it there.
// FUNCTION: STARFLEETOP 0x006db920
int WONAPI::CryptTransform::fn_006db920( tRef_006e15b0& message )
{
	return reinterpret_cast< fn_006d7a50_owner* >( m_crypt.get() )->fn_006d7c70( message );
}

// FUNCTION: STARFLEETOP 0x006db930
int WONAPI::CryptTransform::fn_006db930( tRef_006e15b0& message )
{
	return reinterpret_cast< fn_006d7a50_owner* >( m_crypt.get() )->fn_006d7a50( message );
}

// The transform's implicit destructors: the counted pointer's release, then the base.
// FUNCTION: STARFLEETOP 0x006db940 ??_GCryptTransform@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006db960 ??1CryptTransform@WONAPI@@UAE@XZ

// The library's erase, with _Freeze, the traits' move, _Grow and _Tidy expanded.
// FUNCTION: STARFLEETOP 0x006db9e0
std::basic_string<char, std::char_traits<char>, std::allocator<char> >& std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_006db9e0( size_type _P0, size_type _M )
{
	if ( _Len < _P0 )
		_Xran();
	if ( _Len - _P0 < _M )
		_M = _Len - _P0;
	if ( 0 < _M )
	{
		_Freeze();
		_Move( _Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M );
		size_type _N;
		if ( _GrowKeep( _N = _Len - _M ) )
			_Eos( _N );
	}
	return ( *this );
}

// HYPOTHESIS: what this counted pointer points at; only its count is used.
class fn_006dbaf0_Value;

// The counted pointer's copy constructor.
// FUNCTION: STARFLEETOP 0x006dbaf0
WONAPI::SmartPtr< fn_006dbaf0_Value >::SmartPtr( const WONAPI::SmartPtr< fn_006dbaf0_Value >& other )
{
	fn_006dbaf0_Value* value = other.m_value;
	m_value = value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0;
}

// MATCH-ONLY: exists only to make this unit emit the constructor above; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006dbaf0( const WONAPI::SmartPtr< fn_006dbaf0_Value >& other )
{
	new WONAPI::SmartPtr< fn_006dbaf0_Value >( other );
}
#pragma inline_depth()

// The library's vector constructor, the one body the linker shares between vectors.
// FUNCTION: STARFLEETOP 0x006dbb20
inline std::vector< unsigned short, std::allocator< unsigned short > >::vector( const std::allocator< unsigned short >& al )
	: m_allocator( al ), m_first( 0 ), m_last( 0 ), m_end( 0 )
{
}

// The constructor of the set whose tree 0x006dc2f0 erases from.
// HYPOTHESIS: the element.
// FUNCTION: STARFLEETOP 0x006dbb40
std::set< fn_006dbcb0_Value >::set( const std::less< fn_006dbcb0_Value >& pred,
	const std::allocator< fn_006dbcb0_Value >& al ) : _Tr( pred, false, al )
{
}

// MATCH-ONLY: exists only to make this unit emit the constructor above; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006dbb40( const std::less< fn_006dbcb0_Value >& less, const std::allocator< fn_006dbcb0_Value >& al )
{
	new std::set< fn_006dbcb0_Value >( less, al );
}
#pragma inline_depth()

// HYPOTHESIS: the element of a list whose nodes are 0x1b0 bytes; its class is not known.
struct fn_006dbbb0_Value
{
	char	field_0[0x1a8];
};

// FUNCTION: STARFLEETOP 0x006dbbb0
std::list< fn_006dbbb0_Value >::list( const std::allocator< fn_006dbbb0_Value >& al ) :
	allocator( al ), _Head( _Buynode() ), _Size( 0 )
{
}

// MATCH-ONLY: exists only to make this unit emit the constructor above; not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_006dbbb0( const std::allocator< fn_006dbbb0_Value >& al )
{
	new std::list< fn_006dbbb0_Value >( al );
}
#pragma inline_depth()

// HYPOTHESIS: an object holding one std::list, destroyed as 0x006e3640 is.
class tObject_006dbbe0
{
public:
	~tObject_006dbbe0();

	std::list<tElement_006d56b0> mList;
};

// FUNCTION: STARFLEETOP 0x006dbbe0
tObject_006dbbe0::~tObject_006dbbe0()
{
}

#include "unsorted/tObject_006dbc70.h"

// HYPOTHESIS: the element is a counted pointer to a fn_0046de63_Object.
// MATCH-ONLY: the list destructors below call this out of line.
#pragma auto_inline(off)
// FUNCTION: STARFLEETOP 0x006dbc40
tElement_006dbc40::~tElement_006dbc40()
{
	typedef WONAPI::SmartPtr< fn_0046de63_Object > fn_pointer;
	reinterpret_cast< fn_pointer* >( this )->~fn_pointer();
}
#pragma auto_inline(on)




// FUNCTION: STARFLEETOP 0x006dbc70
std::list<tElement_006d6200>::iterator tObject_006dbc70::fn_006dbc70( std::list<tElement_006d6200>::iterator where )
{
	mList.erase( where++ );
	return where;
}

// HYPOTHESIS: the value holds two wide strings and nothing else.
// FUNCTION: STARFLEETOP 0x006dbcb0
void fn_006dbcb0_Value::fn_006dbcb0()
{
	typedef std::wstring fn_string;
	reinterpret_cast< fn_string* >( field_0 + 0x10 )->~fn_string();
	reinterpret_cast< fn_string* >( field_0 )->~fn_string();
}

// HYPOTHESIS: an object with four bytes before its std::list, which alone needs destroying.
class tObject_006dbd20
{
public:
	~tObject_006dbd20();

	int field_0;
	std::list<tElement_006dbc40> mList;
};

// FUNCTION: STARFLEETOP 0x006dbd20
tObject_006dbd20::~tObject_006dbd20()
{
}

#include "unsorted/tObject_006dbd80.h"









// FUNCTION: STARFLEETOP 0x006dbd80
tObject_006dbd80::~tObject_006dbd80()
{
}

// The library's assign, with both erases and _Grow expanded.
// FUNCTION: STARFLEETOP 0x006dbde0
std::basic_string<char, std::char_traits<char>, std::allocator<char> >& std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_006dbde0( const basic_string& _X, size_type _P, size_type _M )
{
	if ( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if ( _M < _N )
		_N = _M;
	if ( this == &_X )
		_Erase( _P + _N, (size_type)-1, false ), _Erase( 0, _P, true );
	else if ( 0 < _N && _N == _X.size() && _Refcnt( _X.c_str() ) < _FROZEN - 1 && _Al == _X._Al )
	{
		_TidyBuilt();
		_Ptr = (char*)_X.c_str();
		_Len = _X.size();
		_Res = _X.capacity();
		++_Refcnt( _Ptr );
	}
	else if ( _GrowTrim( _N ) )
	{
		_CopyChars( _Ptr, &_X.c_str()[_P], _N );
		_Eos( _N );
	}
	return ( *this );
}

// The library's _Eos.
// FUNCTION: STARFLEETOP 0x006dbff0
void std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_006dbff0( size_type _N )
{
	_Eos( _N );
}

// MATCH-ONLY: makes VC6 emit the vector constructor, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_006dbb20( void* where, const std::allocator< unsigned short >& al ) { new( where ) std::vector< unsigned short, std::allocator< unsigned short > >( al ); }
#pragma inline_depth()
