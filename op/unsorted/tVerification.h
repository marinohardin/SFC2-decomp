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
#include "Common/Crypto/CRC32.h"
#include <map>

// 0x424 bytes: the distance between the two members of the client security initialize procedure
// (nAsyncClientSecurityProcedures::tInitialize) that follow its base.
class tVerification : public nDataStore::tStreamable
{
public:
	tVerification();
	tVerification( const tVerification& other );
	virtual ~tVerification();

	// Both hand the member at +0x0c and the stream to one routine (0x005d1101 out, 0x005d115f in).
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

protected:
	// The constructor 0x005d0933 builds +0x0c with std::map<int, int>'s _Tree::_Init (0x0055fd14)
	// and +0x20 with tCRC32's constructor; the destructor 0x005d098d destroys them in reverse.
	// HYPOTHESIS: the names; no evidence gives them.
	std::map<int, int> field_0c;
	tCRC32 field_20;
};

typedef char tVerification_size_is_0x424[sizeof(tVerification) == 0x424 ? 1 : -1];

// Stream the map out and in; defined in unsorted/fn_005D1000.cpp's range.
// HYPOTHESIS: the parameter types, from the two calls here.
void fn_005d1101( nDataStore::tOutput& output, const std::map<int, int>& map );
void fn_005d115f( nDataStore::tInput& input, std::map<int, int>& map );

#endif
