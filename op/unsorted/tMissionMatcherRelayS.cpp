// Unit:      unsorted/tMissionMatcherRelayS.cpp
// Functions: 0x005861fe to 0x00586301, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"
#include "unsorted/fn_0058642c_owner.h"

namespace nSwitch { class tAsyncProcedure; }

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Name from the exe's RTTI (.?AVtMissionMatcherRelayS@@).
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly: 0x005862e3 calls the
// virtual at +0x1c on its own object and releases the result through a tRefCount at +0xc, as
// tDataHandler's slot 7 returns it.
class tMissionMatcherRelayS : public nSwitch::tDataHandler
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	void fn_005862e3();

	// 0x0058629d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// 0x00586301, in the place of tDataHandler's slot 4.
	virtual void	fn_slot4( void );
	// HYPOTHESIS: the table at 0x007b30f0 has three slots after the base's destructor; 0x0058629d
	// calls the last, at +0x34. 0x00586301 calls the first, at +0x2c, with an index and a
	// callback, as nSwitch::tAsyncDataHandler's slot 11 takes them. The signatures of the other
	// two are not recovered.
	virtual void	fn_slot11( int32u arg, tCallback<nSwitch::tAsyncProcedure**>* callback );
	virtual void	fn_slot12( void );
	virtual void	fn_slot13( void );

protected:
	// +0xb4: not recovered.
	int32u			f_b4;
	// +0xb8: the optex slot 3 holds around its call.
	tOptex			f_b8;
};

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x0058629d
bool tMissionMatcherRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &f_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005862e3
void tMissionMatcherRelayS::fn_005862e3()
{
	fn_slot7();
}

// HYPOTHESIS: the methods registered below belong to this class. They are declared on
// fn_0058642c_owner, whose optex is at the same +0xb8, each with the type of the procedure it
// builds, so each is cast to the callback's member type.
typedef tMemberCallback<tMissionMatcherRelayS,nSwitch::tAsyncProcedure**> tMissionMatcherRelayS_callback;
typedef void (tMissionMatcherRelayS::*tMissionMatcherRelayS_member)( nSwitch::tAsyncProcedure** result );

// FUNCTION: STARFLEETOP 0x00586301
void tMissionMatcherRelayS::fn_slot4( void )
{
	tOptex::tGuard guard( &f_b8 );

	fn_slot11( 1, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_00586496 ) ) );
	fn_slot11( 0, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_0058642c ) ) );
	fn_slot11( 2, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_00586503 ) ) );
	fn_slot11( 3, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_00586570 ) ) );
	fn_slot11( 4, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_005865dd ) ) );
	fn_slot11( 5, new tMissionMatcherRelayS_callback( this, reinterpret_cast<tMissionMatcherRelayS_member>( &fn_0058642c_owner::fn_0058664a ) ) );
	guard.Leave();
}
