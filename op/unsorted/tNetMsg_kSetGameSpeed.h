//	tNetMsg_kSetGameSpeed.h
//
//	The network message that sets the game speed.
//
#if !defined( tNetMsg_kSetGameSpeed_h )
#define tNetMsg_kSetGameSpeed_h

#include "Source/network/NetMsgClass.h"

// The game speed message: vftable and RTTI name tNetMsg_kSetGameSpeed; slot 55 stores the
// new speed after the vftable.
struct tNetMsg_kSetGameSpeed: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	float fSpeed;	// HYPOTHESIS: name
};

typedef char tNetMsg_kSetGameSpeed_size_is_0x8[ sizeof( tNetMsg_kSetGameSpeed ) == 0x8 ? 1 : -1 ];

#endif
