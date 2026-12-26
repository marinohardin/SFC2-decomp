//	fn_005cefe0_owner.h
//
//	The sender of the messages 0x005cef7e and 0x005cefe0 hand to the message relay.
//
#if !defined( fn_005cefe0_owner_h )
#define fn_005cefe0_owner_h

#include <string>
#include "Common/Database/DatabaseID.h"

class tMetaMessage;

// HYPOTHESIS: the owner is unknown; only its two functions below are known.
class fn_005cefe0_owner
{
public:
	fn_005cefe0_owner& fn_005cef7e( const std::string& text, const nDatabase::tID& id, int32 value, int32 flags );
	void fn_005cefe0( const tMetaMessage& message );
};

#endif
