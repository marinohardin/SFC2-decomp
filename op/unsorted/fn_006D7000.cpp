// Unit:      unsorted/fn_006D7000.cpp
// Functions: 0x006d7100 to 0x006d7fd0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define FN_006DB000_STRING_FN_006D7000	// MATCH-ONLY: the string members this unit expands
#include "unsorted/fn_006db000_string.h"
#include <list>
#include <time.h>

#define TREF_006E15B0_EXPANDED
#define FN_0046DE63_OBJECT_INLINE_DESTRUCTOR	// MATCH-ONLY: 0x006d79d0 expands it
#define FN_006EE3D0_RESULT_EXPANDED
#define FN_0046DE63_OBJECT_COUNT
#define FN_006ED560_OBJECT_EXPANDED_DTOR
#include "unsorted/fn_006d43f0_object.h"
#include "unsorted/fn_006d4450_object.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/fn_006ed560_object.h"
#include "unsorted/fn_006eedf0_owner.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_0046de28_object.h"

#include "unsorted/fn_006d7360_owner.h"

#define WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: the base sets the count before it stores its vftable
#define WONAPI_REFCOUNT_DTOR_DECLARED	// MATCH-ONLY: no copy of the base's destructor from here
#include "unsorted/tWONMemberCallback.h"
#define FN_006DDEE0_VALUE_TIDY_CALLED	// MATCH-ONLY: see the header
#include "unsorted/fn_006ddee0_Value.h"

namespace WONAPI { class AuthPubKeyBlock; }

// HYPOTHESIS: fn_006d7360_owner is this class. The names of the parameters and members, and what the
// pointers at +0x08 to +0x10 point at, go by how that class uses them. The value is the object of
// fn_006eed00_Object.h, whose copy 0x006ddee0 has too.
namespace WONAPI { class AuthPeerData : public WONAPI::RefCount
	{
	public:
		AuthPeerData( AuthCertificateBase* certificate, AuthPubKeyBlock* keys, const fn_006ddee0_Value& key, int margin, AuthCertificateBase* other );
		virtual ~AuthPeerData();	// 0x006d6fc0

	private:
		SmartPtr< AuthCertificateBase > field_08;
		SmartPtr< AuthCertificateBase > field_0c;
		SmartPtr< AuthPubKeyBlock > field_10;
		fn_006ddee0_Value field_18;
		int field_1c0;	// what fn_006d7360 adds to its margin
	};
}

// FUNCTION: STARFLEETOP 0x006d7100
WONAPI::AuthPeerData::AuthPeerData( AuthCertificateBase* certificate, AuthPubKeyBlock* keys, const fn_006ddee0_Value& key, int margin, AuthCertificateBase* other ) :
	field_08( certificate ),
	field_0c( other ),
	field_10( keys ),
	field_18( key ),
	field_1c0( margin )
{
}

// HYPOTHESIS: a list of items that a block is offered to; both sides have a flag at +0x18.
class fn_006d7690_owner
{
public:
	bool fn_006d7690( fn_006d43f0_object* object );

	char	m_00[ 0x18 ];
	bool	field_18;
	std::list<fn_006efb00_object>	field_1c;
};

// HYPOTHESIS: the member at +0x10 is the list of 0x006d7690 and the certificate the block it is
// offered, by the tail jump; the casts call it where it is claimed.
// FUNCTION: STARFLEETOP 0x006d7350
bool fn_006d7360_owner::fn_006d7350( WONAPI::AuthCertificateBase* certificate )
{
	return reinterpret_cast< fn_006d7690_owner* >( field_10 )->fn_006d7690( reinterpret_cast< fn_006d43f0_object* >( certificate ) );
}

// Whether the object at +8 expires within the margin and that of +0x1c0, by the tail jump.
// FUNCTION: STARFLEETOP 0x006d7360
bool fn_006d7360_owner::fn_006d7360( int margin )
{
	fn_006d4450_object* expiry = field_08;
	return expiry->fn_006d4450( margin + field_1c0 );
}

