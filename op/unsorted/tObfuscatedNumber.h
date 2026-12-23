//	tObfuscatedNumber.h: tObfuscatedNumber, a number kept in memory with a random key added.
// Evidence:  the name is the SDK's (entitymgr.h declares tEntityMgr::fEntityStrength as a
//            pointer to it); the layout follows tEntityMgr's 0x00423598, which stores the key
//            plus the value in the first word. Original file unknown.

#ifndef tObfuscatedNumber_h
#define tObfuscatedNumber_h 1

#include <stdlib.h>

// The key, -1 until the first number is constructed.
// HYPOTHESIS: a static member of the class; its name is not known.
extern long g_0083bb28;

class tObfuscatedNumber
{
public:
	tObfuscatedNumber();
	// HYPOTHESIS: the set step, the key plus the value, as tEntityMgr's 0x00423598 stores it.
	tObfuscatedNumber &operator=( long value ) { m00 = g_0083bb28 + value; return *this; }

	// HYPOTHESIS: the value plus the key; the constructor leaves it unset.
	long m00;
};

// Inline: tWeaponsOfficerSystem's constructor (0x0043ccf9) has it expanded.
inline tObfuscatedNumber::tObfuscatedNumber()
{
	if (g_0083bb28 == -1)
		g_0083bb28 = rand() * 1000 + 836;
}

#endif	// tObfuscatedNumber_h
