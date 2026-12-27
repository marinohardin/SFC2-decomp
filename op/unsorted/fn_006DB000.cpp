// Unit:      unsorted/fn_006DB000.cpp
// Functions: 0x006db040 to 0x006dbff0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006db000_string.h"






















































































































































#include <list>
#include <set>

#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/tElement_006d56b0.h"
#include "unsorted/tElement_006dbc40.h"

#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006d0110_owner.h"
#include "unsorted/fn_006de910_owner.h"
#include "unsorted/fn_006deec0_owner.h"

// MATCH-ONLY: 0x006db110, 0x006db1f0 and 0x006db260 expand the release that is 0x0046de63 elsewhere.
inline void fn_0046de63_Object::fn_0046de63()
{
	if( ::InterlockedDecrement( &fRefCount ) <= 0 )
		delete this;
}

// Name and base from the exe's RTTI. The class declares no destructor.
// HYPOTHESIS: what the smart pointer points at.
namespace WONAPI { class LightGetCertOp : public WONAPI::AsyncOp
	{
	public:
		LightGetCertOp() {}

	private:
		SmartPtr< fn_0046de63_Object > field_3c;
	};
}

// HYPOTHESIS: the object at +0x84, which starts an operation as fn_006d0110_owner does.
class fn_006d5090_owner
{
public:
	void fn_006d5090( int a1, int a2 );
};

// HYPOTHESIS: the object at +0xb4; its member tests a time in seconds.
class fn_006d7360_owner
{
public:
	bool fn_006d7360( int seconds );
};

// HYPOTHESIS: the object at +0xb8; its member returns a counted object.
class fn_006da560_owner
{
public:
	WONAPI::SmartPtr< fn_0046de63_Object > fn_006da560( fn_006d7360_owner* a1, int a2, bool a3 );
};

// HYPOTHESIS: the class (its neighbours are WONAPI::PeerAuthOp's) and the members' meaning; only
// the offsets are recovered.
class fn_006db040_owner : public fn_006deec0_owner
{
public:
	void fn_006daf10( fn_0046de63_Object* a1 );
	void fn_006db040();
	void fn_006db110();
	void fn_006db260();

	fn_006d5090_owner*	m_84;
	int	m_88;
	bool	m_8c;
	char	pad8d[0x9c - 0x8d];
	fn_006cf290_object	m_9c;
	int	m_b0;
	fn_006d7360_owner*	m_b4;
	fn_006da560_owner	m_b8;
};

// HYPOTHESIS: one swap is left: the original pushes the size for operator new before it copies
// this to ebx, this build after.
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

// Names of the two classes from the exe's RTTI. HYPOTHESIS: their slots and the member's type.
namespace WONAPI { class MsgTransform
	{
	public:
		virtual ~MsgTransform() {}
	};
}

namespace WONAPI { class CryptTransform : public WONAPI::MsgTransform
	{
	public:
		CryptTransform( fn_0046de63_Object* crypt ) : m_crypt( crypt ) {}

	private:
		SmartPtr< fn_0046de63_Object > m_crypt;
	};
}

// HYPOTHESIS: the class; only the offsets and the calls on this are recovered.
class fn_006db870_owner
{
public:
	void fn_006db870();

	char	pad00[0x80];
	fn_006d0110_owner*	m_80;
	char	pad84[0x88 - 0x84];
	int	m_88;
	char	pad8c[0x2230 - 0x8c];
	WONAPI::SmartPtr< fn_0046de63_Object >	m_2230;
};

// FUNCTION: STARFLEETOP 0x006db870
void fn_006db870_owner::fn_006db870()
{
	if( m_88 == 1 || m_88 == 2 )
		m_80->fn_006cdd40( new WONAPI::CryptTransform( m_2230.get() ) );
	reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 0 );
}

// The library's erase, with _Freeze, the traits' move, _Grow and _Tidy expanded.
// HYPOTHESIS: in the expanded _Grow the original reads the buffer pointer into eax and the count
// into cl, this build into ecx and al, as at 0x006dbcb0; it also sets ecx before it pushes the
// argument of 0x005da242, this build after. Other forms of _Grow and _Tidy, and 0x005da242's body
// ahead of this function, change nothing.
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

// The constructor of the set whose tree 0x006dc2f0 erases from.
// HYPOTHESIS: the element. One instruction is scheduled differently: the original pushes edi after
// it has read the allocator's byte, this build before.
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

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does. Only the element's destructor (0x006d6200) is known.
class tElement_006d6200
{
public:
	~tElement_006d6200();
};

class tObject_006dbc70
{
public:
	std::list<tElement_006d6200>::iterator fn_006dbc70( std::list<tElement_006d6200>::iterator where );

	std::list<tElement_006d6200> mList;
};

// FUNCTION: STARFLEETOP 0x006dbc70
std::list<tElement_006d6200>::iterator tObject_006dbc70::fn_006dbc70( std::list<tElement_006d6200>::iterator where )
{
	mList.erase( where++ );
	return where;
}

// HYPOTHESIS: the value holds two wide strings and nothing else. One register differs: the original
// reads each string's buffer pointer into eax and its count into cl, this build into ecx and al.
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
// HYPOTHESIS: ecx and edx are swapped where the source's buffer is taken, which makes this build's
// expanded _Tidy two bytes longer; and the argument of 0x005da242 is pushed as at 0x006db9e0.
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
