//	WONAPI__QueueSocket.h: the socket a tWONInterSwitchConnection holds.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__QueueSocket_h
#define WONAPI__QueueSocket_h 1

#include "unsorted/fn_005d913f_object.h"

// Name from the exe's RTTI, vftable 0x007b9d24; 0x005d7616 and 0x005d77d2 allocate 0x70 bytes.
// HYPOTHESIS: the base, whose first dword is then the vftable pointer: the counted pointer's
// assignment (0x005d91cc) takes the socket. The type of the constructor's parameter is a guess.
namespace WONAPI { class QueueSocket : public fn_0046de63_object
	{
	public:
		QueueSocket( long param_1 );	// 0x006cf830

	private:
		char field_10[ 0x70 - 0x10 ];
	};
}

#endif
