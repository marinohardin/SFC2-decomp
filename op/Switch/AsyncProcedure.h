#if !defined( AsyncProcedure_h )
#define AsyncProcedure_h

#include "Common/BaseTypes.h"
#include "Common/Callback.h"
#include "Common/SmartPtr.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: a unit that builds the members of tAsyncProcedure defines ASYNC_PROCEDURE_MEMBERS
// first; the others see padding of the same size, so that they do not pull in <windows.h> with tOptex.
#ifdef ASYNC_PROCEDURE_MEMBERS
#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_007186e0_holder.h"
// MATCH-ONLY: a unit whose destructor expands ~tOptex may name another type of the same size here
// (unsorted/fn_00429a18_guard.h).
#ifndef ASYNC_PROCEDURE_OPTEX
#define ASYNC_PROCEDURE_OPTEX tOptex
#endif
#endif

namespace nDataStore
{
	class tBuffer;
};

namespace nSwitch
{

	class tSwitch;

	// Name from the exe's RTTI (.?AVtAsyncProcedure@nSwitch@@). Layout to 0x44 from the
	// derived procedures, which store their first member there; the base from the constructor
	// (0x007186f0), which calls tRefCount's on the object itself.
	class tAsyncProcedure : public tRefCount
	{
	public:
		// Name from RTTI; declared here so that its own header can define it.
		class tAsyncProcedureException;

		tAsyncProcedure();
		virtual ~tAsyncProcedure();
		void* scalar_deleting_destructor(unsigned char flags);
		// Slots 1 to 5 from the derived procedures' vtables (0x007b4de8): slots 3 and 4 are an
		// empty function the map initialize procedure overrides slot 4 of.
		virtual void vfunction2( int16 param_1, int32 param_2 );
		virtual void vfunction3();
		virtual void vfunction4();
		virtual void vfunction5();
		virtual int32 vfunction6();

		// HYPOTHESIS: registers a callback for a message kind; called with 2 by the client
		// news procedures.
		void fn_00718f10( int32 param_1, tCallback<const nDataStore::tBuffer*>* param_2 );
		void fn_00719050();
		// HYPOTHESIS: called with the value later given to fn_00719580.
		void fn_00719200( int32 param_1 );
		// HYPOTHESIS: takes the kind of a registered callback (0x0057d63c and 0x005a0dc9
		// hand it 10); neither uses a result.
		void fn_00719360( int32 param_1 );
		// 0x00719490 returns the address at +0x3c with a plain ret. The value from
		// 0x00719580 is the next argument of the request constructor.
		int32 fn_00719580( int32 param_1 );
		tAddress* fn_00719490();
#ifdef ASYNC_PROCEDURE_START	// MATCH-ONLY: seen only by the unit that calls it (0x0071aaa0)
		// HYPOTHESIS: 0x00718db0, which tAsyncDataHandler's slot 2 calls on a new procedure with
		// the handler's address and the procedure's identifier.
		void fn_00718db0( tSmartPtr<tAddress> address, int16 id );
#endif

	protected:
#ifdef ASYNC_PROCEDURE_MEMBERS
		ASYNC_PROCEDURE_OPTEX field_08;
#else
		int8u field_08[0x14];
#endif
		// HYPOTHESIS: the switch the procedure sends through (the map initialize procedure
		// calls fn_00714020 on it).
		tSwitch* field_1c;
		// HYPOTHESIS: the types of the members from +0x20 on follow the constructor, which sets
		// them all to zero but +0x34. The destructor deletes the vector's elements through 0x007186e0.
#ifdef ASYNC_PROCEDURE_MEMBERS
		int32 field_20;
		std::vector< fn_007186e0_holder* > field_24;
		bool field_34;
		int32 field_38;
#else
		int8u field_20[0x1c];
#endif
		// HYPOTHESIS: the procedure's own address, handed to the requests it sends (the news
		// flash passes it by value to tGetNewsRequest).
		tSmartPtr<tObject_005d3679> field_3c;
		// HYPOTHESIS: a number 0x0057e0d4 hands to the relay; its meaning is not recovered.
		int16 field_40;
		int8u field_42[0x2];
	};

};

#endif
