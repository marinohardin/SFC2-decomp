// Unit:      unsorted/fn_006E7000.cpp
// Functions: 0x006e7160 to 0x006e7d90, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_RECVCRMSGOP_DTOR_DECLARED	// MATCH-ONLY: no copy of RecvCRMsgOp's destructor (0x006cf1c0) from here
#define WONAPI_VFTABLES_BY_ADDRESS	// MATCH-ONLY: see WONAPI__SocketOp.h
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign( string, pos, n ) is called, never emitted here
#define XSTRING_OUT_OF_LINE_ASSIGN_CHARS	// MATCH-ONLY: assign( text, length ) is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY// MATCH-ONLY: the copy constructor is given its body below
#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: erase of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#define FN_0046DE63_EXPANDED_3	// MATCH-ONLY: 0x006e7220 expands the release in some places and calls it in one
#include <map>
#include "unsorted/WONAPI__RecvCRMsgOp.h"
#include "unsorted/fn_006ced70_owner.h"
#include "unsorted/fn_006d0780_owner.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e5cf0_object.h"
#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/tObject_006e3000_shared.h"
#include "unsorted/WONAPI__AsyncOpWithTracker.h"
// Queues a receive operation on the socket.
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

	// HYPOTHESIS: an inline accessor of the socket.
	fn_0046de63_Object* fn_socket() const { return reinterpret_cast< fn_0046de63_Object* >( m_80 ); }
};

// MATCH-ONLY: the library header's npos, given its value before 0x006e77a0 uses it: the original has
// the constant -1 there, and VC6 otherwise reads npos from memory. selectany keeps it the shared
// copy the template would give.
template<> __declspec( selectany ) const std::string::size_type std::string::npos = -1;

