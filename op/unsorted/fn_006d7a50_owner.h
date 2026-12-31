//	fn_006d7a50_owner.h: the session that keys its messages (STARFLEETOP 0x006d7a50, 0x006d7c70).

#ifndef fn_006d7a50_owner_h
#define fn_006d7a50_owner_h 1

#include "unsorted/fn_006ed560_object.h"

class tRef_006e15b0;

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

#endif
