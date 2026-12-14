//	Switch/AsyncDataHandler.h
//
//	nSwitch::tAsyncDataHandler, the base of tRelay. The units are Switch/AsyncDataHandler.cpp
//	(assertion path) and the class's others in unsorted/.
//
//	HYPOTHESIS: the original's header is not recovered. The class is named by the exe's RTTI
//	(.?AVtAsyncDataHandler@nSwitch@@), its base by the RTTI hierarchy and the destructor
//	(STARFLEETOP 0x0071b5c0 ends in tDataHandler's), its size (0xb8) by the class recovery, and
//	the slots below by its vtable at 0x007bb770, which keeps tDataHandler's slots 0 to 3 and 6
//	to 9.

#if !defined( AsyncDataHandler_h )
#define AsyncDataHandler_h

#include "Common/Callback.h"
#include "Switch/DataHandler.h"

namespace nSwitch { class tAsyncProcedure; }

namespace nSwitch { class tAsyncDataHandler : public tDataHandler
	{
	public:
		// The object the constructor allocates (0x54 bytes, built by 0x0071a490) and the
		// destructor deletes through its slot 0; RTTI names nSwitch::tAsyncDataHandler::tImpl.
		class tImpl;

		tAsyncDataHandler();								// STARFLEETOP 0x0071b530
		virtual ~tAsyncDataHandler();						// STARFLEETOP 0x0071b5c0

		// Slot 4 is the exe's pure-virtual stub in this class's own table (0x00737f86).
		virtual void	fn_slot4( void ) = 0;
		// Slot 5 (0x0071b640): hands both arguments to slot 2 of the object at +0xb4.
		virtual void	fn_slot5( int32u arg1, int32u arg2 );
		// Slot 11 (0x0071b620): hands both arguments to slot 1 of the object at +0xb4.
		// HYPOTHESIS: the argument types are those tMessengerRelayS's call passes.
		virtual void	fn_0071b620( int32u arg, tCallback<tAsyncProcedure**>* callback );
		// Slot 12 (0x0071b660): hands its argument to slot 3 of the object at +0xb4.
		virtual void	fn_0071b660( int32u arg );

	protected:
		// +0xb4: the object above.
		tImpl*	field_b4;
	};

	typedef char tAsyncDataHandler_size_is_0xb8[sizeof(tAsyncDataHandler) == 0xb8 ? 1 : -1];

};

#endif
