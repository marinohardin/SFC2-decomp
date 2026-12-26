//	fn_006141b0_class.h: the class whose destructor is STARFLEETOP 0x006141b0.

#ifndef fn_006141b0_class_h
#define fn_006141b0_class_h

#include "unsorted/fn_0060f640_str.h"

#ifdef fn_006141b0_class_RECORD
#include <string.h>

// HYPOTHESIS: the members from +0x20 on are an object of their own with an inline constructor, as
// the second object pointer 0x00614120 keeps shows.
class fn_006141b0_class_record
{
public:
	fn_006141b0_class_record()
	{
		m04 = false;
		m00 = 0;
		m14 = 0;
		m18 = 0;
		m08.fn_0060f810( "" );
		memset( m1c, 0, sizeof( m1c ) );
	}

	int				m00;
	bool			m04;
	fn_0060f640_str	m08;
	int				m14;
	int				m18;
	char			m1c[6];
};
#endif

// HYPOTHESIS: a class with three of the short strings; the symbol table calls it twVolume, a name
// another class in Tiger/tFSSession.h has. The other members are not recovered.
// HYPOTHESIS: 0x00614120, just before the destructor, is its constructor; the member 0x0060f950
// builds with it at +0xd8 has room for 0x44 bytes.
class fn_006141b0_class
{
public:
	fn_006141b0_class();	// 0x00614120
	~fn_006141b0_class();

	int				m00;
	fn_0060f640_str	m04;
	fn_0060f640_str	m10;
	int				m1c;
#ifdef fn_006141b0_class_RECORD	// MATCH-ONLY: for 0x00614120; the others name the members directly
	fn_006141b0_class_record	m20;
#else
	int				m20;
	bool			m24;
	fn_0060f640_str	m28;
	int				m34;
	int				m38;
	char			m3c[6];	// HYPOTHESIS: 0x006111e0 copies six bytes
#endif
};

#endif // fn_006141b0_class_h
