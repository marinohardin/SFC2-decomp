//	tAICaptain.h: tAICaptain, the AI that commands one ship, and the classes its layout names.
// Evidence:  class (RTTI; original file unknown), size 0x3a48 (the allocation at 0x005228f2)

#ifndef tAICaptain_h
#define tAICaptain_h 1

#include <string.h>
#include <list>
#include <vector>
#include "tEntity.h"
#include "tAIOfficer.h"
#include "tEnergyRequest.h"
#include "tAIHelmOfficer.h"
#include "tAIOffensiveOfficer.h"
#include "tAIDefensiveOfficer.h"
#include "unsorted/tObject_0092deb4.h"
#include "tObject_0096eca8.h"
#include "fn_0090be9c_type.h"
#include "tShipCommand.h"
#include "tExtraEnergyRequest.h"
// tExtraEnergyRequest is in tExtraEnergyRequest.h; empty lines keep the line numbers.








class tObject_00528a11;
#include "unsorted/tObject_005237dc.h"










// The selector at 0x35c8 is in tObject_00528a11.h; empty lines keep the line numbers.
#include "unsorted/tObject_00528a11.h"



















class tObject_004b94dc;
class tObject_00524875;
// HYPOTHESIS: the object the pointer at 0x0090bed4 names; tSfcApp3d.cpp declares the same
// pointer with only its method 0x00522681. Its method 0x00522708 returns an object tAICaptain
// keeps at 0x35fc.
class tObject_00522708
{
public:
	tObject_00524875 *fn_00522708();
	tObject_004b94dc *fn_00523574(const int &aID);
	// HYPOTHESIS: takes the object 0x00522708 returned; tAICaptain's destructor hands it back.
	void fn_00522681(tObject_00524875 *aObject);
};
#include "unsorted/fn_0090bed4_Object.h"
// MATCH-ONLY: the lookup is fn_0090bed4_Object's (0x00523574); this view of the object only
// casts its result to the class tAICaptain.cpp uses.
inline tObject_004b94dc *tObject_00522708::fn_00523574(const int &aID)
{
	return (tObject_004b94dc *)((fn_0090bed4_Object *)this)->fn_00523574(aID);
}
class tObject_0051e0c4_list;
class tObject_0051e0c4_35b8;
class tObject_0051e0c4_3a34;
extern tObject_00522708 *g_0090bed4;
// HYPOTHESIS: a double tAICaptain's constructor copies to 0xb0.
extern double g_0090bef0;
// HYPOTHESIS: a string tAICaptain's constructor passes with its second argument to 0x0054814e.
extern const char g_0085912c[];
// HYPOTHESIS: the officer classes below are declared only as far as tAICaptain's constructor uses
// them: their constructors take the ship ID, and those that also ask for extra energy have that
// base after their tAIOfficer part (0x14 bytes), or after tAITransportOfficer's (0x24 bytes).
// The allocations in the constructor give the sizes: tAIShieldReinforcementOfficer 0x24,
// tAIECMOfficer and tAIECCMOfficer 0x50, tAITractorOfficer 0x38, tAIRepairOfficer 0x14,
// tAISeekingWeaponDefenseOfficer 0x1b8, tAIHitAndRunOfficer 0x3c, tAITBombOfficer 0x4c,
// tAIHETOfficer 0x24, tAICloakOfficer 0x70, tAIFighterOfficer 0x1c, tAIPlanetKillerOfficer
// 0x14, tAIShuttleOfficer 0x20; tExtraEnergyRequest is 0x8 (tEnergyRequest's virtual table and
// float). Members nothing names yet are raw bytes, so that each class has its size.
class tAITransportOfficer : public tAIOfficer
{
public:
	tAITransportOfficer(int aShipID);
	virtual bool vfunction3();
	// HYPOTHESIS: a member of this class, whose functions it follows; 0x00518231 calls it on itself with the target's ID.
	void fn_0051bccb(int aTargetID);
	// HYPOTHESIS: the types follow the constructor's stores and the tests in 0x00518231.
	float field_0x14; int field_0x18; bool field_0x1c; bool field_0x1d; float field_0x20;
};
#include "tAIShieldReinforcementOfficer.h"
// tAIShieldReinforcementOfficer is in tAIShieldReinforcementOfficer.h; empty lines keep the
// line numbers.












