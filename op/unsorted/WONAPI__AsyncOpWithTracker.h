//	WONAPI__AsyncOpWithTracker.h: WONAPI::AsyncOpWithTracker.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__AsyncOpWithTracker_h
#define WONAPI__AsyncOpWithTracker_h 1

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_005d9200_object.h"

#include "unsorted/fn_005d90f6_section.h"
#ifdef WONAPI_SERVERREQUESTOP_EXPANDED
#include "unsorted/fn_006e4af0_object.h"
#endif
#ifdef WONAPI_HTTPGETOP_MEMBERS
#include "unsorted/fn_006e58a0_tracker.h"
#endif


// HYPOTHESIS: the member at +0x3c: the section and the trees it guards.
class fn_005d90f6_tracker
{
public:
	fn_005d90f6_section field_00;
	fn_005d9200_object field_18;
};

// The class declares no destructor: the original's stores no vftable.
namespace WONAPI { class AsyncOpWithTracker : public WONAPI::AsyncOp
	{
#ifdef WONAPI_TRACKER_DTOR_DECLARED	// MATCH-ONLY: for a unit that calls 0x005d90f6 and does not expand it
	public:
		virtual ~AsyncOpWithTracker();
#endif
	public:
		class TrackerCompletion;	// defined in fn_006E1000.cpp
		void fn_006e1580();	// HYPOTHESIS: slot 3 of the vtable, declared as a plain member
	protected:
#ifdef WONAPI_SERVERREQUESTOP_EXPANDED	// MATCH-ONLY: unsorted/fn_006E4000.cpp alone: the library's copy of the member's destructor
		fn_006e4af0_object field_3c;
#elif defined( WONAPI_HTTPGETOP_MEMBERS )	// MATCH-ONLY: unsorted/fn_006E5000.cpp alone: 0x006e58a0 makes the member
		fn_006e58a0_tracker field_3c;
#else
		fn_005d90f6_tracker field_3c;
#endif
#ifndef WONAPI_HTTPGETOP_MEMBERS	// the member above ends with it there
		// HYPOTHESIS: a member without a destructor; WONAPI::ServerOp's own members start at +0x80.
		void* field_7c;
#endif
	};
}

#endif	// WONAPI__AsyncOpWithTracker_h
