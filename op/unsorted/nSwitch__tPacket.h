//	nSwitch__tPacket.h: nSwitch::tPacket, what the object directory hands to a data handler.
//	Its members are defined in unsorted/nSwitch__tPacket.cpp; the original's header is not recovered.

#ifndef nSwitch__tPacket_h
#define nSwitch__tPacket_h 1

#include "Common/BaseTypes.h"
#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the base and the two members with destructors are the ones 0x007270e0 destroys, at
// +0, +8 and +0x54; what lies between them is not known. The class declares no destructor: the
// original's stores no vftable of its own.
namespace nSwitch { class tPacket : public tRefCount
{
public:
	// HYPOTHESIS: the parameter names; the third may be null.
	tPacket( const tAddress& address, int32 param_2, const nDataStore::tBuffer* buffer );
	tPacket* scalar_deleting_destructor( unsigned char flags );

	// The assertion texts of 0x00729480 call this member fAddress and read it from outside the class.
	tAddress field_8;
	// HYPOTHESIS: public too; tSwitchDirectory::fn_00720250 hands both to a connection.
	int32 field_50;
	nDataStore::tBuffer field_54;

protected:
	bool field_6c;	// true when the constructor was given a buffer to copy
}; }

#endif	// nSwitch__tPacket_h
