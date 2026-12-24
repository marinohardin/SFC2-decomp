//	tNetMsg_kCreateShipFromSpec.h: tNetMsg_kCreateShipFromSpec, the network message that creates a
//	ship.
// Evidence:  class (RTTI: base tNetMsg, vftable 0x0079e0c0; original file unknown)

#ifndef tNetMsg_kCreateShipFromSpec_h
#define tNetMsg_kCreateShipFromSpec_h 1

#include "Source/network/NetMsgClass.h"
#include "Tiger/tvectormath.h"
#include "Tiger/tstring.h"
#include "unsorted/sfcstreams.h"

// mGetMap (0x0044f936) returns the map at 0x00841b48, whose entries are (size, offset): 12@0x4,
// 12@0x10, 2@0x1c, 4@0x20, 1@0x40, 1@0x41, 4@0x44, 4@0x48, 4@0x274, 4@0x278, 4@0x27c, a single-byte
// string at 0x74, a stream at 0x24 and a tString at 0x4c. What most fields mean is not known.
// MATCH-ONLY: the message's stream with the destructor the original expands here; tSFCStream
// declares none, and its other users call fn_0040d692 themselves.
struct tNetMsg_kCreateShipFromSpec_stream : public tSFCStream
{
	tNetMsg_kCreateShipFromSpec_stream(unsigned char *buffer, long size) : tSFCStream(buffer, size) {}
	~tNetMsg_kCreateShipFromSpec_stream() { fn_0040d692(); }
};

struct tNetMsg_kCreateShipFromSpec: public tNetMsg
{
	// body at 0x0044f88f: builds the stream on the last 0x1e0 bytes of field_0x74, clears
	// field_0x40, field_0x41, field_0x44, field_0x48 and field_0x27c and sets field_0x274 to -2.
	tNetMsg_kCreateShipFromSpec();
	// The copy constructor (0x004598d4) builds the members and then copies through 0x0045993d.
	tNetMsg_kCreateShipFromSpec(const tNetMsg_kCreateShipFromSpec &aOther);
	// HYPOTHESIS: the class's operator=; it returns this and leaves field_0x278 out.
	tNetMsg_kCreateShipFromSpec &fn_0045993d(const tNetMsg_kCreateShipFromSpec &aOther);
	// Destroys the tString, then the stream (0x0044f8fa stores the vftable first).
#ifdef CREATE_SHIP_INLINE_DTOR	// MATCH-ONLY: 0x0045c2be has it expanded
	~tNetMsg_kCreateShipFromSpec() {}
#else
	~tNetMsg_kCreateShipFromSpec();
#endif
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	// HYPOTHESIS: two positions; 0x0045b30b copies the first to the ship and passes the second's
	// difference from it on as a heading.
	tPoint3 field_0x4;
	tPoint3 field_0x10;
	short field_0x1c;
	// The ID of the new ship (0x0045b30b stores it in the entity's fID).
	int field_0x20;
	tNetMsg_kCreateShipFromSpec_stream field_0x24;
	unsigned char field_0x40;
	unsigned char field_0x41;
	int field_0x44;
	int field_0x48;
	tString field_0x4c;
	// The senders copy a name of up to 0x20 bytes here, and the stream writes from +0x94 on.
	char field_0x74[0x200];
	int field_0x274;
	int field_0x278;
	int field_0x27c;
};

// The last entry of the map ends at 0x280.
typedef char tNetMsg_kCreateShipFromSpec_size_is_0x280[sizeof(tNetMsg_kCreateShipFromSpec) == 0x280 ? 1 : -1];

#endif	// tNetMsg_kCreateShipFromSpec_h
