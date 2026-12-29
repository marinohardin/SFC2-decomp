// Unit:      unsorted/fn_005ED000.cpp
// Functions: 0x005ed3af to 0x005ed7ac, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientMissionPanelCreator.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/fn_005ed4c3_owner.h"
#include "Common/Thread/AccessPointer.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_004280f1.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00538c23_value.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/nStoredProcedureArguments__tForfeitEvent.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tPanelMgr.h"

class tMatchedMission;
tMatchedMission* fn_005edc3b();
fn_005f745f_object* fn_005f72ab();
void fn_00609ea3();

// MATCH-ONLY: the SDK's inline guard destructor, which Optex.h only declares.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_005EC703.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// HYPOTHESIS: hands the missions offered to the object at +0xd8, each with its name and whether it
// may be chosen (the request's flag allows all of them).
// MATCH-ONLY: the linker folded the selection's two getters with others of the same code; the casts
// reach them under the names the symbol table has: the flag (+0x1c, 0x0051819f) and the name (+0xc,
// 0x0055e60f). 0x00609ea3 is claimed as a free function that takes nothing, but this caller puts the
// panel manager in ecx for it. The name is copied explicitly: without that VC6 swaps ebx and edi.
// FUNCTION: STARFLEETOP 0x005ed3af
void tMetaClientMissionPanel::fn_005ed3af( const std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection >& selections, bool flag )
{
	tOptex::tGuard guard( &field_b8 );
	fn_005ed4d9();
	for( std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection >::const_iterator it = selections.begin(); it != selections.end(); ++it )
	{
		field_d8.fn_005efa6e( std::string( *(const std::string*)( (c_00427db2*)it )->fn_0055e60f() ), flag || ( (tAIHETOfficer*)it )->fn_0051819f() );
	}
	field_154 = flag;
	if( flag && selections.size() > 0 )
		( (void (__fastcall *)( fn_0060a54d_class* ))fn_00609ea3 )( fn_00607d61() );
	guard.Leave();
}

// HYPOTHESIS: this, 0x005ed4d9 and 0x005ed6d1 are tMetaClientMissionPanel's, from the offsets they
// use (+0xb8, +0xd8, +0x154, +0x158, +0x1a4).
// FUNCTION: STARFLEETOP 0x005ed469
void tMetaClientMissionPanel::fn_005ed469( nSwitch::tAddress address, int32u param_2 )
{
	// MATCH-ONLY: 0x00716ff0, the address's assignment as far as known, under the one declaration
	// it has.
	reinterpret_cast<fn_00727690_objm30*>( &field_158 )->fn_00716ff0( reinterpret_cast<int>( &address ) );
	field_1a0 = param_2;
}

// FUNCTION: STARFLEETOP 0x005ed4ad
bool fn_005ed4ad_object::fn_005ed4ad()
{
	return ( (fn_005ef938_object*)( (char*)this + 0xd8 ) )->fn_005ef99f();
}

// FUNCTION: STARFLEETOP 0x005ed4b8
bool fn_005ed4ad_object::fn_005ed4b8()
{
	return ( (fn_005ef938_object*)( (char*)this + 0xd8 ) )->fn_005efa59();
}

// FUNCTION: STARFLEETOP 0x005ed4c3
char fn_005ed4c3_owner::fn_005ed4c3()
{
	return m_154;
}

// The class is in unsorted/fn_005ed4ca_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005ed4ca_owner.h"








// FUNCTION: STARFLEETOP 0x005ed4ca
char fn_005ed4ca_owner::fn_005ed4ca()
{
	return m_1a4;
}

// The class is in unsorted/fn_005ed4d1_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005ed4d1_owner.h"








// FUNCTION: STARFLEETOP 0x005ed4d1
void fn_005ed4d1_owner::fn_005ed4d1()
{
	m_1a4 = 0;
}

// FUNCTION: STARFLEETOP 0x005ed4d9
void tMetaClientMissionPanel::fn_005ed4d9()
{
	field_d8.fn_005ef969();
	field_154 = false;
	field_1a4 = false;
}

// FUNCTION: STARFLEETOP 0x005ed4f7
void tMetaClientPanel::fn_slot18()
{
	field_b8.Enter();
	field_b8.Leave();
}

// HYPOTHESIS: the object is the mission panel; tPanelMgr names it separately. Answers the missions
// offered with the one chosen (-1 for none) and the character's database identifier.
// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005ed50e
void fn_005ed4ad_object::fn_005ed50e( int param_1, bool param_2 )
{
	tMetaClientMissionPanel* self = reinterpret_cast<tMetaClientMissionPanel*>( this );
	tOptex::tGuard guard( &self->field_b8 );
	{
		fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
		nStoredProcedureArguments::tChooseMissionRequest::tChooseMissionResponse response( param_1, character->FUN_0042a9ba(), param_2, 0 );
		if( !self->field_d8.fn_005ef99f() )
		{
			if( param_1 != -1 && param_2 )
				tThreadPool::Instance()->SetMemoryChecking( true );
			self->fn_005ed4d9();
			self->field_1a4 = param_2;
			if( self->field_158.fn_00717a90() )
				( (nSwitch::tSwitch*)self->field_cc )->fn_00714020( &self->field_158, self->field_1a0, &response );
			else
				( (nSwitch::tSwitch*)self->field_cc )->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 3, &response );
			if( param_1 != -1 && param_2 )
			{
				// MATCH-ONLY: 0x005f7635 is claimed with an int parameter; the original builds
				// the one-word value in the argument's place.
				typedef void (fn_005f745f_object::*tPut)( fn_00538c23_value );
				( fn_005f72ab()->*(tPut)&fn_005f745f_object::FUN_005f7635 )( 1 );
				( (fn_005ee1f6_owner*)fn_005edc3b() )->fn_005ef111( 1 );
			}
		}
		else if( !param_2 )
		{
			( (nSwitch::tSwitch*)self->field_cc )->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 3, &response );
		}
	}
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005ed6d1
void tMetaClientMissionPanel::fn_005ed6d1()
{
	tOptex::tGuard guard( &field_b8 );
	fn_005ed4d9();
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005ed715
void tMetaClientMissionPanel::fn_005ed715( nDatabase::tID id )
{
	nStoredProcedureArguments::tForfeitEvent event( id, -1, -1 );
	( (nSwitch::tSwitch*)field_cc )->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 4, &event );
}

// FUNCTION: STARFLEETOP 0x005ed7ac
template<> const char* std::string::c_str() const
{
	return _Ptr != 0 ? _Ptr : _Nullstr();
}

// MATCH-ONLY: take the address so VC6 emits the inline member in this unit.
const char* (std::string::*g_005ed7ac)() const = &std::string::c_str;