// FUNCTION: STARFLEETOP 0x006d7380
bool fn_006d7360_owner::fn_006d7380()
{
	return field_10->field_18 && field_08->field_18 && field_18.fn_006eedf0();
}

// The time left before the expiry, less the margin of +0x1c0; nothing once that has passed.
// FUNCTION: STARFLEETOP 0x006d73b0
int fn_006d7360_owner::fn_006d73b0()
{
	if( fn_006d7360( 0 ) )
		return 0;
	int expires = field_08->field_14;
	return expires - field_1c0 - time( 0 );
}

#define FN_006EED00_OBJECT_DTOR_EXPANDED	// MATCH-ONLY: see the header
#include "unsorted/fn_006eed00_Object.h"
#include "unsorted/WONAPI__AuthBase.h"
#include "unsorted/tObject_006dd8c0.h"

// MATCH-ONLY: the library's clear and push_back, over the erase (0x006dd8c0) and the element's copy
// (0x006ddee0) that the original calls.
// HYPOTHESIS: tElement_006d56b0, fn_006ddee0_Value and fn_006eed00_Object are one class, the key.
void fn_006ddee0( fn_006ddee0_Value* _P, const fn_006ddee0_Value& _V );
class fn_006d73f0_list : public std::list< tElement_006d56b0 >
{
public:
	void clear()
	{
		iterator _F = begin(), _L = end();
		while( _F != _L )
			reinterpret_cast< tObject_006dd8c0* >( this )->fn_006dd8c0( _F++ );
	}
	void push_back( const fn_006eed00_Object& _X )
	{
		_Nodeptr _S = end()._Mynode();
		_Acc::_Prev( _S ) = buyNode( _S, _Acc::_Prev( _S ) );
		_S = _Acc::_Prev( _S );
		_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
		fn_006ddee0( reinterpret_cast< fn_006ddee0_Value* >( &_Acc::_Value( _S ) ), reinterpret_cast< const fn_006ddee0_Value& >( _X ) );
		++_Size;
	}
	// The library's _Buynode without its test of the next node, which the original does not have.
	_Nodeptr buyNode( _Nodeptr _Narg, _Nodeptr _Parg )
	{
		_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
		_Acc::_Next( _S ) = _Narg;
		_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
		return _S;
	}
};

// HYPOTHESIS: fn_006d7690_owner is this class. The members' names and what the word at +0x28 means
// are not known.
namespace WONAPI { class AuthPubKeyBlock : public WONAPI::AuthBase
	{
	public:
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );	// slot 1

		fn_006d73f0_list field_1c;
		unsigned short field_28;
	};
}

