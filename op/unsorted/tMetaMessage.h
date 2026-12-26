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
	tMetaMessage( const tMetaMessage& other );
	// HYPOTHESIS: the fourth argument (ret 0x10) is never read; its type is not known.
	tMetaMessage( const std::string& text, const nDatabase::tID& id, int32 value, int32 unused );
	// The destructor (0x0055f61e) is the compiler's own: it stores no vftable.
	// HYPOTHESIS: the compiler's copy assignment (0x005ce8ca), written out so that it can carry
	// its address.
	tMetaMessage& operator=( const tMetaMessage& other );
	// HYPOTHESIS: stores the current time at +0x30.
	void fn_005cf49a();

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
	// HYPOTHESIS: two words the copy constructor (0x0055f567) copies after +0x2c; the streaming
	// functions do not use them.
	int32			field_30;
	int32			field_34;
};

// 0x38 bytes: the copy constructor's last copied word is at +0x34.
typedef char tMetaMessage_size_is_0x38[sizeof(tMetaMessage) == 0x38 ? 1 : -1];

#endif
