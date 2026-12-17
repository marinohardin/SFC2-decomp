#include <string>

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the class of the members below is not identified (no name or vftable is tied
// to them). It may be tMatchedMission, whose 0x005ee5d4 (hypothesised) follows in this page.
// Only the offsets they use are laid out; member names and types are not recovered. That the
// members from 0x005ee872 on belong to it rests on the optex and the offsets fitting.
class fn_005ee1f6_owner
{
public:
	unsigned char fn_005ee1f6();
	unsigned char fn_005ee289();
	unsigned char* fn_005ee30a();
	unsigned char fn_005ee872();
	void fn_005eeca9( unsigned char value );
	unsigned char fn_005eecb6();
	void fn_005eed93();

	unsigned char	f_00[ 0x04 ];
	unsigned char	f_04;
	unsigned char	f_05;
	unsigned char	f_06[ 0x44 - 0x06 ];
	unsigned char	f_44;
	unsigned char	f_45[ 0xb4 - 0x45 ];
	unsigned char	f_b4[ 0x14c - 0xb4 ];
	std::string		f_14c;
	unsigned char	f_15c[ 0x198 - 0x15c ];
	unsigned char	f_198;
	tOptex			f_19c;
};

// FUNCTION: STARFLEETOP 0x005ee1f6
unsigned char fn_005ee1f6_owner::fn_005ee1f6()
{
	f_19c.Enter();
	unsigned char result = f_04;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005ee289
unsigned char fn_005ee1f6_owner::fn_005ee289()
{
	f_19c.Enter();
	unsigned char result = f_44;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005ee30a
unsigned char* fn_005ee1f6_owner::fn_005ee30a()
{
	f_19c.Enter();
	unsigned char* result = f_b4;
	f_19c.Leave();
	// MATCH-ONLY: two returns keep the address in a register across Leave (add esi, 0xb4); one
	// return recomputes it after the call. The original's real shape is not recovered.
	if ( result )
		return result;
	return result;
}

// HYPOTHESIS: a __stdcall free function, or a member that does not use this; the type of the
// object whose byte at +0x33 it clears is not identified.
// FUNCTION: STARFLEETOP 0x005ee4bf
void __stdcall fn_005ee4bf( unsigned char* object, bool clear )
{
	if ( object != 0 && clear )
	{
		object[ 0x33 ] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x005ee872
unsigned char fn_005ee1f6_owner::fn_005ee872()
{
	f_19c.Enter();
	unsigned char result = f_05;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005eeca9
void fn_005ee1f6_owner::fn_005eeca9( unsigned char value )
{
	f_198 = value;
}

// FUNCTION: STARFLEETOP 0x005eecb6
unsigned char fn_005ee1f6_owner::fn_005eecb6()
{
	return f_198;
}

// FUNCTION: STARFLEETOP 0x005eed93
void fn_005ee1f6_owner::fn_005eed93()
{
	f_14c.erase();
}
