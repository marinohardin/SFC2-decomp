//	tAICalculation.h: tAICalculation, the base of the AI's calculations run as client threads.
// Evidence:  RTTI (base tClientThread; tAIDesignateTargetsCalc derives from it), vftable
//            0x007b00b0; original file unknown.

#ifndef tAICalculation_h
#define tAICalculation_h 1

#include "Tiger/tgthread.h"

// HYPOTHESIS: the four constants at 0x007b0088 (2.0, 1.0, 0.5, 0.1) that 0x0051d9ba selects by
// its argument; names not recovered.
extern const float g_007b0088;
extern const float g_007b008c;
extern const float g_007b0090;
extern const float g_007b0094;

// HYPOTHESIS: 0x28 bytes: 0x0051d9ba stores into +0x20, past the RTTI class estimate of 0x20.
// Its vftable overrides tClientThread's slots 1, 2 and 4 (slot 3 stays tClientThread's
// 0x0050ed76) and adds slots 5 and 6, which hold _purecall.
class tAICalculation : public tClientThread
{
public:
	// body at 0x0051d919
	tAICalculation( char param_1, long param_2 );
	// HYPOTHESIS: called by the constructor with 2; name and parameter meaning not recovered.
	void fn_0051d9ba( long param_1 );
	// HYPOTHESIS: 0x0051da47, called on the calculation while its result is not taken; taken to be
	// this class's from its address.
	void fn_0051da47( void );
	// scalar deleting destructor 0x0051d997
	virtual ~tAICalculation();
	// slot 1 (0x0051da3d): a body the linker folded with others (tShipSystemMask::fn_0051da3d).
	virtual void mUnknown_04( void );
	// slot 2 (0x0051da42): stores 1 into field_04.
	virtual void mUnknown_08( void );
	// slot 4 (0x0051d9f8)
	virtual void mUnknown_10( void );
	// slots 5 and 6: pure; signatures unknown.
	virtual void vfunction6() = 0;
	virtual void vfunction7() = 0;

	// HYPOTHESIS: the two constructor arguments.
	long field_08;
	char field_0c;
	// HYPOTHESIS: two flags; 0x0051d9ef sets the first and 0x0051d9f4 returns the second (those
	// two functions have no symbol and are taken to be this class's from their addresses).
	bool field_0d;
	bool field_0e;
	char field_0f;
	// HYPOTHESIS: the value 0x0051d9ba picks for its argument.
	float field_10;
	// HYPOTHESIS: the constructor stores 0.0 into it.
	double field_18;
	// HYPOTHESIS: the argument of 0x0051d9ba.
	long field_20;
};

typedef char tAICalculation_size_is_0x28[ sizeof( tAICalculation ) == 0x28 ? 1 : -1 ];

#endif	// tAICalculation_h
