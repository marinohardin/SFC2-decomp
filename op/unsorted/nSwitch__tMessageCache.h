//	nSwitch__tMessageCache.h: name from the RTTI; original file unknown.

#ifndef nSwitch__tMessageCache_h
#define nSwitch__tMessageCache_h 1

#include <vector>

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/DataHandler.h"

// HYPOTHESIS: a message the cache keeps, 0x20 bytes: whether it has an object, the flags it is
// sent with, and the object, whose class is not recovered (0x00728f60 sends it on).
struct fn_0072dd20_entry
{
	bool	field_00;
	int32	field_04;
	int8u	field_08[0x20 - 0x08];
};

// HYPOTHESIS: only the members the rebuilt functions need. The base is the class the directory's
// slot 28 (0x00728f60) casts from; slots 0 to 10 are its.
namespace nSwitch { class tMessageCache : public tDataHandler
	{
	public:
		virtual ~tMessageCache();
		tMessageCache* scalar_deleting_destructor( unsigned char flags );

		// Slot 11 (+0x2c): takes the address that replaced the one the messages were sent to.
		virtual void	fn_slot11( tConstSmartPtr<tAddress> address );

		// 0x0072dd20: locks the messages and returns the access pointer.
		tSingleAccessWrapper< std::vector< fn_0072dd20_entry > >::iPtr	fn_0072dd20();
	};

};

#endif	// nSwitch__tMessageCache_h