// Goes on with a word and the keys: their number, then each behind its length. A block without keys
// is not valid.
// FUNCTION: STARFLEETOP 0x006d73f0
bool WONAPI::AuthPubKeyBlock::fn_vfunction1( WONAPI::fn_006e16c0_object& buffer )
{
	if( !AuthBase::fn_vfunction1( buffer ) )
		return false;
	fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
	field_28 = reader.fn_006e19c0();
	unsigned short count = reader.fn_006e19c0();
	if( count == 0 )
		return false;
	field_1c.clear();
	for( int i = 0; i < count; i++ )
	{
		unsigned short length = reader.fn_006e19c0();
		fn_006eed00_Object key;
		if( !key.fn_006eefc0( (const unsigned char*)reader.fn_006e1700( length ), length ) )
			return false;
		field_1c.push_back( key );
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x006d7690
bool fn_006d7690_owner::fn_006d7690( fn_006d43f0_object* object )
{
	if( field_18 && object->field_18 )
	{
		for( std::list<fn_006efb00_object>::iterator i = field_1c.begin(); i != field_1c.end(); ++i )
		{
			if( object->fn_006d43f0( &*i ) )
				return true;
		}
	}
	return false;
}

// Offers the block, split at the position, to the target.
// HYPOTHESIS: not exact: for the third argument the original loads the block's data before the
// position, here it is the other way round (as in 0x006d43f0).
// FUNCTION: STARFLEETOP 0x006d76e0
int fn_006d43f0_object::fn_006d76e0( fn_006efb00_object* target )
{
	if( field_18 )
	{
		if( target->fn_006efb00( data(), used(), current(), left() ) )
			return 1;
	}
	return 0;
}

// HYPOTHESIS: a session that runs its messages through a keyed object. fn_006d5300_item of
// fn_006D5000.cpp has its time of last use at the same place; whether it is that class is not known.
class fn_006d7a50_owner
{
public:
	int fn_006d7a50( tRef_006e15b0& message );
	int fn_006d7c70( tRef_006e15b0& message );

	char	m_00[ 0x8 ];
	int	field_08;	// HYPOTHESIS: the kind: 0 and 3 leave a message as it is, 1 numbers it
	unsigned char	field_0c;	// the size of the length in front of a message
	unsigned short	field_0e;
	unsigned short	field_10;	// the number of the last message taken apart by 0x006d7c70
	unsigned short	field_12;	// the number of the last message
	fn_006ed560_object	field_14;
	int	field_10c8;	// when it was last used
};

#define WONAPI_AUTHSESSION_EMIT
#include "unsorted/WONAPI__AuthSession.h"

// MATCH-ONLY: the library's _Tidy of a string of bytes as 0x006d79d0 expands it: one test of the
// count, as where _FROZEN is 0.
template<> inline void std::basic_string<unsigned char>::_Tidy( bool _Built )
{
	if( _Built && _Ptr != 0 )
	{
		if( _Refcnt( _Ptr ) != 0 )
			--_Refcnt( _Ptr );
		else
			allocator.deallocate( _Ptr - 1, _Res + 2 );
	}
	_Ptr = 0, _Len = 0, _Res = 0;
}

// The session keeps its own copy of the keyed object and notes the time.
// FUNCTION: STARFLEETOP 0x006d7740
WONAPI::AuthSession::AuthSession( int kind, unsigned short id, fn_006ed560_object key, unsigned char lengthSize ) :
	field_08( kind ),
	field_0c( lengthSize ),
	field_0e( id ),
	field_10( 0 ),
	field_12( 0 ),
	field_14( reinterpret_cast< const fn_006d7740_key& >( key ) )
{
	field_10c8 = time( 0 );
}

// The two implicit destructors, emitted with the vftable that the constructor above stores.
// FUNCTION: STARFLEETOP 0x006d79b0 ??_GAuthSession@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d79d0 ??1AuthSession@WONAPI@@UAE@XZ

// Replaces a message by its keyed form: the length, the byte 12, for kind 1 the word at +0x0e, and
// what the keyed object makes of the rest, which kind 1 numbers first.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed.
// HYPOTHESIS: not exact, though every instruction agrees: the SDK match table lists the callee
// 0x006e33f0 as Put of CryptoPP's Deflator and Inflator, a body of the same 16 bytes, and the scorer
// then refuses the claimed name.
// FUNCTION: STARFLEETOP 0x006d7a50
int fn_006d7a50_owner::fn_006d7a50( tRef_006e15b0& message )
{
	field_10c8 = time( 0 );
	if( field_08 == 0 || field_08 == 3 )
		return 0;
	WONAPI::WriteBuffer out( field_0c );
	reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33f0( 12 );
	WONAPI::WriteBuffer numbered( 0 );
	const char* data = (const char*)( message.mPtr ? message.mPtr->m08 : 0 ) + field_0c;
	unsigned short size = ( message.mPtr ? message.mPtr->m0c : 0 ) - field_0c;
	if( field_08 == 1 )
	{
		reinterpret_cast< tObject_006e3240& >( out ).FUN_006e3420( field_0e );
		reinterpret_cast< tObject_006e3240& >( numbered ).FUN_006e3420( ++field_12 );
		reinterpret_cast< tObject_006e3240& >( numbered ).FUN_006e33b0( data, size );
		data = reinterpret_cast< tObject_006e3240& >( numbered ).m10;
		size = reinterpret_cast< tObject_006e3240& >( numbered ).m0c;
	}
	fn_006ee3d0_result result = field_14.fn_006ee3d0( (long)data, size );
	if( !result.m00 )
		return 100068;
	reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33b0( (const void*)result.m00->m08, result.m00->m0c );
	message = reinterpret_cast< tObject_006e3240& >( out ).FUN_006e3570();
	return 0;
}

// The way back: replaces a keyed message by the plain one. The first byte is the kind of message;
// 4, 6 and 8 put a byte of their own in front of the result. Kind 1 of session checks the word at
// +0x0e and the number in front of the data.
// HYPOTHESIS: the reader's first dword is its position and its second the start of the data.
// HYPOTHESIS: not exact, though the instructions agree to the end of the catch block: the callee
// 0x006e33f0 is refused as in 0x006d7a50, and the analysis has a function at 0x006d7f49, the padding
// before the switch's tables (0x006d7f4c, 0x006d7f60), so the scorer takes the tables as extra.
// FUNCTION: STARFLEETOP 0x006d7c70
int fn_006d7a50_owner::fn_006d7c70( tRef_006e15b0& message )
{
	field_10c8 = time( 0 );
	try
	{
		if( field_08 == 0 || field_08 == 3 )
			return 0;
		WONAPI::fn_006e16c0_object buffer( message.mPtr ? message.mPtr->m08 : 0, message.mPtr ? message.mPtr->m0c : 0 );
		fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
		WONAPI::WriteBuffer out( 0 );
		switch( reader.fn_006e19b0() )
		{
		case 2:
		case 12:
			break;
		case 4:
			reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33f0( 3 );
			break;
		case 6:
			reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33f0( 5 );
			break;
		case 8:
			reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33f0( 7 );
			break;
		default:
			return 0;
		}
		bool numbered = field_08 == 1;
		if( numbered && (unsigned short)reader.fn_006e19c0() != field_0e )
			return 100069;
		fn_006ee740_result result = field_14.fn_006ee740( (const unsigned char*)reader.m04 + (unsigned long)reader.m00,
			reader.m08 - (unsigned long)reader.m00 );
		if( !result.m00 )
			return 100070;
		if( numbered )
		{
			if( (unsigned long)result.m00->m0c < 2 )
				return 100071;
			if( ++field_10 != *(const unsigned short*)result.m00->m08 )
				return 100072;
			reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33b0( (const char*)result.m00->m08 + 2, result.m00->m0c - 2 );
		}
		else
			reinterpret_cast< tObject_006e3240& >( out ).FUN_006e33b0( (const void*)result.m00->m08, result.m00->m0c );
		message = reinterpret_cast< tObject_006e3240& >( out ).FUN_006e3570();
		return 0;
	}
	catch( ... )
	{
		return 100073;
	}
}

// FUNCTION: STARFLEETOP 0x006d7fa0
fn_0046de28_object::fn_0046de28_object()
	: m10( 0 ), m14( 0 )
{
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006d7fc0_owner
{
public:
	void fn_006d7fc0();

	char	pad00[0x14];
	char	m_14;
};

// FUNCTION: STARFLEETOP 0x006d7fc0
void fn_006d7fc0_owner::fn_006d7fc0()
{
	m_14 = 0;
}

// Names the object, after clearing its flag.
// HYPOTHESIS: 0x006d7fc0 is a member of this class; the cast calls it where it is claimed.
// FUNCTION: STARFLEETOP 0x006d7fd0
void fn_0046de28_object::fn_006d7fd0( const std::string& name )
{
	reinterpret_cast< fn_006d7fc0_owner* >( this )->fn_006d7fc0();
	m00 = name;
}
