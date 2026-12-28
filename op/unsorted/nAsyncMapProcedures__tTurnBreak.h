//	nAsyncMapProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncMapProcedures@@): the map server's turn break
//	procedure. Constructor 0x005b431c, vftable 0x007b4144. Its members are defined in
//	unsorted/nAsyncMapProcedures__tTurnBreak.cpp.
//
#if !defined( nAsyncMapProcedures__tTurnBreak_h )
#define nAsyncMapProcedures__tTurnBreak_h

#pragma once

#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

class tMapRelayS;

// HYPOTHESIS: the owner of 0x005bbbcb, the object at tTurnBreak +0xb0, is not recovered.
class fn_005bbbcb_Object
{
public:
	bool fn_005bbbcb( c_004280f1* param_1 );
	// HYPOTHESIS: the same owner as 0x005bbbcb (its neighbour in the code), called through
	// tTakeCensus +0x44 with that procedure's vector of IDs.
	void fn_005bb86e( std::vector<nDatabase::tID>* param_1 );
};

namespace nAsyncMapProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the map relay (0x005c142b) passes itself and its member at +0xd4.
		tTurnBreak( tMapRelayS* relay, void* ctlr );
		// The callbacks the constructor registers for the messages 1 to 5.
		void fn_005b4520( const nDataStore::tBuffer* buffer );
		void fn_005b45d6( const nDataStore::tBuffer* buffer );
		void fn_005b4830( const nDataStore::tBuffer* buffer );
		void fn_005b4932( const nDataStore::tBuffer* buffer );
		void fn_005b49a3( const nDataStore::tBuffer* buffer );
		void fn_005b46d2();
		virtual ~tTurnBreak();
		virtual void vfunction5();
		int fn_005b4775( int32u param_1 );
		void fn_005b48c5();
		void fn_005b493a();
		void fn_005b49ab();

	private:
		// HYPOTHESIS: base and member layout inferred from constructor 0x005b431c,
		// vtable 0x007b4144 and the 0xf4-byte object size.
		tMapRelayS* field_44;
		tSmartPtr<tObject_005d3679> field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		tPoliticalTensionMatrix field_50;
		fn_005bbbcb_Object* field_b0;
		// The announcement, which the constructor builds in place (0x0054f40b).
		nStoredProcedureArguments::tTurnAnnouncement field_b4_object;
		// MATCH-ONLY: the announcement's address under the name 0x005b49ab casts to a pointer;
		// takes no space. With &field_b4 in that body the member can have the name itself.
		char* field_b4_address() { return (char*)&field_b4_object; }
		__declspec( property( get = field_b4_address ) ) char* field_b4;
	};
}

// 0xf4: what the map relay's factory (0x005c142b) allocates.
typedef char nAsyncMapProcedures_tTurnBreak_size_is_0xf4[ sizeof( nAsyncMapProcedures::tTurnBreak ) == 0xf4 ? 1 : -1 ];

#endif
