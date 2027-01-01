//	fn_00612a20_class.h: the class whose destructor is STARFLEETOP 0x00612a20.

#ifndef fn_00612a20_class_h
#define fn_00612a20_class_h 1

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00432c88_Object.h"

// HYPOTHESIS: a player or group of the session, with a virtual destructor and two of the short
// strings; its name is not recovered. 0x006111e0 builds one of 0x60 bytes for each session record
// (fn_006141b0_class), whose members the types follow. tNetControl.cpp reads the same record as
// c_0043127f_src.
class fn_00612a20_class
{
public:
	// Expanded in 0x006111e0, 0x00615520, 0x0061a6f0 and 0x0061b050, the places that use it; defined below.
	fn_00612a20_class( unsigned __int64 id, const fn_0060f640_str& name, const fn_0060f640_str& other,
		int a, int b, int c, bool d, GUID guid, long e, long f, const char* data );
#ifdef fn_00612a20_class_DEFAULT_CONSTRUCTOR
	// Expanded in 0x0061b050 only; defined below for the unit that sets the switch.
	fn_00612a20_class();
#endif
	virtual ~fn_00612a20_class();
#ifdef fn_00612a20_class_DELETING_DESTRUCTOR
	fn_00612a20_class* fn_00612a00( unsigned char flags );	// MATCH-ONLY: for 0x00612a00
#endif

	char				m08[6];	// the class is aligned to 8, so that the vtable pointer takes 8 bytes
	fn_0060f640_str		m10;
	int					m1c;
	bool				m20;
	fn_00432c88_Object	m24;
	unsigned __int64	m38;	// HYPOTHESIS: the record's 4-byte id, stored with a zero high half
	fn_0060f640_str		m40;
	int					m4c;
	int					m50;
	long				m54;
	long				m58;
};

#ifdef fn_00612a20_class_CONSTRUCTOR
// MATCH-ONLY: for the units that expand the constructor (0x006111e0, 0x00615520, 0x0061a6f0,
// 0x0061b050), which define this switch and fn_00432c88_Object_INLINE_TWIN above the include.
#include <string.h>
#include "unsorted/Integer.h"

inline fn_00612a20_class::fn_00612a20_class( unsigned __int64 id, const fn_0060f640_str& name, const fn_0060f640_str& other,
	int a, int b, int c, bool d, GUID guid, long e, long f, const char* data )
	: m24( fn_kInlineTwin )
{
	if ( data )
		memcpy( m08, data, sizeof( m08 ) );
	m38 = id;
	// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
	*(CryptoPP::Integer*)&m10 = *(const CryptoPP::Integer*)&name;
	*(CryptoPP::Integer*)&m40 = *(const CryptoPP::Integer*)&other;
	m4c = a;
	m50 = b;
	m1c = c;
	m20 = d;
	m24.m_0 = guid;
	m54 = e;
	m58 = f;
}
#endif

#ifdef fn_00612a20_class_DEFAULT_CONSTRUCTOR
inline fn_00612a20_class::fn_00612a20_class()
	: m24( fn_kInlineTwin )
{
	m38 = 0;
	m10.fn_0060f810( 0 );
	m40.fn_0060f810( 0 );
	m4c = 0;
	m50 = 0;
	m1c = 0;
	m20 = false;
	m54 = 0;
	m58 = 0;
}
#endif

#ifdef fn_00612a20_class_INLINE_DESTRUCTOR
// MATCH-ONLY: for the units that expand the destructor (0x00615520, 0x0061a6f0, 0x0061b050) and the
// one that holds its out-of-line copy; the others only call it.
// FUNCTION: STARFLEETOP 0x00612a20
__forceinline fn_00612a20_class::~fn_00612a20_class() {}
#endif

#endif	// fn_00612a20_class_h
