// Unit:      unsorted/fn_006D9000.cpp
// Functions: 0x006d96e0 to 0x006d9e60, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define FN_006EE3D0_RESULT_EXPANDED
#define FN_0046DE63_EXPANDED	// MATCH-ONLY: 0x006d9b20 expands the release in some places and calls it in others
#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/fn_006d5c50_owner.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/fn_006ed560_object.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/WONAPI__AuthCertificate.h"
#include "unsorted/fn_006d7360_owner.h"
#include "unsorted/fn_006e7f40_object.h"
#include "unsorted/fn_006ef570_block.h"

extern const unsigned char g_007b4be4;	// the empty string of the strings of bytes

// Takes the answer to the second step apart: the seed for the third, of sixteen bytes, which also
// goes to the front of the owner's list of blocks.
// HYPOTHESIS: WONAPI::fn_006e16c0_object and fn_006e19b0_object are one class, the reader, as in
// 0x006d7c70; the string is one of bytes, by its empty string (0x007b4be4) and its copy loop.
// HYPOTHESIS: not exact in the order of three instructions only: where the string is tested for its
// empty form, the original pops edi, tests the pointer and then loads the empty string's address;
// here the load comes first and the pop last.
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
	// MATCH-ONLY: the string's c_str() written out: the original keeps the pointer and the result in
	// two registers, the library's own in one.
	const unsigned char* bytes = &g_007b4be4;
	const unsigned char* held = static_cast< const std::basic_string<unsigned char>& >( seed ).begin();
	if( held )
		bytes = held;
	reinterpret_cast< fn_006d5c50_owner* >( field_dc.get() )->fn_006d6410( bytes );
	return 100053;
}

// HYPOTHESIS: a counted pointer that starts empty; only its destructor makes the frame.
class fn_006d9a90_ref
{
public:
	fn_006d9a90_ref() : m00( 0 ) {}
	~fn_006d9a90_ref();
	// HYPOTHESIS: field_00 below points at the class of 0x006d7360, by its member at +0x18 and the
	// function next to that one; field_2174 at a certificate.
	fn_006d7360_owner* operator->() const { return static_cast< fn_006d7360_owner* >( m00 ); }
	WONAPI::AuthCertificateBase* certificate() const { return static_cast< WONAPI::AuthCertificateBase* >( m00 ); }
	fn_006d9a90_ref& operator=( WONAPI::AuthCertificateBase* object )
	{
		reinterpret_cast< fn_006e7f40_object* >( this )->fn_006e7f40( object );
		return *this;
	}

	void* m00;
};

class tRef_006e15b0;

// HYPOTHESIS: an object with two of the keyed objects; its name and the members' are unknown.
class fn_006d9a90_object
{
public:
	fn_006d9a90_object();
	void fn_006d9b10();
	int fn_006d9b20( fn_006e19b0_object& reader, tRef_006e15b0& param_2 );
	int fn_006d9e60( tRef_006e15b0& message );

	fn_006d9a90_ref field_00;
	char m_04[ 0x4 ];
	fn_006ed560_object field_08;
	fn_006ed560_object field_10bc;
	unsigned char field_2170;	// the size of the length in front of a message
	bool field_2171;
	fn_006d9a90_ref field_2174;
	fn_006d9a90_ref field_2178;
	int field_217c;	// HYPOTHESIS: the step the object is at
};

// FUNCTION: STARFLEETOP 0x006d9a90
fn_006d9a90_object::fn_006d9a90_object()
{
	fn_006d9b10();
	field_2171 = true;
}

// MATCH-ONLY: nothing, for 0x006d9b20. VC6 shares its limit on inlining among the calls still to
// come; two more of them after the first certificate make it call the release of the block there and
// after the length, and expand it in the other places, as the original does.
inline void fn_006d9b20_nothing()
{
}

// Takes a message apart: a keyed block, which holds the key of the object at +0x10bc behind its
// length, and then a certificate, of the kind the flag at +0x2171 says.
// HYPOTHESIS: not exact by the order of two instructions: the original pushes esi before it moves
// this into ebx, here after, as in 0x006d73b0 and 0x006d7a50.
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
