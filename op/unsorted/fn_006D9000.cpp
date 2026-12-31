// Unit:      unsorted/fn_006D9000.cpp
// Functions: 0x006d96e0 to 0x006d9e60, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_FN_005DA180
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#define FN_006EE3D0_RESULT_EXPANDED
#define FN_0046DE63_EXPANDED_2	// MATCH-ONLY: 0x006d9b20 expands the release in some places and calls it in others
#include <string>
#define WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
#define WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: see unsorted/tWONMemberCallback.h
// MATCH-ONLY: the library's default constructor, with the call of _Tidy( false ) that the original keeps
// where the header's _Tidy() is expanded.
inline std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string( const std::allocator<wchar_t>& _Al )
	: allocator( _Al )
{
	_Tidy( false );
}

// MATCH-ONLY: _Grow (0x005da180) is shared between the two kinds of string, as in fn_006DA000.cpp.
template<> __forceinline bool std::basic_string<unsigned char>::_Grow( size_type _N, bool _Trim )
{
	return reinterpret_cast< std::string* >( this )->fn_005da180( _N, _Trim );
}

#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/fn_006d5c50_owner.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/fn_006ed560_object.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/WONAPI__AuthCertificate.h"
#include "unsorted/fn_006d7360_owner.h"
#include "unsorted/fn_006e7f40_object.h"
#include "unsorted/fn_006ef570_block.h"

// FUNCTION: STARFLEETOP 0x006d96e0
WONAPI::AuthCertificateBase::AuthCertificateBase( const void* data, unsigned long size ) :
	WONAPI::AuthBase( data, size )
{
}

// Takes the answer to the second step apart: the seed for the third, of sixteen bytes, which also
// goes to the front of the owner's list of blocks.
// HYPOTHESIS: WONAPI::fn_006e16c0_object and fn_006e19b0_object are one class, the reader, as in
// 0x006d7c70; the string is one of bytes, by its empty string (0x007b4be4) and its copy loop.
// FUNCTION: STARFLEETOP 0x006d9740
int WONAPI::GetCertOp::fn_006d9740( fn_006e19b0_object& reader )
{
	unsigned short size = reader.fn_006e19c0();
	fn_006ee740_result result = field_e0.fn_006ee740( (const unsigned char*)reader.fn_006e1700( size ), size );
	if( !result.m00 )
		return 100052;
	WONAPI::fn_006e16c0_object inner( (const void*)result.m00->m08, result.m00->m0c );
	const unsigned char* data = (const unsigned char*)reinterpret_cast< fn_006e19b0_object& >( inner ).fn_006e1700( 16 );
	std::basic_string<unsigned char>& seed = reinterpret_cast< std::basic_string<unsigned char>& >( field_11a0 );
	seed.assign( data, 16 );
	reinterpret_cast< fn_006d5c50_owner* >( field_dc.get() )->fn_006d6410( seed.c_str() );
	return 100053;
}

#include "unsorted/WONAPI__AuthPubKeyBlock.h"

extern fn_006eed00_Object g_00c7ed90;

// Takes the reply apart: a block of public keys, which is offered the global key, after the first
// step, and otherwise the answer to the second or the third.
// HYPOTHESIS: fn_006e19b0_object is the reader, as in 0x006d9740; fn_006d43f0_object is the block's
// class and fn_006efb00_object the global's; the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006d9870
int WONAPI::GetCertOp::fn_006d9870()
{
	fn_006d4b60_ref< fn_006d43f0_block >& reply = reinterpret_cast< fn_006d4b60_ref< fn_006d43f0_block >& >( field_d8 );
	WONAPI::fn_006e16c0_object buffer( reply.get() ? reply.get()->data() : 0, reply.get() ? reply.get()->size() : 0 );
	fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
	unsigned char service = reader.fn_006e19b0();
	short type = reader.fn_006e19c0();
	short message = reader.fn_006e19c0();
	if( service != 5 || type != 12 )
		return 100052;
	if( field_11c4 == 1 )
	{
		if( message != 2 )
			return 100052;
		int status = reader.fn_006e19c0();
		if( status < 0 )
			return 100052;
		unsigned short size = reader.fn_006e19c0();
		field_1194.set( reinterpret_cast< fn_0046de63_Object* >(
			new WONAPI::AuthPubKeyBlock( reader.fn_006e1700( size ), size ) ) );
		// HYPOTHESIS: 0x006d76e0 returns a bool: the original tests al. Its claim says int.
		return (unsigned char)reinterpret_cast< fn_006d43f0_object* >( field_1194.get() )->fn_006d76e0(
			reinterpret_cast< fn_006efb00_object* >( &g_00c7ed90 ) ) ? 100053 : 100052;
	}
	if( message == 6 )
		return fn_006d8bc0( reader );
	if( message == 4 )
	{
		if( field_11c4 != 2 )
			return 100061;
		return fn_006d9740( reader );
	}
	return 100052;
}

