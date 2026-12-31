//	WONAPI__ServerOp.h: WONAPI::ServerOp.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__ServerOp_h
#define WONAPI__ServerOp_h 1

#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#ifdef WONAPI_SERVERREQUESTOP_EXPANDED
#include "unsorted/tElement_006dbc40.h"
#endif

// HYPOTHESIS: the bases and members, from the destructor's calls; only the two smart pointers'
// offsets are recovered.
namespace WONAPI { class ServerOp : public WONAPI::AsyncOpWithTracker
	{
#ifdef WONAPI_SERVEROP_DTOR_DECLARED	// MATCH-ONLY: for a unit that calls the implicit destructor 0x005d90a4
	public:
		virtual ~ServerOp();
#endif
#ifdef WONAPI_SERVEROP_CONSTRUCTOR_DECLARED	// MATCH-ONLY: for the unit of WONAPI::PeerAuthOp's constructor
	public:
		ServerOp();	// 0x006de820

	protected:
#else

	private:
#endif
#ifdef WONAPI_SERVERREQUESTOP_EXPANDED	// MATCH-ONLY: the same pointers, by the destructor the library's code calls (0x006dbc40)
		tElement_006dbc40 field_80;
		tElement_006dbc40 field_84;
#else
		SmartPtr< fn_0046de63_Object > field_80;
		SmartPtr< fn_0046de63_Object > field_84;
#endif
	};
}

#endif	// WONAPI__ServerOp_h