class tAIECMOfficer : public tAIOfficer, public tExtraEnergyRequest
{
public:
	tAIECMOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x005156d8
	virtual void vfunction2(); // 0x0051593b: overrides tEnergyRequest's slot 2.
	// HYPOTHESIS: slot 3 (0x0051536e): whether the ship has the system at slot 84 (0x150) of
	// its object at 0xad4.
	virtual bool vfunction3();
	virtual bool fn_005240fa(float amount);
	virtual float vfunction3_for_tExtraEnergyRequest();
	virtual float vfunction6_for_tExtraEnergyRequest();
	// HYPOTHESIS: a float, as slot 6 (0x005159ba) returns it; the rest is not declared yet.
	float field_0x1c;                       // +0x1c
	// HYPOTHESIS: a float, as slot 3 (0x00518603) returns it.
	float field_0x20;                       // +0x20
	unsigned char field_0x24;               // +0x24 HYPOTHESIS: a step counter (0x005158f0)
	unsigned char field_0x25;               // +0x25 HYPOTHESIS: the number of steps
	// HYPOTHESIS: the steps, as 0x005156d8 fills them: the power up to and with the step, its own power, its priority.
	struct { int field_0x0; float field_0x4; float field_0x8; } field_0x28[3];  // +0x28
	bool field_0x4c;                        // +0x4c HYPOTHESIS: the step limit is the full 6
	unsigned short field_0x4e;              // +0x4e HYPOTHESIS: a count taken from that limit
};
class tAIECCMOfficer : public tAIOfficer, public tExtraEnergyRequest
{
public:
	tAIECCMOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x00515397
	virtual void vfunction2(); // 0x005155bf: overrides tEnergyRequest's slot 2.
	virtual float vfunction3_for_tExtraEnergyRequest();
	char field_0x1c[0x34];                  // +0x1c tAIECCMOfficer.cpp reads it by offset
};
class tAITractorOfficer: public tAIOfficer, public tExtraEnergyRequest
{
public:
	tAITractorOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x0051b718
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction2(); // 0x0051bb69: overrides tEnergyRequest's slot 2.
	virtual bool fn_005240fa(float amount);
	virtual float vfunction6_for_tExtraEnergyRequest();
	char field_0x1c[0x1c];                  // +0x1c tAITractorOfficer.cpp reads it by offset
};
class tAIRepairOfficer: public tAIOfficer
{
public:
	tAIRepairOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x0051a3fa
	virtual bool vfunction3();
};
class tAISeekingWeaponDefenseOfficer : public tAIOfficer, public tExtraEnergyRequest
{
public:
	tAISeekingWeaponDefenseOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2);
	virtual bool vfunction3();
	virtual bool fn_005240fa(float amount);
	char field_0x1c[0x19c];                 // +0x1c tAISeekingWeaponDefenseOfficer.cpp reads it by offset
};
class tAIHitAndRunOfficer: public tAITransportOfficer, public tExtraEnergyRequest
{
public:
	tAIHitAndRunOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x00518231
	virtual bool fn_005240fa(float amount);
	virtual void vfunction2(); // 0x0051842c: overrides tEnergyRequest's slot 2.
	virtual float vfunction3_for_tExtraEnergyRequest();
	// HYPOTHESIS: the types are those 0x00518231,0x005183e6 and 0x0051840c use.
	float field_0x2c;                       // +0x2c
	float field_0x30;                       // +0x30
	unsigned char field_0x34;               // +0x34 HYPOTHESIS: the transporters to use
	unsigned char field_0x35;               // +0x35
	int field_0x38;                         // +0x38 HYPOTHESIS: the target's ID
};
class tAITBombOfficer : public tAITransportOfficer, public tExtraEnergyRequest
{
public:
	tAITBombOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x0051b230
	// HYPOTHESIS: slot 5 keeps the formation, as the base slot's argument (0x0051b226).
	virtual void vfunction5(tObject_00525081 *param_1);
	virtual void vfunction2(); // 0x0051b5cc: overrides tEnergyRequest's slot 2.
	// HYPOTHESIS: the members' meanings; 0x0051b5cc reads a float, the target's ID and a point.
	float field_0x2c;                       // +0x2c
	float field_0x30;                       // +0x30
	float field_0x34;                       // +0x34 HYPOTHESIS: the number of bombs to send
	int field_0x38;                         // +0x38
	tPoint3 field_0x3c;                     // +0x3c
	tObject_00525081 *field_0x48;           // +0x48
};
class tAIHETOfficer : public tAIOfficer
{
public:
	tAIHETOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x00517f6e
	// HYPOTHESIS: whether the officer takes over; 0x0051e613 then skips the selector search.
	bool fn_0051819f();
	// As 0x00517f6e uses them, by offset.
	float field_0x14;                       // +0x14
	float field_0x18;                       // +0x18
	bool field_0x1c;                        // +0x1c HYPOTHESIS: the officer takes over
	float field_0x20;                       // +0x20
};
class tAICloakOfficer : public tAIOfficer
{
public:
	tAICloakOfficer(int aShipID, tAIHelmOfficer *aHelm, tObject_005237dc *aPower);
	virtual void vfunction2(int *param_1, int param_2); // 0x00514c16
	// HYPOTHESIS: slot 3 (0x00514ba4): whether the ship has a cloak (slot 95, 0x17c, of its
	// object at 0xad4) and the flag at 0x24 of the object at 0x0090b734 is clear.
	virtual bool vfunction3();
	// HYPOTHESIS: switches the ship's cloak on (its slot 61, 0xf4) for a non-zero argument,
	// else off (slot 62, 0xf8).
	void fn_00514bd7(char param_1);
	void fn_00514bea(int aValue); // HYPOTHESIS: takes one value; tAICaptain's 0x0051f16e forwards its argument.
	bool fn_00514d8e(); // HYPOTHESIS: whether to cloak; 0x00514c16 tests its result.
	// The object is 0x70 bytes, as tAICaptain's constructor allocates it.
	// HYPOTHESIS: the members' meanings, by their use in the constructor (0x00514ad8), 0x00514c16
	// and 0x00514d8e; the last two read them by offset or through a view.
	bool field_0x14;                        // +0x14 the cloak is on
	float field_0x18;                       // +0x18
	float field_0x1c;                       // +0x1c
	float field_0x20;                       // +0x20 what the cloak's slot 100 returns
	float field_0x24;                       // +0x24
	tAIHelmOfficer *field_0x28;             // +0x28
	tObject_005237dc *field_0x2c;           // +0x2c
	unsigned char field_0x30;               // +0x30 the number of weapons
	class tBaseWeapon *field_0x34[15];      // +0x34
};
class tAIFighterOfficer : public tAIOfficer
{
public:
	tAIFighterOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x00515a29
	// HYPOTHESIS: slot 3 (0x00515bab): whether the ship's shuttle bay counts anything in its four entries.
	virtual bool vfunction3();
	// As 0x00515a29 uses them, by offset.
	// HYPOTHESIS: one flag for each of the bay's four entries, set once it has its order.
	bool field_0x14[4];                     // +0x14
	bool field_0x18;                        // +0x18 HYPOTHESIS: the four flags have been cleared
};
class tAIPlanetKillerOfficer : public tAIOfficer
{
public:
	tAIPlanetKillerOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x0051a1ed
	virtual bool vfunction3(); // 0x0051a361
};
class tAIShuttleOfficer : public tAIOfficer, public tExtraEnergyRequest
{
public:
	tAIShuttleOfficer(int aShipID);
	virtual void vfunction2(int *param_1, int param_2); // 0x0051ae87
	virtual bool vfunction3(); // 0x0051b152
	float field_0x1c;                       // +0x1c HYPOTHESIS: zeroed by the constructor
};
// HYPOTHESIS: layout unknown beyond the constructor; filled from the disassembly. The four arguments: a float kept at 0x3a30 and given to every officer, a value passed on to 0x0054814e, one the constructor does not use, and the ship ID.
class tAICaptain : public tEntity
{
public:
	tAICaptain(float aParam1, int aParam2, int aParam3, int aShipID);
	virtual ~tAICaptain();
	virtual void vfunction7(tObject_0041018e_arg *param_1, int param_2);
	virtual int vfunction18();
	virtual void vfunction3();
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	void fn_0051e275(int aValue);
	void fn_0051f559();
	tObject_0051e0c4_35b8 *fn_0051e32e();
	void fn_0051e33f(tShipCommand *param_1); // HYPOTHESIS: takes a command for the ship; 0x0051f0e1 passes a tCommandDisengage or a tCommandClearCurrentOrders.
	tPoint3 fn_0051e37d();
	void fn_0051e3a1();
	bool fn_0051e3ac(int aID, int aValue);
	tObject_0051e0c4_3a34 *fn_0051e44d();
	void fn_0051fa75();
	void fn_0051fa3c();
	void fn_0051fce4();
	tPoint3 fn_0051feca(tObject_0042496f *aShip); // HYPOTHESIS: returns by value a point for the ship given; 0x0051fa3c sends the ship there.
	void fn_0051ff8b(int aTargetID, char aFlag); // HYPOTHESIS: sets the target ID at 0xc4 and the flag at 0xd0, and hands the ID to the helm officer.
	void fn_00520004(float aValue, unsigned char aCount, char *aData); // HYPOTHESIS: a float, a count and that many bytes, as order 2 carries them.
	void fn_0051f1ed();
	void fn_0052008f();
	void fn_0051f602();
	void fn_0051e613();
	void fn_0051f0c3(char aValue);
	char fn_0051f0d0();
	void fn_0051f0e1(char aValue);
	void fn_0051f153(int aIndex, int aValue);
	void fn_0051f16e(int aValue);
	void fn_0051f184(tObject_00525081 *aFormation);
	void fn_0051ffae(tPoint3 aPoint);
	void fn_0051ff8b(int aID, int aValue);
	void fn_0051f958(int aID, char aFlag);
	void fn_0051f9d1(int aID);
	void fn_0051f9e9(int aID);
	void fn_0051ffa0(int aID, char aFlag); // HYPOTHESIS: argument types; 0x0051f9d1 passes its argument and 1.
	void fn_0054814e(int param_1, const char *param_2); // HYPOTHESIS: 0x0054814e is three bytes, so an empty function that takes two arguments.
	int field_0x88;                  // +0x88
	int field_0x8c;                         // +0x8c
	char field_0x90;                        // +0x90
	// HYPOTHESIS: a list (the constructor sets allocator, head node, count); element type unknown.
	std::list<int> field_0x94;              // +0x94
	double field_0xa0;                      // +0xa0
	double field_0xa8;                      // +0xa8
	double field_0xb0;                      // +0xb0
	char field_0xb8[0xc];                   // +0xb8
	int field_0xc4;                         // +0xc4
	int field_0xc8;                         // +0xc8
	int field_0xcc;                         // +0xcc HYPOTHESIS: the ID 0x0051f9e9 hands the tractor officer
	char field_0xd0;                        // +0xd0
	char field_0xd1[0x3];                   // +0xd1
	tObject_005237dc field_0xd4;            // +0xd4
	int field_0x35b4;                       // +0x35b4
	tObject_0051e0c4_35b8 *field_0x35b8;    // +0x35b8
	tObject_0051e0c4_35b8 *field_0x35bc;    // +0x35bc
	int field_0x35c0;                       // +0x35c0
	int field_0x35c4;                       // +0x35c4
	tObject_00528a11 field_0x35c8;          // +0x35c8
	float field_0x35ec;                     // +0x35ec
	float field_0x35f0;                     // +0x35f0
	float field_0x35f4;                     // +0x35f4
	char field_0x35f8;                      // +0x35f8
	tObject_00524875 *field_0x35fc;         // +0x35fc
	char field_0x3600;                      // +0x3600
	short field_0x3602;                     // +0x3602
	float field_0x3604;                     // +0x3604
	tAIOffensiveOfficer field_0x3608;       // +0x3608
	tAIDefensiveOfficer field_0x37a8;       // +0x37a8
	tAIHelmOfficer field_0x3810;            // +0x3810
	tAIOfficer *field_0x396c[13];           // +0x396c
	float field_0x39a0;                     // +0x39a0 HYPOTHESIS: a range 0x0051f602 searches in
	unsigned char field_0x39a4;             // +0x39a4
	unsigned char field_0x39a5;             // +0x39a5
	char field_0x39a6[0x78];                // +0x39a6
	char field_0x3a1e;                      // +0x3a1e
	char field_0x3a1f[0x11];                // +0x3a1f
	float field_0x3a30;                     // +0x3a30
	tObject_0051e0c4_3a34 *field_0x3a34;    // +0x3a34
	tObject_00525081 *field_0x3a38;         // +0x3a38 HYPOTHESIS: the formation, as the helm's 0x140
	char field_0x3a3c;                      // +0x3a3c
	char field_0x3a3d;                      // +0x3a3d
	char field_0x3a3e;                      // +0x3a3e
	unsigned int field_0x3a40;              // +0x3a40 HYPOTHESIS: a time; 0x0051e454 reads it unsigned
	char field_0x3a44;                      // +0x3a44
	char field_0x3a45;                      // +0x3a45
};
// The sizes tAICaptain's constructor allocates.
typedef char tAIECCMOfficer_size_check[ sizeof( tAIECCMOfficer ) == 0x50 ? 1 : -1 ];
typedef char tAITractorOfficer_size_check[ sizeof( tAITractorOfficer ) == 0x38 ? 1 : -1 ];
typedef char tAISeekingWeaponDefenseOfficer_size_check[ sizeof( tAISeekingWeaponDefenseOfficer ) == 0x1b8 ? 1 : -1 ];
typedef char tAIHETOfficer_size_check[ sizeof( tAIHETOfficer ) == 0x24 ? 1 : -1 ];
typedef char tAICloakOfficer_size_check[ sizeof( tAICloakOfficer ) == 0x70 ? 1 : -1 ];
typedef char tAIFighterOfficer_size_check[ sizeof( tAIFighterOfficer ) == 0x1c ? 1 : -1 ];
typedef char tAICaptain_size_check[ sizeof( tAICaptain ) == 0x3a48 ? 1 : -1 ];

#endif	// tAICaptain_h
