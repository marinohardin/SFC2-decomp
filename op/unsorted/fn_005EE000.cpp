#include "Common/Thread/Optex.h"

// HYPOTHESIS: the class of the three getters below is not identified (no name or vftable is tied
// to them). It may be tMatchedMission, whose 0x005ee5d4 (hypothesised) follows in this page.
// Only the offsets the getters use are laid out; member names and types are not recovered.
class fn_005ee1f6_owner
{
public:
	unsigned char fn_005ee1f6();
	unsigned char fn_005ee289();
	unsigned char* fn_005ee30a();

	unsigned char	f_00[ 0x04 ];
	unsigned char	f_04;
	unsigned char	f_05[ 0x44 - 0x05 ];
	unsigned char	f_44;
	unsigned char	f_45[ 0xb4 - 0x45 ];
	unsigned char	f_b4[ 0x19c - 0xb4 ];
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
