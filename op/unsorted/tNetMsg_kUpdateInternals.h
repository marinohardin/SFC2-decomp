#ifndef TNETMSG_KUPDATEINTERNALS_H
#define TNETMSG_KUPDATEINTERNALS_H

#include "Source/network/NetMsgClass.h"
#include "unsorted/sfcstreams.h"

struct tNetMsg_kUpdateInternals: public tNetMsg
{
	tNetMsg_kUpdateInternals();
	virtual ~tNetMsg_kUpdateInternals();
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: the stream member at +8 is torn down by tSFCStream::fn_0040d692
	int fField04;
	tSFCStream fStream;
	// HYPOTHESIS: the memory the stream works on.
	unsigned char field_0x24[0x1e0];
};

// Inline: 0x00449c58 has it expanded.
inline tNetMsg_kUpdateInternals::tNetMsg_kUpdateInternals()
	: fStream( field_0x24, sizeof( field_0x24 ) )
{
}

// Inline: 0x00449c58 and 0x00449f5f have it expanded.
// FUNCTION: STARFLEETOP 0x004197fb
inline tNetMsg_kUpdateInternals::~tNetMsg_kUpdateInternals()
{
	fStream.fn_0040d692();
}

#endif
