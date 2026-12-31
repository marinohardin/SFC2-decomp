// Unit:      unsorted/fn_006DA000.cpp
// Functions: 0x006da080 to 0x006daf10, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_FN_005DA180
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
// MATCH-ONLY: here VC6 writes out the epilogue at each return in the first function of the file, and
// shares one in the later ones, as the original's 0x006da080 does. The stream initializer that this
// header defines is compiled before it.
#include <iostream>
#include <string>
#include <string.h>

// MATCH-ONLY: the library's default constructor, with the call of _Tidy( false ) that the original keeps
// where the header's _Tidy() is expanded.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::allocator<char>& _Al )
	: allocator( _Al )
{
	_Tidy( false );
}

// MATCH-ONLY: the value of npos, known to the compiler here: the exe has the literal -1 where VC6 reads
// the header's npos from memory. selectany, as the header's own definition is.
template<> __declspec( selectany ) const std::basic_string<unsigned char>::size_type std::basic_string<unsigned char>::npos = (std::basic_string<unsigned char>::size_type)-1;

// MATCH-ONLY: lets a buffer go through std::string's _Tidy (0x005da20a), which the original shares
// between the two kinds of string; only the destructor reaches it from outside.
__forceinline void fn_006da2e0_release( std::string* text )
{
	typedef std::string tText;
	text->tText::~tText();	// qualified, or VC6 calls the deleting destructor
}

template<> __forceinline void std::basic_string<unsigned char>::_Tidy( bool _Built )
{
	if( _Built )
		fn_006da2e0_release( reinterpret_cast< std::string* >( this ) );
	else
		_Ptr = 0, _Len = 0, _Res = 0;
}

// MATCH-ONLY: _Grow is shared between the two kinds of string too.
template<> __forceinline bool std::basic_string<unsigned char>::_Grow( size_type _N, bool _Trim )
{
	return reinterpret_cast< std::string* >( this )->fn_005da180( _N, _Trim );
}

// MATCH-ONLY: the byte string's traits' copy and _Eos, by the copies 0x006da2e0 calls; VC6 expands the
// library's own there.
unsigned char* fn_006dcf20( unsigned char* _X, const unsigned char* _Y, unsigned int _N );
class fn_006dbff0_string
{
public:
	void fn_006dbff0( unsigned int _N );
};

// MATCH-ONLY: the library's assign, with the c_str() of the copy written out: the original tests the
// pointer in the register it then passes, which the header's form does not in 0x006da2e0.
template<> inline std::basic_string<unsigned char>& std::basic_string<unsigned char>::assign( const std::basic_string<unsigned char>& _X, size_type _P, size_type _M )
{
	if( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if( _M < _N )
		_N = _M;
	if( this == &_X )
		erase( (size_type)( _P + _N ) ), erase( 0, _P );
	else if( 0 < _N && _N == _X.size() && _Refcnt( _X.c_str() ) < _FROZEN - 1 && allocator == _X.allocator )
	{
		_Tidy( true );
		_Ptr = (unsigned char*)_X.c_str();
		_Len = _X.size();
		_Res = _X.capacity();
		++_Refcnt( _Ptr );
	}
	else if( _Grow( _N, true ) )
	{
		const unsigned char* _S = _X._Ptr;
		if( _S == 0 )
			_S = _Nullstr();
		fn_006dcf20( _Ptr, _S + _P, _N );
		reinterpret_cast< fn_006dbff0_string* >( this )->fn_006dbff0( _N );
	}
	return ( *this );
}

#define FN_0046DE63_EXPANDED	// MATCH-ONLY: 0x006da080 expands the release in some places and calls it in one
#define fn_006e19b0_object_ALL_MEMBERS
#define FN_006ED560_OBJECT_BYTE_STRINGS
#define FN_006D9A90_OBJECT_EXPANDED_KEYS	// MATCH-ONLY: 0x006da980 expands the keyed objects' destructor
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006d9a90_object.h"
#include "unsorted/fn_006ef570_block.h"
#include "unsorted/WONAPI__AuthSession.h"

// HYPOTHESIS: the assignment of a session to its counted pointer, which the original expands here.
inline void fn_006da080_assign( fn_006d9a90_ref& ref, WONAPI::AuthSession* session )
{
	if( ref.m00 != session )
	{
		if( ref.m00 )
			static_cast< WONAPI::AuthSession* >( ref.m00 )->fn_0046de63();
		ref.m00 = session ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( session ) + 1 ), session ) : 0;
	}
}

