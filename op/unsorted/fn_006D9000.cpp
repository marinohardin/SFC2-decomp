// Unit:      unsorted/fn_006D9000.cpp
// Functions: 0x006d96e0 to 0x006d9e60, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define FN_006EE3D0_RESULT_EXPANDED
#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/fn_006d5c50_owner.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/fn_006ed560_object.h"
#include "unsorted/WONAPI__SocketOp.h"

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

	void* m00;
};

// HYPOTHESIS: an object with two of the keyed objects; its name and the members' are unknown.
class fn_006d9a90_object
{
public:
	fn_006d9a90_object();
	void fn_006d9b10();

	fn_006d9a90_ref field_00;
	char m_04[ 0x4 ];
	fn_006ed560_object field_08;
	fn_006ed560_object field_10bc;
	char m_2170;
	bool field_2171;
	fn_006d9a90_ref field_2174;
	fn_006d9a90_ref field_2178;
};

// FUNCTION: STARFLEETOP 0x006d9a90
fn_006d9a90_object::fn_006d9a90_object()
{
	fn_006d9b10();
	field_2171 = true;
}