// MATCH-ONLY: the library's assign( string, pos, n ), claimed in unsorted/fn_00403000.cpp, written out in
// assign( string ): 0x006e77a0 expands it, 0x006e7220 and 0x006e7910 call it, and this unit must emit
// no copy.
template<> inline std::string& std::string::assign( const std::string& _X )
{
	size_type _P = 0;
	size_type _M = npos;
	if ( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if ( _M < _N )
		_N = _M;
	if ( this == &_X )
		erase( (size_type)( _P + _N ) ), erase( 0, _P );
	else if ( 0 < _N && _N == _X.size() && _Refcnt( _X.c_str() ) < _FROZEN - 1
		&& allocator == _X.allocator )
	{
		_Tidy( true );
		_Ptr = (char*)_X.c_str();
		_Len = _X.size();
		_Res = _X.capacity();
		++_Refcnt( _Ptr );
	}
	else if ( _Grow( _N, true ) )
	{
		std::char_traits<char>::copy( _Ptr, &_X.c_str()[_P], _N );
		_Eos( _N );
	}
	return ( *this );
}

// MATCH-ONLY: leaves no code. VC6 shares its limit on inlining among the calls still to come; these
// make it call the release at the early return of 0x006e7220 and expand it in the later places, as
// the original does.
inline void fn_006e7220_nothing()
{
}

// HYPOTHESIS: the receive operation 0x006e7220 makes, by the members it uses; it and
// WONAPI::RecvBytesOp are one class under two names.
class fn_006dc760_Value : public fn_006e0520_owner
{
public:
	// HYPOTHESIS: an inline accessor and an inline setter: with the plain members 0x006e7220 differs in
	// registers.
	int fn_get_30() const { return m30; }
	void fn_set_8c( long time ) { m_8c = time; }

	char m_3c[0x78 - 0x3c];
	std::string m_78;	// the stored file's name
	bool m_88;	// true to add to the stored file
	long m_8c;	// the time to give the stored file
};

// The counted pointer whose constructor 0x006dc760 is defined in unsorted/fn_006DC000.cpp.
// MATCH-ONLY: a specialization that only declares it, so that this unit emits no copy.
namespace WONAPI { template<> class SmartPtr< fn_006dc760_Value >
	{
	public:
		SmartPtr( fn_006dc760_Value* value );	// 0x006dc760
		~SmartPtr()
		{
			if( m_value )
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
		}
		fn_006dc760_Value* get() const { return m_value; }
		fn_006dc760_Value* operator->() const { return m_value; }

	private:
		fn_006dc760_Value* m_value;
	};
}

// Receives the body of the reply, into the stored file when the download has one; a file that is
// there already, with the reply's size and time, ends the download.
// MATCH-ONLY: the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006e7220
void fn_006e7ac0_object::fn_006e7220()
{
	WONAPI::SmartPtr< fn_006dc760_Value > op( reinterpret_cast< fn_006dc760_Value* >(
		new WONAPI::RecvBytesOp( m_108, fn_socket() ) ) );
	if( m118.mPtr )
		reinterpret_cast< fn_006d0780_owner* >( op.get() )->fn_006d0780( reinterpret_cast< fn_0046de63_object* >( m118.mPtr ), m11c );
	if( m_a4.length() != 0 )
	{
		bool partial = m110 == 206;
		if( !partial && m_f4 == m_108 && m_f0 == m_ec )
		{
			fn_006e0530( 0 );
			m_114 = partial;
			return;
		}
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		op->m_78.assign( m_a4, 0, std::string::npos );
		op->m_88 = partial;
		op->fn_set_8c( m_ec );
	}
	if( m2c == 1 )
	{
		reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e13f0( reinterpret_cast< int >( op.get() ), 4 );
		reinterpret_cast< tObject_006e3000_shared* >( op.get() )->fn_006e08f0( -1 );
	}
	else
	{
		if( (unsigned char)op->fn_006e0900( fn_006e0920() ) && m_a4.length() == 0 )
			m_10c.set( reinterpret_cast< fn_006e0520_owner* >( reinterpret_cast< fn_006ced70_owner* >( op.get() )->fn_006ced70().get() ) );
		fn_006e0530( op->fn_get_30() );
	}
}

#include "unsorted/WONAPI__HTTPGetOp.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/WONAPI__BlockingSocket.h"
#include "unsorted/fn_006ceb80_owner.h"
#include "unsorted/fn_006cefc0_ref.h"

// HYPOTHESIS: the assignment of one counted pointer to another, which the original expands here.
inline void fn_006e7460_assign( fn_006e7f40_ref& ref, const WONAPI::SmartPtr< fn_0046de63_Object >& other )
{
	ref.set( reinterpret_cast< fn_006e0520_owner* >( other.get() ) );
}

// HYPOTHESIS: the text of a received block, or 0 when there is no block, and the block's length.
inline const char* fn_006e7460_text( const WONAPI::SmartPtr< fn_0046de63_Object >& received )
{
	return received.get() ? static_cast< const char* >( reinterpret_cast< tObject_006e15b0* >( received.get() )->m08 ) : 0;
}
inline unsigned long fn_006e7460_length( const WONAPI::SmartPtr< fn_0046de63_Object >& received )
{
	return reinterpret_cast< tObject_006e15b0* >( received.get() )->m0c;
}

// MATCH-ONLY: leaves no code. One more use of the constant 1 makes VC6 keep it in ebx for step 3 of
// 0x006e7460, as the original does; what used it there is not recovered.
inline void fn_emit_006e7460( int )
{
}

// Takes the end of an operation it started: 1 the connection, 2 a line with the reply's status, 3 a
// line of the reply's header, where an empty one ends it, 4 the body, 5 the download that follows a
// redirect. Goes on with the next one, or ends with the operation's error.
// HYPOTHESIS: the operation is of the class the member it needs is declared in.
// MATCH-ONLY: the casts call the members where they are claimed. The empty calls take a share of VC6's
// inline budget, so that step 2 and the assignment in step 4 call the release and the rest expand it.
// FUNCTION: STARFLEETOP 0x006e7460
bool WONAPI::HTTPGetOp::fn_006e7460( fn_006e5cf0_object* op, int kind )
{
	if( op->m30 == 100002 )
	{
		fn_006e0520();
		return true;
	}
	if( op->m30 != 0 )
	{
		fn_006e0530( op->m30 );
		return true;
	}
	switch( kind )
	{
	case 1:
		fn_006e65a0();
		break;
	case 2:
	{
		WONAPI::SmartPtr< fn_0046de63_Object > received( reinterpret_cast< fn_006ced70_owner* >( op )->fn_006ced70() );
		const char* text = fn_006e7460_text( received );
		if( !fn_006e5c70( text ) )
			break;
		reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e7160( 3 );
		break;
	}
	case 3:
	{
		WONAPI::SmartPtr< fn_0046de63_Object > received( reinterpret_cast< fn_006ced70_owner* >( op )->fn_006ced70() );
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_emit_006e7460( 1 );
		if( received.get() && fn_006e7460_length( received ) == 1 )
		{
			reinterpret_cast< fn_006e7ac0_object* >( this )->fn_006e7ac0();
			break;
		}
		if( !fn_006e5e90( fn_006e7460_text( received ) ) )
			break;
		reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e7160( 3 );
		break;
	}
	case 4:
		if( m_a4.length() == 0 )
			fn_006e7460_assign( reinterpret_cast< fn_006e7f40_ref& >( m_10c ),
				reinterpret_cast< fn_006ced70_owner* >( op )->fn_006ced70() );
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e7220_nothing();
		fn_006e0530( op->m30 );
		break;
	case 5:
		fn_006e77a0( op );
		break;
	default:
		return false;
	}
	return true;
}

// MATCH-ONLY: leaves no code. Its call below takes a share of VC6's inline budget, so that the
// string's _Eos stays a call, as in the original; what used that budget is not recovered.
inline int fn_006e77a0_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Takes over the result of another download.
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
	_Tidy( false ), assign( _X, 0, npos );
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

// MATCH-ONLY: the library's resize( n ), which erases from n on, with the body of erase (claimed in
// unsorted/fn_00403000.cpp) written out: 0x006e7ae0 expands erase, 0x006e77a0 calls it, and this unit
// must emit no copy. The original's author may have written m_f8.erase().
template<> inline void std::string::resize( size_type _N0 )
{
	if ( _N0 <= _Len )
	{
		size_type _M = npos;
		if ( _Len - _N0 < _M )
			_M = _Len - _N0;
		if ( 0 < _M )
		{
			_Freeze();
			std::char_traits<char>::move( _Ptr + _N0, _Ptr + _N0 + _M, _Len - _N0 - _M );
			size_type _N = _Len - _M;
			if ( _Grow( _N ) )
				_Eos( _N );
		}
	}
	else
		append( _N0 - _Len, char( 0 ) );
}

// HYPOTHESIS: an inline member that receives a line within the time the operation has left.
inline int fn_006e7ae0_receive( fn_006e5cf0_object* download, WONAPI::SmartPtr< fn_0046de63_Object >& line )
{
	fn_006d0110_owner* socket = download->m_80;
	return reinterpret_cast< fn_006ceb80_owner* >( socket )->fn_006cefc0(
		reinterpret_cast< fn_006cefc0_ref& >( line ), download->fn_006e0920() );
}

// Runs the whole download on a socket that waits: connects, sends the request, reads the line with the
// reply's status and the lines of its header, and goes on with the body after the empty line that ends it.
// MATCH-ONLY: the casts call the members where they are claimed. The empty calls take a share of VC6's
// inline budget, so that the first return calls the release and the later ones expand it.
// FUNCTION: STARFLEETOP 0x006e7ae0
void WONAPI::HTTPGetOp::fn_006e7ae0()
{
	m_ec = 0;
	m_f8.resize( 0 );
	m_108 = 0;
	reinterpret_cast< fn_006e7f40_ref& >( m_10c ).set( 0 );
	m110 = 0;
	m_f0 = 0;
	m_120 = 0;
	m_114 = true;
	reinterpret_cast< fn_006e7f40_ref& >( m_80 ).fn_006e7f40(
		reinterpret_cast< fn_006e0520_owner* >( new WONAPI::BlockingSocket( 0 ) ) );
	m_cc = "";
	m_dc = "";
	if( !fn_006e6460() || !fn_006e65a0() )
		return;

	WONAPI::SmartPtr< fn_0046de63_Object > line( 0 );
	if( !fn_006e5c50( fn_006e7ae0_receive( this, line ) ) )
		return;
	fn_006e7220_nothing();
	fn_006e7220_nothing();
	fn_006e7220_nothing();
	fn_006e7220_nothing();
	if( !fn_006e5c70( fn_006e7460_text( line ) ) )
		return;
	do
	{
		if( !fn_006e5c50( fn_006e7ae0_receive( this, line ) ) )
			return;
		if( line.get() && fn_006e7460_length( line ) == 1 )
		{
			reinterpret_cast< fn_006e7ac0_object* >( this )->fn_006e7ac0();
			break;
		}
	}
	while( fn_006e5e90( fn_006e7460_text( line ) ) );
}

// Ends the operation and lets the socket go.
// MATCH-ONLY: the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006e7d40
void WONAPI::HTTPGetOp::fn_006e7d40()
{
	reinterpret_cast< WONAPI::AsyncOpWithTracker* >( this )->fn_006e1580();
	if( m_80 )
	{
		m_80->fn_vfunction1();
		if( m_80 )
		{
			fn_006e5be0_release( reinterpret_cast< fn_006e0520_owner* >( m_80 ) );
			m_80 = 0;
		}
	}
}

#include "unsorted/fn_006e7d90_object.h"
// The class is in the header above; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x006e7d90
fn_006e7d90_object::fn_006e7d90_object()
{
	m28 = true;
}
