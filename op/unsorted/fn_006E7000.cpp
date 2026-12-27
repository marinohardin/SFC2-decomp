// Unit:      unsorted/fn_006E7000.cpp
// Functions: 0x006e7160 to 0x006e7d90, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY	// MATCH-ONLY: the copy constructor is given its body below
#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: erase of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#include <map>
#include "unsorted/WONAPI__RecvCRMsgOp.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e5cf0_object.h"
#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/tObject_006e3000_shared.h"

// Queues a receive operation on the socket.
// HYPOTHESIS: not exact: the original pushes the size for new before it copies this to ebp, here
// the copy comes first; all else is equal. Tried without effect: an inline helper for the two
// calls, other types and orders of the locals.
// FUNCTION: STARFLEETOP 0x006e7160
void fn_006deec0_owner::fn_006e7160(int a1)
{
	WONAPI::RecvCRMsgOp* op = new WONAPI::RecvCRMsgOp( 0 );
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110(fn_006e13f0(reinterpret_cast< int >( op ), a1), -1);
}

// HYPOTHESIS: a download with the status of its reply at +0x110; the class is not known.
class fn_006e7ac0_object : public fn_006e5cf0_object
{
public:
	void fn_006e7220();
	void fn_006e7910();
	void fn_006e7ac0();
};

// MATCH-ONLY: the library header's npos, given its value before 0x006e77a0 uses it: the original has
// the constant -1 there, and VC6 otherwise reads npos from memory. selectany keeps it the shared
// copy the template would give.
template<> __declspec( selectany ) const std::string::size_type std::string::npos = -1;

// MATCH-ONLY: std::string's assign( string, pos, n ), claimed in unsorted/fn_00403000.cpp, called by address:
// 0x006e77a0 expands it, 0x006e7910 calls it, and this unit must emit no copy.
class fn_00403b49_string : public std::string
{
public:
	std::string& fn_00403b49( const std::string& _X, size_type _P, size_type _M );
};

// MATCH-ONLY: leaves no code. Its call below takes a share of VC6's inline budget, so that the
// string's _Eos stays a call, as in the original; what used that budget is not recovered.
inline int fn_006e77a0_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Takes over the result of another download.
// HYPOTHESIS: not exact: one jump differs. When _Grow gives false the original jumps to the reload of
// this into edi, here just past it; all else is equal. Tried without effect: assign for =, a
// reference parameter, inline accessors, other places and numbers of the budget call.
// FUNCTION: STARFLEETOP 0x006e77a0
void fn_006e5cf0_object::fn_006e77a0( fn_006e5cf0_object* other )
{
	m_ec = other->m_ec;
	m_f8 = other->m_f8;
	m_108 = other->m_108;
	m_10c.set( other->m_10c.mPtr );
	m110 = other->m110;
	m_114 = other->m_114;
	m_120 = other->m_120;
	fn_006e0530( other->m30 );
	fn_006e77a0_budget( &m_108 );
}

// MATCH-ONLY: the library's inline copy constructor, with the call of _Tidy( false ) that 0x006e7910
// keeps where the header's _Tidy() is expanded.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& _X )
	: allocator( _X.allocator )
{
	_Tidy( false ), static_cast< fn_00403b49_string* >( this )->fn_00403b49( _X, 0, npos );
}

// Name from the exe's RTTI.
// HYPOTHESIS: the base stands for the library's own; the parameters' names.
namespace WONAPI { class HTTPGetOp : public fn_006e5cf0_object
	{
	public:
		HTTPGetOp( const std::string& host, std::string path );	// 0x006e58a0
		virtual ~HTTPGetOp();	// 0x006e5a30

		// HYPOTHESIS: an inline setter: with a plain assignment 0x006e7910 differs in registers.
		void fn_set_a4( const std::string& text )
		{
			static_cast< fn_00403b49_string& >( m_a4 ).fn_00403b49( text, 0, std::string::npos );
		}
	};
}

// MATCH-ONLY: the deleting destructor in slot 0 as a plain virtual function: for a delete VC6 tests
// the pointer first, which 0x006e7910 does not.
class fn_006e7910_slot0
{
public:
	virtual void fn_vfunction0( int flags );
};

// HYPOTHESIS: the smart pointer that holds the new download; its destructor does not test for 0.
class fn_006e7910_ref
{
public:
	fn_006e7910_ref( WONAPI::HTTPGetOp* object ) : mPtr( object ? addref( object ) : 0 ) {}
	~fn_006e7910_ref()
	{
		if( InterlockedDecrement( &mPtr->mRefCount ) <= 0 )
			reinterpret_cast< fn_006e7910_slot0* >( mPtr )->fn_vfunction0( 1 );
	}
	static WONAPI::HTTPGetOp* addref( WONAPI::HTTPGetOp* object )
	{
		InterlockedIncrement( &object->mRefCount );
		return object;
	}
	WONAPI::HTTPGetOp* operator->() const { return mPtr; }

	WONAPI::HTTPGetOp* mPtr;
};

// HYPOTHESIS: the member at +0x3c, which a redirect resets; its class is not known.
class fn_006e1280_object
{
public:
	void fn_006e1280();
};

// Follows a redirect, at most six times: a new download goes to the address the reply gave.
// MATCH-ONLY: the casts call the members where they are claimed.
// HYPOTHESIS: not exact: at the test of m2c the original loads m2c into eax and this into ecx once
// for both branches; here m2c is compared in memory and each branch loads ecx itself. Tried without
// effect: switch, else, a local or a reference for this or m2c, inline accessors and helpers.
// FUNCTION: STARFLEETOP 0x006e7910
void fn_006e7ac0_object::fn_006e7910()
{
	reinterpret_cast< fn_006e1280_object* >( m_3c )->fn_006e1280();
	if( m_80 )
	{
		m_80->fn_vfunction3();
		reinterpret_cast< fn_006e7f40_ref* >( &m_80 )->fn_006e7f40( 0 );
	}
	if( m_120 > 5 )
	{
		fn_006e0530( 0x186ee );
		return;
	}
	fn_006e7910_ref op( new WONAPI::HTTPGetOp( m_cc, m_dc ) );
	op->fn_set_a4( m_a4 );
	op->m_120 = m_120 + 1;
	if( m118.mPtr )
		op->fn_006e5be0( m118.mPtr, m11c );
	if( m2c == 1 )
	{
		reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e13f0( reinterpret_cast< int >( op.mPtr ), 5 );
		reinterpret_cast< tObject_006e3000_shared* >( op.mPtr )->fn_006e08f0( -1 );
		return;
	}
	op->fn_006e0900( fn_006e0920() );
	fn_006e77a0( op.mPtr );
}

// A reply with status 301 or 302 goes its own way.
// FUNCTION: STARFLEETOP 0x006e7ac0
void fn_006e7ac0_object::fn_006e7ac0()
{
	if( m110 == 301 || m110 == 302 )
		fn_006e7910();
	else
		fn_006e7220();
}

// HYPOTHESIS: a timer table like the one 0x006e28e0 destroys (the same two trees and flag); no
// caller is written yet, so whether it is the same class, and the trees' types, are not known.
class fn_006e7d90_object
{
public:
	fn_006e7d90_object();

	std::multimap< unsigned long, void* > m00;
	std::map< void*, void* > m14;
	bool m28;
};

// FUNCTION: STARFLEETOP 0x006e7d90
fn_006e7d90_object::fn_006e7d90_object()
{
	m28 = true;
}
