//	fn_00722760_scalar.h: the shutdown mode's scalar, whose SetVal is 0x00722760.

#ifndef fn_00722760_scalar_h
#define fn_00722760_scalar_h 1

#include "Common/Thread/Thread.h"
#include "Switch/SwitchDirectory.h"

// MATCH-ONLY: the scalar's assignment with its SetVal (0x00722760) kept a call, which VC6 would
// expand here.
class fn_00722760_scalar : public tInterlockedScalar< nSwitch::tSwitchDirectory::eShutdownMode >
{
public:
	// MATCH-ONLY: a stand-in for tInterlockedType<long>'s SetVal (0x00722760, claimed in
	// unsorted/fn_00722000.cpp), whose body the original shares with this instance; calling that name
	// directly costs the match of 0x0071f1d0.
	nSwitch::tSwitchDirectory::eShutdownMode fn_00722760( const nSwitch::tSwitchDirectory::eShutdownMode& newValue );
	void Set( nSwitch::tSwitchDirectory::eShutdownMode value )
	{
		tResourceGuard::tGuard guard( fResourceGuard );
		fn_00722760( value );
	}
	// MATCH-ONLY: the scalar's conversion to its value, a call (0x007226f0) in 0x0071f3b0.
	nSwitch::tSwitchDirectory::eShutdownMode fn_007226f0() const;
	// MATCH-ONLY: the scalar's postfix step with the same SetVal, for 0x0071f640.
	__forceinline long Step()
	{
		tResourceGuard::tGuard guard( fResourceGuard );
		long prevValue = GetVal();
		fn_00722760( (nSwitch::tSwitchDirectory::eShutdownMode)( prevValue + 1 ) );
		return prevValue;
	}
};

#endif	// fn_00722760_scalar_h
