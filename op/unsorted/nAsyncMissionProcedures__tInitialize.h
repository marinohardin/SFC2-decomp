//	nAsyncMissionProcedures__tInitialize.h
//
//	The destructor is in unsorted/nAsyncMissionProcedures__tInitialize.cpp. 0x0058642c allocates
//	0x54 bytes for one; unsorted/fn_0058642C.cpp has fn_0057bbb4_callback in its place.
//
#if !defined( nAsyncMissionProcedures__tInitialize_h )
#define nAsyncMissionProcedures__tInitialize_h

#include "Switch/AsyncProcedure.h"

class tMissionMatcherCtlrS;
class tMissionMatcherRelayS;

// Name from the exe's RTTI (.?AVtInitialize@nAsyncMissionProcedures@@).
namespace nAsyncMissionProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// HYPOTHESIS: the callback for the campaign info the procedure asks for.
		void fn_0057be8d( const nDataStore::tBuffer* buffer );
	protected:
		// HYPOTHESIS: the two classes, by the functions 0x0057be8d calls on them.
		tMissionMatcherCtlrS* field_44;
		tMissionMatcherRelayS* field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		// HYPOTHESIS: a number 0x0057be8d hands to the controller.
		int32 field_50;
	};
}

typedef char nAsyncMissionProcedures_tInitialize_size_is_0x54[ sizeof( nAsyncMissionProcedures::tInitialize ) == 0x54 ? 1 : -1 ];

#endif
