#ifndef fn_006eed00_Object_h
#define fn_006eed00_Object_h 1

#include "unsorted/WONAPI__BigInteger.h"
#include "unsorted/fn_006f1ae0_object.h"

// HYPOTHESIS: an unnamed 0x1a8-byte class: six big integers behind a 0x006f1ae0 object, filled from
// a block of DER-encoded data by 0x006eee10 or 0x006eefc0 and destroyed by 0x006d56b0.
class fn_006eed00_Object
{
public:
	fn_006eed00_Object();
	// MATCH-ONLY: the size and the flag are default arguments so that the global g_00c7ed90 can be
	// written without a parameter list, the form tools/manifest.py reads; the call is the same.
	fn_006eed00_Object( const unsigned char * data, int size = 0x331, bool flag = false );
#ifdef FN_006EED00_DESTRUCTOR_INLINE
	// MATCH-ONLY: 0x006d5690 jumps to 0x006d56b0, claimed as the destructor of tElement_006d56b0.
	~fn_006eed00_Object() { reinterpret_cast< tElement_006d56b0* >( this )->~tElement_006d56b0(); }
#elif !defined( FN_006EED00_OBJECT_DTOR_EXPANDED )	// MATCH-ONLY: 0x006d73f0 expands the destructor
	~fn_006eed00_Object();
#endif
	void fn_006eede0();
	bool fn_006eee10( const unsigned char * data, int size );
	bool fn_006eefc0( const unsigned char * data, int size );
	bool fn_006ef9c0( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value );
	bool fn_006efe20( const WONAPI::BigInteger& value, WONAPI::BigInteger* result );
	bool fn_006efff0( const WONAPI::BigInteger& first, const WONAPI::BigInteger& second, WONAPI::BigInteger& result );
	bool fn_006f00d0( const WONAPI::BigInteger& value, const WONAPI::BigInteger& first, const WONAPI::BigInteger& second );

#ifdef FN_006EED00_DESTRUCTOR_INLINE
	// MATCH-ONLY: the bytes only: members with destructors of their own would be destroyed a second time
	// after the call above, and the compiler would not expand it.
	__int64	m_0x00[ 0x1a8 / 8 ];
#else
	fn_006f1ae0_object	m_0x00;
	WONAPI::BigInteger	m_0xd8;
	WONAPI::BigInteger	m_0xf8;
	WONAPI::BigInteger	m_0x118;
	WONAPI::BigInteger	m_0x138;
	WONAPI::BigInteger	m_0x158;
	WONAPI::BigInteger	m_0x178;
	int		m_0x198;	// what 0x006ed400 stores beside its result for m_0xd8
	int		m_0x19c;	// the whole bytes in m_0xd8
	bool	m_0x1a0;	// set by 0x006eee10 only
	bool	m_0x1a1;	// set once the integers are read
	char	pad1a2[0x6];	// the certificate that holds one at +0x20 ends at +0x1c8
#endif
};

#endif	// fn_006eed00_Object_h
