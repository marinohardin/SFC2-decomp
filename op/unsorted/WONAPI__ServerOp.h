//	WONAPI__ServerOp.h: the lobby service's operation on a server.
// Evidence:  class (RTTI: WONAPI::ServerOp; original file unknown)

#ifndef WONAPI__ServerOp_h
#define WONAPI__ServerOp_h 1

#include "unsorted/WONAPI__AsyncOpWithTracker.h"

// HYPOTHESIS: the bases and members, from the destructor's calls and the constructor's stores; what
// the members mean is not known.
namespace WONAPI { class ServerOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		ServerOp();	// 0x006de820

	private:
		SmartPtr< fn_0046de63_Object > field_80;
		SmartPtr< fn_0046de63_Object > field_84;
		long field_88;
		long field_8c;
		unsigned long field_90;
		unsigned long field_94;
		unsigned long field_98;
	};
}

#endif	// WONAPI__ServerOp_h
