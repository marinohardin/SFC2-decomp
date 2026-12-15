//	unsorted/tVerification.h
//
//	tVerification, a streamable the client security initialize procedure holds. Its functions
//	are in unsorted/tVerification.cpp.
//
//	Name from the exe's RTTI (.?AVtVerification@@, derived from nDataStore::tStreamable). Its
//	vtable 0x007b1ec4 holds the scalar deleting destructor (0x0055fb62) and the two streaming
//	slots, StreamOut (0x005d09d7) and StreamIn (0x005d09e9); the constructors are 0x0055fae0 and
//	0x005d0933, the destructor 0x005d098d.

#if !defined( tVerification_h )
#define tVerification_h

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"

// 0x424 bytes: the distance between the two members of the client security initialize procedure
// (nAsyncClientSecurityProcedures::tInitialize) that follow its base.
class tVerification : public nDataStore::tStreamable
{
public:
	virtual ~tVerification();

	// Both hand the member at +0x0c and the stream to one routine (0x005d1101 out, 0x005d115f in).
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

protected:
	// HYPOTHESIS: one member of 0x418 bytes, which the two routines stream; its type is not
	// recovered.
	int8u field_0c[0x424 - 0xc];
};

typedef char tVerification_size_is_0x424[sizeof(tVerification) == 0x424 ? 1 : -1];

#endif
