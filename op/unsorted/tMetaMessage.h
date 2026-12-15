//	unsorted/tMetaMessage.h
//
//	tMetaMessage, a message the metaclient's messenger relays. Its functions are in
//	unsorted/tMetaMessage.cpp and unsorted/nStoredProcedureArguments__tRelayMessageRequest.cpp.
//
//	Name from the exe's RTTI (.?AVtMetaMessage@@, derived from nDataStore::tStreamable). Its vtable
//	0x007b1e54 holds the deleting destructor (0x0055f602), StreamOut (0x005cf44d) and StreamIn
//	(0x005cf473); the constructors are 0x0055f567, 0x005cf379 and 0x005cf3ca, the destructor
//	0x0055f61e.

#if !defined( tMetaMessage_h )
#define tMetaMessage_h

#include <string>
#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

class tMetaMessage : public nDataStore::tStreamable
{
public:
	tMetaMessage();
	virtual ~tMetaMessage();

	// Both stream the string at +0x0c (the out-of-line string operators 0x0042a116 and
	// 0x0042a397), the streamable at +0x1c (the tStreamable operators) and the word at +0x2c
	// (0x00535919, 0x00535998), in that order.
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	// HYPOTHESIS: the names are not recovered.
	std::string		field_0c;
	// HYPOTHESIS: a tID: a 0x10-byte streamable fits exactly between +0x1c and +0x2c; only the
	// two streaming functions confirm it.
	nDatabase::tID	field_1c;
	// HYPOTHESIS: written as an unsigned long and read as a long.
	int32			field_2c;
};

// 0x30 bytes: the word at +0x2c is the last member the streaming functions use.
typedef char tMetaMessage_size_is_0x30[sizeof(tMetaMessage) == 0x30 ? 1 : -1];

#endif
