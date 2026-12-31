//	WONAPI__ServerOp.h: the lobby service's operation on a server.
// Evidence:  class (RTTI: WONAPI::ServerOp; original file unknown)

#ifndef WONAPI__ServerOp_h
#define WONAPI__ServerOp_h 1

#include "unsorted/WONAPI__AsyncOpWithTracker.h"

// HYPOTHESIS: the bases and members, from the destructor's calls; only the two smart pointers'
// offsets are recovered.
namespace WONAPI { class ServerOp : public WONAPI::AsyncOpWithTracker
	{
	private:
		SmartPtr< fn_0046de63_Object > field_80;
		SmartPtr< fn_0046de63_Object > field_84;
	};
}

#endif	// WONAPI__ServerOp_h
