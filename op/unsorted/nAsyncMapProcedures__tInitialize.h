//	unsorted/nAsyncMapProcedures__tInitialize.h
//
//	nAsyncMapProcedures::tInitialize, the map server's initialize procedure. Its functions are in
//	unsorted/nAsyncMapProcedures__tInitialize_005AD503.cpp and the map procedures' units.
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncMapProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b3f04 replaces the destructor (slot 0, 0x005acd16;
//	the destructor is 0x005acd32) and slot 5 (0x005adca2).

#if !defined( nAsyncMapProcedures__tInitialize_h )
#define nAsyncMapProcedures__tInitialize_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"

// Declared in unsorted/nAsyncMapProcedures__tInitialize_005AD503.cpp: the classes of the two members are not recovered.
class fn_005b76c9_class;
class fn_005adca2_class;

namespace nAsyncMapProcedures { class tInitialize; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncMapProcedures::tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// STARFLEETOP 0x005aca6f: builds the tAsyncProcedure base, stores the first argument at
		// +0x44 and the second at +0x48, validates both (as "ctlr" and "relay") and sets this
		// class's vtable; tMapRelayS's factory 0x005c120e calls it with its +0xd4 and itself.
		// HYPOTHESIS: the parameter types are not recovered.
		tInitialize( void* ctlr, void* relay );
		virtual ~tInitialize();
		virtual void vfunction5();
		// HYPOTHESIS: the callbacks for the messages 0 to 11, which the constructor registers.
		void fn_005acd98( const nDataStore::tBuffer* buffer );
		void fn_005ace51( const nDataStore::tBuffer* buffer );
		void fn_005acebc( const nDataStore::tBuffer* buffer );
		void fn_005acf64( const nDataStore::tBuffer* buffer );
		void fn_005ad2cd( const nDataStore::tBuffer* buffer );
		void fn_005ad450( const nDataStore::tBuffer* buffer );
		void fn_005ad580( const nDataStore::tBuffer* buffer );
		void fn_005ad744( const nDataStore::tBuffer* buffer );
		void fn_005ad831( const nDataStore::tBuffer* buffer );
		void fn_005ad971( const nDataStore::tBuffer* buffer );
		void fn_005ada95( const nDataStore::tBuffer* buffer );
		void fn_005adbfe( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: 0x005ad450 passes the values 0x005b789c and 0x005b78b9 return.
		void fn_005ad503( int32 param_1, int32 param_2 );
		// HYPOTHESIS: 0x005ad831 calls both, with no arguments, once it has a tension matrix.
		void fn_005adb6d();
		void fn_005adcf2();
	protected:
		// +0x44: slot 5 calls 0x005b76c9 on it.
		fn_005b76c9_class* field_44;
		// +0x48: the relay; slot 5 calls its slot 8.
		fn_005adca2_class* fpMyRelay;
		// HYPOTHESIS: member names are not recovered; the types are the ones the destructor
		// (0x005acd32) releases at +0x4c and destroys at +0x50.
		tSmartPtr<tObject_005d3679> field_4c;
		nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse field_50;
		// HYPOTHESIS: two flags; the constructor clears a byte at each.
		bool field_1c8;
		bool field_1c9;
	};

// HYPOTHESIS: 0x1cc bytes, the allocation tMapRelayS makes for the object whose constructor is
// 0x005aca6f (two pointer arguments; the symbol table names it after tInitialize's callback),
// which precedes this class's destructors (unsorted/tMapRelayS_005C11CB.cpp). The class recovery's
// estimate, 0x64, is not used.
typedef char nAsyncMapProcedures_tInitialize_size_is_0x1cc[ sizeof( nAsyncMapProcedures::tInitialize ) == 0x1cc ? 1 : -1 ];

#endif
