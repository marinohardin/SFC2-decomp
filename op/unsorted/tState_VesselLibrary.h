//	tState_VesselLibrary.h: tState_Namespace_VesselLibrary::tState_VesselLibrary, the vessel library's state.
// Evidence:  class (RTTI; the original file is unknown); two units define its members.

#ifndef tState_VesselLibrary_h
#define tState_VesselLibrary_h 1

#include <string>

#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tShipUI.h"
#include "unsorted/fn_005d97a8_object.h"
#include "unsorted/fn_005717f7_vector.h"

// RTTI and vtable 0x0079ff44 identify the derived state. The constructor at
// 0x0048a64f calls tGameState::tGameState and initializes through +0x1160.
// Only the fields used by the recovered helpers are declared here.
namespace tState_Namespace_VesselLibrary { class tState_VesselLibrary : public tGameState
{
public:
	virtual bool vfunction2();	// slot 1
	virtual void vfunction3();	// slot 2
	virtual bool vfunction4();	// slot 3
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15( c_0046aa10_message *msg );	// slot 14
	// HYPOTHESIS: a member of this state: it binds the tValue<long> at +0x2c and lies just before
	// the state's own functions.
	void fn_0048964e();
	// HYPOTHESIS: shows the text of the race at +0x44.
	void fn_00489825();
	void fn_00489946();
	void fn_00489973();
	int fn_004899d0( int control );
	// HYPOTHESIS: shows the ship type of this name.
	void fn_004899fb( std::string name );
	// HYPOTHESIS: lists the ship types of this hull class (the word at +0x28).
	void fn_00489bd9( int hull );
	// HYPOTHESIS: members of this state: vfunction3 calls them with this. The argument types are
	// the words it pushes (the first two read a byte), and 0x0048a38f answers in al.
	void fn_00489fc4( unsigned char tries );
	void fn_0048a0bd( unsigned char tries );
	void fn_0048a344( int control );
	bool fn_0048a38f();
	// HYPOTHESIS: members of this state: vfunction2 calls both with this and no argument.
	void fn_0048a3e8();
	void fn_0048a517();
	// HYPOTHESIS: see its definition.
	bool fn_0048a52c( int filter );
	// HYPOTHESIS: the parameter types and bool return are inferred from the index comparison at +0x44 and the result in AL.
	bool fn_0048a1b4( long value, int filter );
	void fn_0048a55f( int value );
	// HYPOTHESIS: a member of this state, as its neighbours: it does not read this.
	char fn_0048a2b1( void *entry );

private:
	// 0x00489946 sets the name passed to the control helpers.
	const char *m_0c;
	// 0x0048a5ea destroys the four members with destructors.
	fn_005d97a8_object m_10;
	int m_24;	// what 0x0046a5cd returned when the controls were bound
	int m_28;	// the shown ship type's word at +0x10
	// 0x0048a64f constructs tValueBase at +0x2c and installs the tValue<long> vtable.
	tValue<long> m_2c;
	tShipUI m_48;
	bool m_114c;
	int m_1150;	// HYPOTHESIS: the race to go back to (0x004899fb changes it), or -2
	// HYPOTHESIS: a vector of pointers: destroyed through 0x00571a7a.
	fn_005717f7_vector m_1154;
	// MATCH-ONLY: 0x0048964e stores this byte, which is the flag at +0x1100 of m_48; the
	// property keeps that function's text.
	__declspec( property( put = fn_set_1148 ) ) bool m_1148;	// set once the controls are bound
	void fn_set_1148( bool value ) { m_48.m_1100 = value; }
};
}

#endif	// tState_VesselLibrary_h