// MATCH-ONLY: nothing, for 0x006da080, as in 0x006d9b20. VC6 shares its limit on inlining among the
// calls still to come; six more of them after the second check make it call the release of the block
// there and expand it in the later places, as the original does.
inline void fn_006da080_nothing()
{
}

// MATCH-ONLY: the member by its own class in 0x006da080, see FN_006D9A90_OBJECT_EXPANDED_KEYS; an
// inline conversion stays a call there.
#define field_10bc reinterpret_cast< fn_006ed560_object& >( field_10bc )

// Takes the last answer apart: a negative number with its texts, or a keyed block that must hold the
// key of the object at +0x08 behind its length; then makes the session, unless the kind is 3.
// HYPOTHESIS: the keyed object's string is one of bytes, by its empty string (0x007b4be4).
// FUNCTION: STARFLEETOP 0x006da080
int fn_006d9a90_object::fn_006da080( fn_006e19b0_object& reader )
{
	short status = reader.fn_006e19c0();
	if( status < 0 )
	{
		unsigned short count = reader.fn_006e19c0();
		for( int i = 0; i < count; ++i )
		{
			std::string text;
			reader.fn_006e1b40( text, 2 );
		}
		return status;
	}
	unsigned short size = reader.fn_006e19c0();
	WONAPI::SmartPtr< fn_006ef570_block > block = field_00->field_18.fn_006ef570( reader.fn_006e1700( size ), size );
	if( !block.get() )
		return 100026;
	if( (unsigned long)block.get()->field_0c < 2 )
		return 100027;
	const char* data = block.get()->data();
	unsigned short length = data[ 0 ] | ( data[ 1 ] << 8 );
	const std::basic_string<unsigned char>& key = reinterpret_cast< const std::basic_string<unsigned char>& >( field_08.m1058 );
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	fn_006da080_nothing();
	if( length > (unsigned long)block.get()->field_0c - 2 || length != key.size() || memcmp( key.c_str(), data + 2, length ) != 0 )
		return 100028;
	unsigned short id = 0;
	if( field_04 == 1 )
		id = reader.fn_006e19c0();
	if( field_04 != 3 )
		fn_006da080_assign( field_2178, new WONAPI::AuthSession( field_04, id, field_10bc, field_2170 ) );
	return 0;
}

#undef field_10bc

// The keyed object's implicit copy constructor, which 0x006da080 above calls for the session's argument.
// FUNCTION: STARFLEETOP 0x006da2e0 ??0fn_006ed560_object@@QAE@ABV0@@Z

#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SENDMSGOP_INLINE_CONSTRUCTOR	// MATCH-ONLY: 0x006daf10 expands the send operation's constructors
#define WONAPI_SENDMSGOP_INLINE_POINTER	// MATCH-ONLY: and those of both its counted pointers
#define WONAPI_VFTABLES_BY_ADDRESS
#include "unsorted/WONAPI__SocketOp.h"
#define TREF_006E15B0_EXPANDED	// MATCH-ONLY: 0x006da6f0 and 0x006dae70 expand the release
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_006d43f0_object.h"

// HYPOTHESIS: the assignment of an owner to its counted pointer, as fn_006da080_assign above.
inline void fn_006da560_assign( fn_006d9a90_ref& ref, fn_006d7360_owner* owner )
{
	if( ref.m00 != owner )
	{
		if( ref.m00 )
			static_cast< fn_0046de63_Object* >( ref.m00 )->fn_0046de63();
		ref.m00 = owner ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( owner ) + 1 ), owner ) : 0;
	}
}

