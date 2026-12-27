//	tActualPlayer.h: tActualPlayer, the player's shadow of the game state that the interface
//	reads (RTTI, vtable 0x007a0d4c), and its allocation.
// Evidence:  class (RTTI: tActualPlayer is a tPlayerShadow, a tConnector; original file unknown)

#ifndef tActualPlayer_h
#define tActualPlayer_h 1

#include "unsorted/tPlayerShadow.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tShadowValues.h"

class tEntityShip;

// RTTI and vtable 0x007a0ec0; the constructor at 0x004a0355 initializes m18.
class tTransporterStat : public tValue<tTransData>
{
public:
	tTransporterStat();
	virtual void vfunction2( tTransData param_1 );
};

typedef char tTransporterStat_size_is_0x28[ sizeof( tTransporterStat ) == 0x28 ? 1 : -1 ];

// The object is 0x201c bytes: 0x0049f480 pushes it to operator new before the constructor
// (0x0049f4b2) and stores the result in the global at 0x00917cdc, which the destructor
// (0x004a04a9) resets. The constructor builds every member in place, in offset order, so the
// members below are the original's tiling of the object: each starts where the constructor
// calls its constructor or stores its vtable, and runs to the next. Members this file
// cannot type are bytes. A member named after an RTTI class (a comment says which) is that
// class's object; their layouts are not declared here. The vtable has 27 slots; 0x0049f4b2
// also holds tPlayerShadow's constructor inline. vfunctionN is slot N-1; the one-argument
// functions take a pointer to an object whose slots 0x200 and 0x228 they call (a ship), so
// the argument is a void pointer here.

class tActualPlayer : public tPlayerShadow
{
public:
	tActualPlayer();
	virtual ~tActualPlayer();
	virtual void vfunction4(int aArg);
	virtual void vfunction5(void *aObject);
	virtual void vfunction6(void *aObject);
	virtual void vfunction7(void *aObject);
	virtual void vfunction8(void *aObject);
	virtual void vfunction9(void *aObject);
	virtual void vfunction10();
	virtual void vfunction11(void *aObject);
	virtual void vfunction12(void *aObject);
	virtual void vfunction13(void *aObject);
	virtual void vfunction14(void *aObject);
	virtual void vfunction15(void *aObject);
	virtual void vfunction16(void *aObject);
	virtual void vfunction17(void *aObject);
	virtual void vfunction18(void *aObject);
	virtual void vfunction19(void *aObject);
	virtual void vfunction20(void *aObject);
	virtual void vfunction21(void *aObject);
	virtual void vfunction22(void *aObject);
	virtual void vfunction23(void *aObject);
	virtual void vfunction24(void *aObject);
	virtual void vfunction25(void *aObject);
	virtual void vfunction26();
	virtual void vfunction27();

	// HYPOTHESIS: a member, from its use of this: it follows a ship, making every shadow member a
	// notifiee of the value it shows. It may be the body of vfunction4.
	void fn_004a20ad( tEntityShip *aShip );
	void fn_004a282c();

