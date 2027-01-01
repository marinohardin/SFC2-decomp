//	WONAPI__ServerOp.h: the lobby service's operation on a server.
// Evidence:  class (RTTI: WONAPI::ServerOp; original file unknown)

#ifndef WONAPI__ServerOp_h
#define WONAPI__ServerOp_h 1

#include "unsorted/WONAPI__AsyncOpWithTracker.h"
#ifdef WONAPI_SERVERREQUESTOP_EXPANDED
#include "unsorted/tElement_006dbc40.h"
#endif

// HYPOTHESIS: the bases and members, from the destructor's calls and the constructor's stores; what
// the members mean is not known.
namespace WONAPI { class ServerOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		ServerOp();	// 0x006de820
#ifdef WONAPI_SERVEROP_DTOR_DECLARED	// MATCH-ONLY: for a unit that calls 0x005d90a4 and does not expand it
		virtual ~ServerOp();
#endif

	protected:
#ifdef WONAPI_SERVERREQUESTOP_EXPANDED	// MATCH-ONLY: the same pointers, by the destructor the library's code calls (0x006dbc40)
		tElement_006dbc40 field_80;
		tElement_006dbc40 field_84;
#else
		SmartPtr< fn_0046de63_Object > field_80;
		SmartPtr< fn_0046de63_Object > field_84;
#endif
		long field_88;
		char field_8c;	// a byte, by 0x006db340 and 0x006e4d30
		char field_8d[ 0x90 - 0x8d ];
		unsigned long field_90;
		unsigned long field_94;
		unsigned long field_98;
	};
}

#endif	// WONAPI__ServerOp_h
