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
// HYPOTHESIS: the destructor (0x0072db80) destroys a tBuffer at +8.
// MATCH-ONLY: only the units of that destructor and of the constructor (0x0072d4e0) declare the
// buffer; 0x00728f60 reads the bytes as the object.
struct fn_0072dd20_entry
{
#ifdef FN_0072DD20_ENTRY_CONSTRUCTOR	// MATCH-ONLY: set by the constructor's unit alone
	fn_0072dd20_entry( int32 param_1, const nDataStore::tBuffer* buffer );	// 0x0072d4e0
#endif
	bool	field_00;
	int32	field_04;
#ifdef FN_0072DD20_ENTRY_BUFFER
	nDataStore::tBuffer	field_08;
#else
	int8u	field_08[0x20 - 0x08];
#endif
};

// MATCH-ONLY: the unit of the destructor (0x0072d800), which expands ~tOptex for one member, names
// another type of the same size here (unsorted/fn_00429a18_guard.h).
#ifndef MESSAGE_CACHE_OPTEX
#define MESSAGE_CACHE_OPTEX tOptex
#endif
// MATCH-ONLY: that unit also names the smart pointer at +0xe0. As the pointer, it swaps two
// instructions of the constructor (0x0072d730), which sees the same four bytes.
#ifndef MESSAGE_CACHE_ADDRESS
#define MESSAGE_CACHE_ADDRESS int32
#endif

// HYPOTHESIS: only the members the rebuilt functions need. The base is the class the directory's
// slot 28 (0x00728f60) casts from; slots 0 to 10 are its.
namespace nSwitch { class tMessageCache : public tDataHandler
	{
	public:
		// HYPOTHESIS: 0x0072d730, called on the 0xe4 bytes the directory's slot 27 (0x00729c00)
		// allocates.
		tMessageCache();
		virtual ~tMessageCache();
		tMessageCache* scalar_deleting_destructor( unsigned char flags );

		// HYPOTHESIS: slot 5, pure in the base, is filled here, as the directory's slot 27
		// allocates this class.
		virtual void	fn_slot5( int32u arg1, int32u arg2 );

		// Slot 11 (+0x2c): takes the address that replaced the one the messages were sent to.
		virtual void	fn_slot11( tConstSmartPtr<tAddress> address );

		// 0x0072dd20: locks the messages and returns the access pointer.
		tSingleAccessWrapper< std::vector< fn_0072dd20_entry > >::iPtr	fn_0072dd20();

	protected:
		// The members as the constructor builds them; the size is the allocation's (0x00729c1b).
		// +0xe0 is the address that replaced the one the messages were sent to: the destructor
		// releases it and slot 5 sends to it. HYPOTHESIS: tSmartPtr or its base.
		MESSAGE_CACHE_OPTEX	fb4;	// held while 0x0072dd20 locks the messages
		tSingleAccessWrapper< std::vector< fn_0072dd20_entry > >	fc8;
		MESSAGE_CACHE_ADDRESS	fe0;
	};

};

#endif	// nSwitch__tMessageCache_h
