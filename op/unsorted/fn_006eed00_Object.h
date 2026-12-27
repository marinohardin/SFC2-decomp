#ifndef fn_006eed00_Object_h
#define fn_006eed00_Object_h 1

#include "unsorted/WONAPI__BigInteger.h"
#include "unsorted/fn_006f1ae0_object.h"

// HYPOTHESIS: an unnamed 0x1c0-byte class: six big integers behind a 0x006f1ae0 object, filled from
// a block of DER-encoded data by 0x006eee10 or 0x006eefc0 and destroyed by 0x006d56b0.
class fn_006eed00_Object
{
public:
	fn_006eed00_Object();
	// MATCH-ONLY: the size and the flag are default arguments so that the global g_00c7ed90 can be
	// written without a parameter list, the form tools/manifest.py reads; the call is the same.
	fn_006eed00_Object( const unsigned char * data, int size = 0x331, bool flag = false );
	~fn_006eed00_Object();
	void fn_006eede0();
	void fn_006eee10( const unsigned char * data, int size );
	void fn_006eefc0( const unsigned char * data, int size );

	fn_006f1ae0_object	m_0x00;
	WONAPI::BigInteger	m_0xd8;
	WONAPI::BigInteger	m_0xf8;
	WONAPI::BigInteger	m_0x118;
	WONAPI::BigInteger	m_0x138;
	WONAPI::BigInteger	m_0x158;
	WONAPI::BigInteger	m_0x178;
	char	pad198[0x28];
};

#endif	// fn_006eed00_Object_h
