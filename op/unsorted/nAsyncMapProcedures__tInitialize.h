//	unsorted/nAsyncMapProcedures__tInitialize.h
//
//	nAsyncMapProcedures::tInitialize, the map server's initialize procedure. Its functions are in
//	unsorted/fn_005AD503.cpp and the map procedures' units.
//
//	Name from the exe's RTTI (.?AVtInitialize@nAsyncMapProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b3f04 replaces the destructor (slot 0, 0x005acd16;
//	the destructor is 0x005acd32) and slot 5 (0x005adca2).

#if !defined( nAsyncMapProcedures__tInitialize_h )
#define nAsyncMapProcedures__tInitialize_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"

// Declared in unsorted/fn_005AD503.cpp: the classes of the two members are not recovered.
class fn_005b76c9_class;
class fn_005adca2_class;

namespace nAsyncMapProcedures { class tInitialize; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncMapProcedures::tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		// STARFLEETOP 0x005aca6f: builds the tAsyncProcedure base, stores the first argument at
		// +0x44 and the second at +0x48, validates both (the second as "relay") and sets this
		// class's vtable; tMapRelayS's factory 0x005c120e calls it with its +0xd4 and itself.
		// HYPOTHESIS: the parameter types are not recovered.
		tInitialize( void* p44, void* pMyRelay );
		virtual ~tInitialize();
		virtual void vfunction5();
		// HYPOTHESIS: a message callback of this class, as 0x0059c6b4 is of the score procedures'
		// tInitialize; it follows this class's destructor in the exe.
		void fn_005acd98( const nDataStore::tBuffer* buffer );
	protected:
		// +0x44: slot 5 calls 0x005b76c9 on it.
		fn_005b76c9_class* field_44;
		// +0x48: the relay; slot 5 calls its slot 8.
		fn_005adca2_class* fpMyRelay;
		// HYPOTHESIS: not recovered; the destructor (0x005acd32) has an exception frame, so a
		// member with a destructor lies here.
		int8u field_4c[0x1cc - 0x4c];
	};

// HYPOTHESIS: 0x1cc bytes, the allocation tMapRelayS makes for the object whose constructor is
// 0x005aca6f (two pointer arguments; the symbol table names it after tInitialize's callback),
// which precedes this class's destructors (unsorted/fn_005C1000.cpp). The class recovery's
// estimate, 0x64, is not used.
typedef char nAsyncMapProcedures_tInitialize_size_is_0x1cc[ sizeof( nAsyncMapProcedures::tInitialize ) == 0x1cc ? 1 : -1 ];

#endif