// Starts a session of a kind with an owner: makes the first message, which holds a certificate of the
// owner's, the one at +0x0c where there is one and the flag at +0x2171 asks for it.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed. The owner's certificates are of fn_006d43f0_object's class.
// HYPOTHESIS: not exact by one reference only: the instructions are the original's, but the scorer
// knows the callee 0x006e33f0 under a library's name as well as under the claimed one used here.
// FUNCTION: STARFLEETOP 0x006da560
tRef_006e15b0 fn_006d9a90_object::fn_006da560( fn_006d7360_owner* owner, int kind, unsigned char lengthSize )
{
	field_217c = 1;
	fn_006da560_assign( field_00, owner );
	field_04 = kind;
	field_2170 = lengthSize;
	bool numbered = kind == 1;
	bool keyed = numbered || kind == 2;
	WONAPI::WriteBuffer buffer( lengthSize );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3430( 203 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3430( 50 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( (unsigned char)( ( numbered ? 1 : 0 ) + 1 ) );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( keyed ? 1 : 0 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( numbered ? 0 : 1 );
	fn_006d43f0_object* certificate = reinterpret_cast< fn_006d43f0_object* >( field_00->field_0c );
	if( !certificate || !field_2171 )
	{
		field_2171 = false;
		certificate = reinterpret_cast< fn_006d43f0_object* >( field_00->field_08 );
	}
	unsigned short size;
	if( certificate->field_08 )
		size = reinterpret_cast< const unsigned short& >( certificate->field_08->m_0c );	// MATCH-ONLY: read as a word
	else
		size = 0;
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( size );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( certificate->data(), size );
	return reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570();
}

#include "unsorted/WONAPI__ReadBufferException.h"

// Takes a message of the other side: the answer to the first one, or the last answer.
// HYPOTHESIS: WONAPI::fn_006e16c0_object and fn_006e19b0_object are one class, the reader, as in
// 0x006d9740.
// FUNCTION: STARFLEETOP 0x006da6f0
int fn_006d9a90_object::fn_006da6f0( const void* data, long size, tRef_006e15b0& message )
{
	message = (tObject_006e15b0*)0;
	try
	{
		WONAPI::fn_006e16c0_object buffer( data, size );
		fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
		unsigned long service = reader.fn_006e19d0();
		unsigned long type = reader.fn_006e19d0();
		if( service != 203 )
			return 100029;
		if( type == 53 )
			return fn_006da080( reader );
		if( type == 51 )
		{
			if( field_217c != 1 )
				return 100030;
			return fn_006d9b20( reader, message );
		}
		return 100031;
	}
	catch( WONAPI::ReadBufferException& )
	{
		return 100032;
	}
}

inline fn_006d9a90_ref::~fn_006d9a90_ref()
{
	if( m00 )
		static_cast< fn_0046de63_Object* >( m00 )->fn_0046de63();
}

#define WONAPI_PEERAUTHOP_MEMBERS
#include "unsorted/WONAPI__PeerAuthOp.h"

// HYPOTHESIS: the assignment of a counted object to one of the base's pointers, as
// fn_006da560_assign above.
inline void fn_006da830_assign( WONAPI::SmartPtr< fn_0046de63_Object >& pointer, void* object )
{
	fn_006d9a90_ref& ref = reinterpret_cast< fn_006d9a90_ref& >( pointer );
	if( ref.m00 != object )
	{
		if( ref.m00 )
			static_cast< fn_0046de63_Object* >( ref.m00 )->fn_0046de63();
		ref.m00 = object ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 ), object ) : 0;
	}
}

// FUNCTION: STARFLEETOP 0x006da830
WONAPI::PeerAuthOp::PeerAuthOp( const fn_006cf290_object& address, fn_006d5300_store* store, int param_3,
	fn_006d0110_owner* socket, bool param_5 ) :
	field_9c( address )
{
	fn_006da830_assign( field_84, store );
	field_88 = param_3;
	fn_006da830_assign( field_80, socket );
	field_b8.field_2171 = param_5;
}

// The compiler's own destructors; the constructor above brings the vftable they come with.
// FUNCTION: STARFLEETOP 0x006da960 ??_GPeerAuthOp@WONAPI@@UAEPAXI@Z

// The members' destructors only: both references, both keyed objects and the owner.
// FUNCTION: STARFLEETOP 0x006da980
fn_006d9a90_object::~fn_006d9a90_object()
{
}

// FUNCTION: STARFLEETOP 0x006daac0 ??1PeerAuthOp@WONAPI@@UAE@XZ

#include "unsorted/fn_006db040_owner.h"
#include "unsorted/fn_006db870_owner.h"
#include "unsorted/WONAPI__LightGetCertOp.h"

// Takes the end of an operation it started: 1 a message has come, 2 the certificates have. Goes on
// with the session, or ends with the operation's result.
// HYPOTHESIS: fn_006e0520_owner, fn_006db040_owner and fn_006db870_owner are this class or its base
// under other names; the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006dac40
bool WONAPI::PeerAuthOp::fn_006dac40( WONAPI::AsyncOp* op, int kind )
{
	switch( kind )
	{
	case 1:
	{
		if( op->field_30 != 0 )
		{
			reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( op->field_30 );
			return true;
		}
		if( field_88 == 0 )
		{
			reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 0 );
			return true;
		}
		WONAPI::RecvMsgOp* receive = dynamic_cast< WONAPI::RecvMsgOp* >( op );
		if( !receive )
			return true;
		tRef_006e15b0 message;
		WONAPI::SmartPtr< fn_0046de63_Object > received( receive->fn_005d86d8() );
		tObject_006e15b0* data = reinterpret_cast< tObject_006e15b0* >( received.get() );
		int result = field_b8.fn_006da6f0( data ? data->m08 : 0, data ? data->m0c : 0, message );
		if( result == -4 || result == -19 )
		{
			field_b8.fn_006d9b10();
			switch( field_b0 )
			{
			case 0:
				reinterpret_cast< fn_006db040_owner* >( this )->fn_006dae70();
				break;
			case 100000:
				break;
			case 100004:
				reinterpret_cast< fn_006db040_owner* >( this )->fn_006db110();
				break;
			default:
				reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 100048 );
				break;
			}
			return true;
		}
		if( reinterpret_cast< fn_006e0520_owner* >( this )->fn_006dae50( result ) )
			return true;
		if( message.get() == 0 )
			reinterpret_cast< fn_006db870_owner* >( this )->fn_006db870();
		else
			reinterpret_cast< fn_006db040_owner* >( this )->fn_006daf10(
				reinterpret_cast< fn_0046de63_Object* >( message.get() ) );
		return true;
	}
	case 2:
		field_b0 = op->field_30;
		fn_006da560_assign( field_b4, reinterpret_cast< fn_006d7360_owner* >(
			static_cast< WONAPI::LightGetCertOp* >( op )->object() ) );
		if( field_b8.field_217c == 0 )
		{
			if( field_b0 != 0 )
				reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0530( 100048 );
			else
				reinterpret_cast< fn_006db040_owner* >( this )->fn_006dae70();
		}
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x006dae50
bool fn_006e0520_owner::fn_006dae50(int a1)
{
	if (a1 == 0)
		return false;
	fn_006e0530(a1);
	return true;
}

#include "unsorted/fn_006db040_owner.h"

// Connects, and makes the first message of the session.
// HYPOTHESIS: the member at +0xb8 is a fn_006d9a90_object, by the call; the cast names it.
// FUNCTION: STARFLEETOP 0x006dae70
void fn_006db040_owner::fn_006dae70()
{
	m_b0 = -4;
	fn_006db040();
	fn_006d7360_owner* session = m_b4;
	fn_006daf10( reinterpret_cast< fn_0046de63_Object* >(
		reinterpret_cast< fn_006d9a90_object& >( m_b8 ).fn_006da560( session, m_88, m_8c ).get() ) );
}

#include "unsorted/fn_006de910_owner.h"

// Sends the message, and then receives the answer.
// FUNCTION: STARFLEETOP 0x006daf10
void fn_006db040_owner::fn_006daf10( fn_0046de63_Object* a1 )
{
	WONAPI::SendMsgOp* send = new WONAPI::SendMsgOp( reinterpret_cast< fn_0046de63_object* >( a1 ), 0 );
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110( fn_006e13f0( reinterpret_cast< int >( send ), 1 ),
		reinterpret_cast< fn_006de910_owner* >( this )->fn_006de970() );
	WONAPI::RecvMsgOp* receive = new WONAPI::RecvMsgOp( 0, 0 );
	target = m_80;
	target->fn_006d0110( fn_006e13f0( reinterpret_cast< int >( receive ), 1 ),
		reinterpret_cast< fn_006de910_owner* >( this )->fn_006de9a0() );
}
