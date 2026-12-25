//	tDroneRack.h: tDroneRack, the drone rack, a weapon system, as its creators use it.
// Evidence:  class (RTTI; original file unknown). vftable 0x007a6a8c; constructor 0x004dacb8
//            calls tBaseWeapon's (0x004d70eb) and is called from the drone rack creators
//            (0x004db88b and its siblings) with an allocation of 0x4c0 bytes.

#ifndef tDroneRack_h
#define tDroneRack_h 1

#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObfuscatedNumber.h"

// HYPOTHESIS: a byte per rack, from A on, that the creators copy into field_4b8.
extern const char g_0079e0d0[];

// HYPOTHESIS: the type of tDroneRack's two counts. The constructor 0x004dacb8 expands
// tObfuscatedNumber's for each before it stores the vftable; the other functions work on the
// stored word, key included, and these operators give them that word.
class fn_004dacb8_count_type : public tObfuscatedNumber
{
public:
	operator long &() { return m00; }
	void operator=(long stored) { m00 = stored; }
	void operator+=(long count) { m00 += count; }
	void operator-=(int count){ m00 -= count; }
	void operator++(int) { m00++; }
	void operator--(int) { m00--; }
};

class tDroneRack : public tBaseWeapon
{
public:
	// 0x004dacb8: (owner, a four-integer value), as tPlasmaLauncher's constructor.
	tDroneRack(int param_1, fn_004e1e99_arg* param_2);

	// HYPOTHESIS: launches a drone; slot 136 calls it on this with 0.
	void fn_004db420(float param_1);

	// HYPOTHESIS: sets the number held in field_474; the name is not known.
	void fn_004db077(int param_1);

	// HYPOTHESIS: picks the values of field_470 and field_471; the name is not known.
	void fn_004db0af();

	// 0x004db152: called by every creator after it has set field_4b4 and field_4b8.
	void fn_004db152();

	// HYPOTHESIS: a count read against the clock at 0x0083bb28; the name is not known.
	int fn_004db1d8();

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	virtual void vfunction65(char param_1);
	virtual float vfunction74(float param_1, float param_2);
	virtual float vfunction79();

	virtual void vfunction100();
	virtual void vfunction102();
	// HYPOTHESIS: whether a drone can be launched now.
#ifdef TDRONERACK_DECLARES_SLOT_134	// MATCH-ONLY: declaring it in every unit changes 0x004dae0e
	virtual bool vfunction134();
#endif
	virtual float vfunction109();
	virtual float vfunction110();
	virtual float vfunction111();
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction118(unsigned char param_1);
	virtual float vfunction135(unsigned char param_1);
	virtual void vfunction124(int param_1);
	virtual int vfunction136(char param_1);
	virtual void vfunction148();
	virtual int vfunction149();

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	unsigned char field_470;
	// HYPOTHESIS: set with field_470 by 0x004db0af.
	unsigned char field_471;
	char pad472[0x474 - 0x472];
	long field_474;
	// HYPOTHESIS: a flag, tested against 1 by 0x004db1d8.
	char field_478;
	char pad479[0x47c - 0x479];
	fn_004dacb8_count_type field_47c;
	fn_004dacb8_count_type field_480;
	// Initialized as four consecutive floats by 0x004dacb8.
	float field_484[4];
	char pad494[0x4b4 - 0x494];
	// HYPOTHESIS: set by the creators: 1.0f, 0.5f or 2.0f.
	float field_4b4;
	// HYPOTHESIS: set by the creators from the table at 0x0079e0d0, or to 1 by the fighter ones.
	long field_4b8;
	unsigned char field_4bc;
	char pad4bd[0x4c0 - 0x4bd];
};

typedef char tDroneRack_size_is_0x4c0[ sizeof( tDroneRack ) == 0x4c0 ? 1 : -1 ];

#endif	// tDroneRack_h
