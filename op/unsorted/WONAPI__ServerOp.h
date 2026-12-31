//	WONAPI__ServerOp.h: WONAPI::ServerOp.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__ServerOp_h
#define WONAPI__ServerOp_h 1

#include "unsorted/WONAPI__AsyncOpWithTracker.h"

// HYPOTHESIS: the bases and members, from the destructor's calls; only the two smart pointers'
// offsets are recovered.
namespace WONAPI { class ServerOp : public WONAPI::AsyncOpWithTracker
	{
#ifdef WONAPI_SERVEROP_DTOR_DECLARED	// MATCH-ONLY: for a unit that calls the implicit destructor 0x005d90a4
	public:
		virtual ~ServerOp();
#endif

	private:
		SmartPtr< fn_0046de63_Object > field_80;
		SmartPtr< fn_0046de63_Object > field_84;
	};
}

#endif	// WONAPI__ServerOp_h
