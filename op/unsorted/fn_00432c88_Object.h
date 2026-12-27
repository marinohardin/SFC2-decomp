//	fn_00432c88_Object.h: the GUID class 0x00432c88 constructs.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00432c88_Object_h
#define fn_00432c88_Object_h 1

#include <windows.h>
#include <string.h>
#include "Tiger/tstring.h"	// fn_eInlineTwin

extern const GUID g_007bb028;	// HYPOTHESIS: the null GUID

// HYPOTHESIS: a GUID whose first four bytes can also hold a number; the class and its name are
// not known.
class fn_00432c88_Object
{
public:
	fn_00432c88_Object( GUID aGuid = g_007bb028, unsigned long aNumber = 0 );
	// MATCH-ONLY: the original expands the constructor in 0x00432dca and calls its out-of-line copy
	// (0x00432c88) from 0x00432a9e; this build cannot do both with one constructor.
	inline fn_00432c88_Object( fn_eInlineTwin, GUID aGuid = g_007bb028, unsigned long aNumber = 0 );

	// HYPOTHESIS: 0x00432a9e and 0x00432cea copy the id out of a session record as a plain GUID.
	operator const GUID &() const { return m_0; }

	GUID	m_0;
};

#ifdef fn_00432c88_Object_INLINE_TWIN
// MATCH-ONLY: the inline twin of the constructor 0x00432c88, for the units that expand it
// (0x00432dca, 0x0060f950, 0x006185e0) and define this switch above the include.
inline fn_00432c88_Object::fn_00432c88_Object( fn_eInlineTwin, GUID aGuid, unsigned long aNumber )
	: m_0( g_007bb028 )
{
	m_0.Data1 = 0;
	if( memcmp( &aGuid, &g_007bb028, sizeof( GUID ) ) )
	{
		m_0 = aGuid;
	}
	if( aNumber )
	{
		m_0.Data1 = aNumber;
	}
}
#endif

#endif	// fn_00432c88_Object_h
