#if !defined( AsyncProcedure_h )
#define AsyncProcedure_h

#include "Common/BaseTypes.h"
#include "Common/Callback.h"
#include "unsorted/tAddressMgr.h"

namespace nDataStore
{
	class tBuffer;
};

namespace nSwitch
{

	class tSwitch;

	// Name from the exe's RTTI (.?AVtAsyncProcedure@nSwitch@@). Layout to 0x44 from the
	// derived procedures, which store their first member there.
	class tAsyncProcedure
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
		// HYPOTHESIS: takes the kind of a registered callback (0x0057d63c hands it 10); that
		// caller uses no result.
		void fn_00719360( int32 param_1 );
		// 0x00719490 returns the address at +0x3c with a plain ret. The value from
		// 0x00719580 is the next argument of the request constructor.
		int32 fn_00719580( int32 param_1 );
		tAddress* fn_00719490();
		// HYPOTHESIS: 0x005a0dc9 calls it on its own this with the message kind of the reply it
		// asks for; the return type is not recovered.
		void fn_00719360( int32 param_1 );

	protected:
		int8u field_04[0x18];
		// HYPOTHESIS: the switch the procedure sends through (the map initialize procedure
		// calls fn_00714020 on it).
		tSwitch* field_1c;
		int8u field_20[0x1c];
		// HYPOTHESIS: the procedure's own address, handed to the requests it sends (the news
		// flash passes it by value to tGetNewsRequest).
		tSmartPtr<tObject_005d3679> field_3c;
		// HYPOTHESIS: a number 0x0057e0d4 hands to the relay; its meaning is not recovered.
		int16 field_40;
		int8u field_42[0x2];
	};

};

#endif
