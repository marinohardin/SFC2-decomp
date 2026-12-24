//	tState_VesselLibrary.h: tState_Namespace_VesselLibrary::tState_VesselLibrary, the vessel library's state.
// Evidence:  class (RTTI; the original file is unknown); two units define its members.

#ifndef tState_VesselLibrary_h
#define tState_VesselLibrary_h 1

#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tValueBase.h"

// RTTI and vtable 0x0079ff44 identify the derived state. The constructor at
// 0x0048a64f calls tGameState::tGameState and initializes through +0x1160.
// Only the fields used by the recovered helpers are declared here.
namespace tState_Namespace_VesselLibrary { class tState_VesselLibrary : public tGameState
{
public:
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15( c_0046aa10_message *msg );	// slot 14
	// HYPOTHESIS: a member of this state: it binds the tValue<long> at +0x2c and lies just before
	// the state's own functions.
	void fn_0048964e();
	void fn_00489946();
	void fn_00489973();
	int fn_004899d0( int control );
	// HYPOTHESIS: the parameter types and bool return are inferred from the index comparison at +0x44 and the result in AL.
	bool fn_0048a1b4( long value, int filter );
	void fn_0048a55f( int value );

private:
	// 0x00489946 sets the name passed to the control helpers.
	const char *m_0c;
	char m_pad_10[0x24 - 0x10];
	int m_24;	// what 0x0046a5cd returned when the controls were bound
	char m_pad_28[0x2c - 0x28];
	// 0x0048a64f constructs tValueBase at +0x2c and installs the tValue<long> vtable.
	tValue<long> m_2c;
	char m_pad_48[0x1148 - 0x48];
	bool m_1148;	// set once the controls are bound
	char m_pad_1149[0x1164 - 0x1149];
};
}

#endif	// tState_VesselLibrary_h