	int field_0x2c;  // the ship's ID (0x004a20ad); tPlayerShadow ends before it
	// HYPOTHESIS: the ship whose ID the followed ship's vfunction12 returns; field_0x6a8 and
	// field_0x6b4 follow its sensors (0x004a3eec).
	tEntityShip *field_0x30;
	tShadowFloat field_0x34;
	tShadowFloat field_0x40;
	tShadowDragBar field_0x4c;
	tShadowGaugeStr field_0x58;
	tShadowFloat field_0xac;
	tShadowFloat field_0xb8;
	tShadowFloat field_0xc4;
	tShadowFloat field_0xd0;
	tShadowFloat field_0xdc;
	tShadowFloat field_0xe8;
	tShadowGaugeStr field_0xf4;
	tShadowFloat field_0x148;
	tShadowGaugeStr field_0x154;
	tShadowFloat field_0x1a8;
	tShadowFloat field_0x1b4;
	tShadowGaugeStr field_0x1c0;
	tShadowGaugeStr field_0x214;
	tShadowGaugeStr field_0x268;
	tShadowGaugeStr field_0x2bc;
	tShadowGaugeStr field_0x310;
	tShadowFloat field_0x364;
	tShadowFloat field_0x370;
	tShadowFloat field_0x37c;
	tShadowFloat field_0x388;
	tShadowGaugeStr field_0x394;
	tShadowFloat field_0x3e8;
	tShadowFloat field_0x3f4;
	tShadowFloat field_0x400;
	tShadowFloat field_0x40c;
	tShadowFloat field_0x418;
	tShadowFloat field_0x424;
	tShadowGaugeStr field_0x430;
	tShadowFloatV field_0x484;
	tShadowFloatStr field_0x490;
	tShadowInt field_0x4e0;
	tShadowInt field_0x4ec;
	tShadowInt field_0x4f8;
	tShadowInt field_0x504;
	// 0x004a20ad stores field_0x18a0's address; vfunction13 the result of the object's slot 138.
	tValue<long> *field_0x510;
	tShadowInt field_0x514;
	tShadowInt field_0x520;
	// HYPOTHESIS: tValue<long>: 0x004a3eec stores at +0x18 and then notifies with (3, 0).
	tValue<long> field_0x52c;
	tShadowFloat field_0x548;
	tShadowFloat field_0x554;
	tShadowMinMaxRadio field_0x560;
	tShadowMinMaxRadio field_0x604;
	tShadowFloat field_0x6a8;
	tShadowFloat field_0x6b4;
	tShadowFloat field_0x6c0;
	tMinMaxFloat field_0x6cc;
	tMinMaxFloat field_0x6f0;
	tValue<long> field_0x714;  // HYPOTHESIS: tValue<long>, as field_0x52c
	tShadowFloat field_0x730;
	// HYPOTHESIS: the object vfunction9 is given; it reads ints at +0x47c and +0x480 through it.
	void *field_0x73c;
	// HYPOTHESIS: the object vfunction15 is given; it reads ints at +0x490 and +0x47c through it.
	void *field_0x740;
	// HYPOTHESIS: the object vfunction16 is given; it reads ints at +0x494 and +0x47c through it.
	void *field_0x744;
	tShadowIntStr field_0x748;
	tShadowFloat field_0x798;
	tShadowInt field_0x7a4;
	tShadowFloat field_0x7b0;
	tMinMaxFloat field_0x7bc;
	tShadowFloat field_0x7e0;
	tShadowFloat field_0x7ec;
	tShadowFloat field_0x7f8;
	tShadowTrans field_0x804[6];
	tShadowTStr field_0x8ac;
	tShadowTStr field_0x8fc;
	tShadowTStr field_0x94c;
	tShadowIntStr field_0x99c;
	tShadowIntStr field_0x9ec;
	tShadowIntStr field_0xa3c;
	tShadowIntStr field_0xa8c;
	tShadowIntStr field_0xadc;
	tShadowIntStr field_0xb2c;
	tShadowIntStr field_0xb7c;
	char field_0xbcc[0x1c];  // a value object, constructed by tValueBase (0x00436633) and given its own vtable
	// HYPOTHESIS: the object the vfunction5 to vfunction9 family is given; the next four are set
	// to the addresses of tMinMaxFloat members by vfunction5.
	void *field_0xbe8;
	tMinMaxFloat *field_0xbec;
	tMinMaxFloat *field_0xbf0;
	tMinMaxFloat *field_0xbf4;
	tMinMaxFloat *field_0xbf8;
	// HYPOTHESIS: tValue<long>: vfunction5 stores at +0x18 and then notifies with (3, 0).
	tValue<long> field_0xbfc;
	tValue<long> field_0xc18;
	tMinMaxFloat field_0xc34;
	tMinMaxFloat field_0xc58;
	tMinMaxFloat field_0xc7c;
	tMinMaxFloat field_0xca0;
	tMinMaxFloat field_0xcc4;
	tMinMaxFloat field_0xce8;
	tMinMaxFloat field_0xd0c;
	tMinMaxFloat field_0xd30;
	tMinMaxFloat field_0xd54;
	tMinMaxFloat field_0xd78;
	tMinMaxFloat field_0xd9c;
	tMinMaxFloat field_0xdc0;
	tMinMaxFloat field_0xde4;
	tMinMaxFloat field_0xe08;
	tMinMaxFloat field_0xe2c;
	tMinMaxFloat field_0xe50;
	tMinMaxFloat field_0xe74;
	tMinMaxFloat field_0xe98;
	tMinMaxFloat field_0xebc;
	tMinMaxFloat field_0xee0;
	tMinMaxFloat field_0xf04;
	tMinMaxFloat field_0xf28;
	tMinMaxFloat field_0xf4c;
	tMinMaxFloat field_0xf70;
	tMinMaxFloat field_0xf94;
	tMinMaxFloat field_0xfb8;
	tMinMaxFloat field_0xfdc;
	tMinMaxFloat field_0x1000;
	tMinMaxFloat field_0x1024;
	tMinMaxFloat field_0x1048;
	tMinMaxFloat field_0x106c;
	tMinMaxFloat field_0x1090;
	tMinMaxFloat field_0x10b4;
	tMinMaxFloat field_0x10d8;
	tMinMaxFloat field_0x10fc;
	tMinMaxFloat field_0x1120;
	tMinMaxFloat field_0x1144;
	tMinMaxFloat field_0x1168;
	tMinMaxFloat field_0x118c;
	tMinMaxFloat field_0x11b0;
	tMinMaxFloat field_0x11d4;
	tMinMaxFloat field_0x11f8;
	// HYPOTHESIS: the object vfunction17 is given; the two values after it are set from it.
	void *field_0x121c;
	// HYPOTHESIS: tValue<long>: vfunction17 stores at +0x18 and then notifies with (3, 0).
	tValue<long> field_0x1220;
	tValue<long> field_0x123c;
	tShadowIntStr field_0x1258;
	tShadowIntStr field_0x12a8;
	tMinMaxFloat field_0x12f8;
	tMinMaxFloat field_0x131c;
	tMinMaxFloat field_0x1340;
	tMinMaxFloat field_0x1364;
	tMinMaxFloat field_0x1388;
	tMinMaxFloat field_0x13ac;
	tMinMaxFloat field_0x13d0;
	tMinMaxFloat field_0x13f4;
	tMinMaxFloat field_0x1418;
	tMinMaxFloat field_0x143c;
	tMinMaxFloat field_0x1460;
	tMinMaxFloat field_0x1484;
	tMinMaxFloat field_0x14a8;
	tMinMaxFloat field_0x14cc;
	tMinMaxFloat field_0x14f0;
	tMinMaxFloat field_0x1514;
	tMinMaxFloat field_0x1538;
	tMinMaxFloat field_0x155c;
	tMinMaxFloat field_0x1580;
	tMinMaxFloat field_0x15a4;
	tMinMaxFloat field_0x15c8;
	tMinMaxFloat field_0x15ec;
	tMinMaxFloat field_0x1610;
	tMinMaxFloat field_0x1634;
	tMinMaxFloat field_0x1658;
	tMinMaxFloat field_0x167c;
	tMinMaxFloat field_0x16a0;
	tMinMaxFloat field_0x16c4;
	tMinMaxFloat field_0x16e8;
	tMinMaxFloat field_0x170c;
	tMinMaxFloat field_0x1730;
	tMinMaxFloat field_0x1754;
	bool field_0x1778;  // whether the tractor is on, as 0x004a3eec last showed it
	char pad1779[0x3];
	tShadowFloat field_0x177c;
	// HYPOTHESIS: tValue<long>, the next three: vfunction9 stores at +0x18 and notifies with (3, 0).
	tValue<long> field_0x1788;
	tValue<long> field_0x17a4;
	tValue<long> field_0x17c0;
	tValue<long> field_0x17dc;
	// HYPOTHESIS: tValue<long>, the next two: vfunction15 stores at +0x18 and notifies with (3, 0).
	tValue<long> field_0x17f8;
	tValue<long> field_0x1814;
	tValue<long> field_0x1830;
	tValue<long> field_0x184c;
	tValue<long> field_0x1868;
	tValue<long> field_0x1884;
	tValue<long> field_0x18a0;
	tMinMaxFloat field_0x18bc;
	char field_0x18e0[0x24];  // tMinMaxInt (RTTI, constructor 0x0043dfb3)
	tMinMaxFloat field_0x1904;
	tMinMaxFloat field_0x1928;
	tMinMaxFloat field_0x194c;
	tMinMaxFloat field_0x1970;
	tMinMaxFloat field_0x1994;
	tMinMaxFloat field_0x19b8;
	tMinMaxFloat field_0x19dc;
	tMinMaxFloat field_0x1a00;
	tMinMaxFloat field_0x1a24;
	tMinMaxFloat field_0x1a48;
	tMinMaxFloat field_0x1a6c;
	tMinMaxFloat field_0x1a90;
	tMinMaxFloat field_0x1ab4;
	tMinMaxFloat field_0x1ad8;
	tMinMaxFloat field_0x1afc;
	tMinMaxFloat field_0x1b20;
	tMinMaxFloat field_0x1b44;
	tMinMaxFloat field_0x1b68;
	tMinMaxFloat field_0x1b8c;
	tMinMaxFloat field_0x1bb0;
	tMinMaxFloat field_0x1bd4;
	tMinMaxFloat field_0x1bf8;
	tMinMaxFloat field_0x1c1c;
	tMinMaxFloat field_0x1c40;
	tValue<float> field_0x1c64;
	tValue<long> field_0x1c80;
	tValue<long> field_0x1c9c;
	tValue<long> field_0x1cb8;
	tValue<long> field_0x1cd4;
	tValue<long> field_0x1cf0;
	tValue<long> field_0x1d0c;
	tValue<long> field_0x1d28;
	tMinMaxFloat field_0x1d44;
	tMinMaxFloat field_0x1d68;
	tMinMaxFloat field_0x1d8c;
	tMinMaxFloat field_0x1db0;
	tMinMaxFloat field_0x1dd4;
	tMinMaxFloat field_0x1df8;
	tValue<long> field_0x1e1c;
	tMinMaxFloat field_0x1e38;
	tValue<long> field_0x1e5c;
	tMinMaxFloat field_0x1e78;
	tTransporterStat field_0x1e9c[6];
	tMinMaxFloat field_0x1f8c;
	tMinMaxFloat field_0x1fb0;
	tMinMaxFloat field_0x1fd4;
	tMinMaxFloat field_0x1ff8;
};

typedef char tActualPlayer_size_is_0x201c[ sizeof( tActualPlayer ) == 0x201c ? 1 : -1 ];

// HYPOTHESIS: a cdecl free function of the object tActualPlayer::vfunction5 is given; returns
// the value vfunction5 stores in field_0xc18.
int fn_004a6f3d(void *aObject);

#endif	// tActualPlayer_h