#include "unsorted/fn_006d9a90_object.h"
// The two classes that stood here are in the header above; the blank lines keep this unit's line numbers.







































// FUNCTION: STARFLEETOP 0x006d9a90
fn_006d9a90_object::fn_006d9a90_object()
{
	fn_006d9b10();
	field_2171 = true;
}

// FUNCTION: STARFLEETOP 0x006d9b10
void fn_006d9a90_object::fn_006d9b10()
{
	field_217c = 0;
}

// MATCH-ONLY: nothing, for 0x006d9b20. VC6 shares its limit on inlining among the calls still to
// come; two more of them after the first certificate make it call the release of the block there and
// after the length, and expand it in the other places, as the original does.
inline void fn_006d9b20_nothing()
{
}

// Takes a message apart: a keyed block, which holds the key of the object at +0x10bc behind its
// length, and then a certificate, of the kind the flag at +0x2171 says.
// FUNCTION: STARFLEETOP 0x006d9b20
int fn_006d9a90_object::fn_006d9b20( fn_006e19b0_object& reader, tRef_006e15b0& param_2 )
{
	unsigned short size = reader.fn_006e19c0();
	WONAPI::SmartPtr< fn_006ef570_block > block = field_00->field_18.fn_006ef570( reader.fn_006e1700( size ), size );
	if( !block.get() )
		return 100020;
	const char* data = block.get()->data();
	unsigned short length = data[ 0 ] | ( data[ 1 ] << 8 );
	if( length > (unsigned long)block.get()->field_0c - 2 )
		return 100021;
	field_08.fn_006eead0( 8 );
	if( !field_10bc.fn_006ed560( (const unsigned char*)( block.get() ? block.get()->data() : 0 ) + 2, length ) )
		return 100022;
	unsigned short certificateSize = reader.fn_006e19c0();
	if( field_2171 )
	{
		field_2174 = new WONAPI::Auth2Certificate( reader.fn_006e1700( certificateSize ), certificateSize );
		if( !field_2174.certificate()->field_18 )
			return 100023;
	}
	else
	{
		fn_006d9b20_nothing();
		fn_006d9b20_nothing();
		field_2174 = new WONAPI::AuthCertificate( reader.fn_006e1700( certificateSize ), certificateSize );
		if( !field_2174.certificate()->field_18 )
			return 100023;
	}
	if( !field_00->fn_006d7350( field_2174.certificate() ) )
		return 100024;
	return fn_006d9e60( param_2 );
}

#define TREF_006E15B0_EXPANDED
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_006ef120_object.h"

// Makes the answer: two numbers and then the keys of both keyed objects, the second one's behind its
// length, run through the key of the certificate.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed. The keyed objects' strings are ones of bytes, by their
// empty string (0x007b4be4).
// FUNCTION: STARFLEETOP 0x006d9e60
int fn_006d9a90_object::fn_006d9e60( tRef_006e15b0& message )
{
	field_217c = 2;
	WONAPI::WriteBuffer buffer( field_2170 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3430( 203 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3430( 52 );

	WONAPI::WriteBuffer inner( 0 );
	const std::basic_string<unsigned char>& second = reinterpret_cast< const std::basic_string<unsigned char>& >( field_10bc.m1058 );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e3420( second.size() );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e33b0( second.c_str(), second.size() );
	const std::basic_string<unsigned char>& first = reinterpret_cast< const std::basic_string<unsigned char>& >( field_08.m1058 );
	reinterpret_cast< tObject_006e3240& >( inner ).FUN_006e33b0( first.c_str(), first.size() );

	fn_006ee3d0_result result = reinterpret_cast< fn_006ef120_object* >( field_2174.certificate()->field_20 )->fn_006ef120(
		(const unsigned char*)reinterpret_cast< tObject_006e3240& >( inner ).m10, reinterpret_cast< tObject_006e3240& >( inner ).m0c );
	if( !result.m00 )
		return 100025;
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( result.m00->m0c );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( (const void*)( result.m00 ? result.m00->m08 : 0 ),
		result.m00 ? result.m00->m0c : 0 );
	message = reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570();
	return 0;
}
