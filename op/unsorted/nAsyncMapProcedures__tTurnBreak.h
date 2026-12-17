//	nAsyncMapProcedures__tTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtTurnBreak@nAsyncMapProcedures@@): the map server's turn break
//	procedure. Constructor 0x005b4368, vftable 0x007b4144. Its members are defined in
//	unsorted/nAsyncMapProcedures__tTurnBreak.cpp.
//
#if !defined( nAsyncMapProcedures__tTurnBreak_h )
#define nAsyncMapProcedures__tTurnBreak_h

#pragma once

#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/c_00546027.h"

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
		void fn_005b46d2();
		int fn_005b4775( int32u param_1 );
		void fn_005b48c5();
		void fn_005b493a();
		void fn_005b49ab();

	private:
		// HYPOTHESIS: base and member layout inferred from constructor 0x005b4368,
		// vtable 0x007b4144 and the 0xc4-byte object size.
		char field_44[0x08];
		tSmartPtr<tObject_005d3679> field_4c;
		tPoliticalTensionMatrix field_50;
		fn_005bbbcb_Object* field_b0;
		// HYPOTHESIS: a turn announcement, as at +0x9c of the economy server's tTurnBreak.
		char field_b4[0x10];
	};
}

// HYPOTHESIS: 0xc4 from the constructor's member offsets only.
typedef char nAsyncMapProcedures_tTurnBreak_size_is_0xc4[ sizeof( nAsyncMapProcedures::tTurnBreak ) == 0xc4 ? 1 : -1 ];

#endif
