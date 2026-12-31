#ifndef fn_006f1ae0_object_h
#define fn_006f1ae0_object_h 1

// MATCH-ONLY: the switch of unsorted/fn_006ed560_object.h, for the same string members.
#ifdef FN_006ED560_OBJECT_FN_005DA180_STRING
#include "unsorted/fn_005da180_string.h"
#else
#include <string>
#endif
#include "unsorted/fn_006f0760_object.h"

#ifdef FN_006EED00_OBJECT_DTOR_EXPANDED
// MATCH-ONLY: the first string, whose _Tidy the compiler takes for one that can throw: 0x006d73f0 ends
// the unwind state before the three strings on both of its paths, and sets none between them.
struct fn_006f1ae0_first
{
	~fn_006f1ae0_first() { reinterpret_cast< fn_006f0760_bytes* >( this )->_TidyThrowing(); }

	char m_00[ sizeof( fn_006f0760_bytes ) ];
};
#endif

// HYPOTHESIS: an object 0x006eead0 builds to fill a byte string (0x006f1d30) that it then uses as
// a key; 0xd8 bytes, with three strings that its destructor releases, the second one inside the
// digest. Its name is not known.
class fn_006f1ae0_object
{
public:
	fn_006f1ae0_object();
	void dc_AddSeed( const std::basic_string<unsigned char>& bytes );	// HYPOTHESIS: the parameter
	void dc_FillWithDigestBytes( std::basic_string<unsigned char>& bytes );
	std::basic_string<char> fn_006f20b0( __int64 value );	// HYPOTHESIS: a string made from the number

#ifdef FN_006EED00_OBJECT_DTOR_EXPANDED	// MATCH-ONLY: see fn_006f0760_object.h
	fn_006f1ae0_first m_0x00;
	fn_006f0760_object m_0x10;
	fn_006f0760_bytes m_0xb8;
#else
	std::basic_string<unsigned char> m_0x00;
	fn_006f0760_object m_0x10;
	std::basic_string<unsigned char> m_0xb8;
#endif
	int m_0xc8;	// the next byte of m_0xb8
	__int64 m_0xd0;	// a count, one more each time m_0xb8 is filled
};

#endif	// fn_006f1ae0_object_h
