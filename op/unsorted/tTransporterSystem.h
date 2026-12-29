//	tTransporterSystem.h: tTransporterSystem, a ship's transporters.
// Evidence:  class (RTTI .?AVtTransporterSystem@@, vtable 0x0079e448; original file unknown)

#ifndef tTransporterSystem_h
#define tTransporterSystem_h 1

#include <vector>

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tObfuscatedNumber.h"
#include "unsorted/tTransporterHoldItem.h"

class tEntityShip;
class tShieldSystem;
struct fn_004364b6_param3;

class tTransporterSystem : public tRepairableShipSystem
{
public:
	// body at 0x00455b58
	tTransporterSystem(int param_1, int param_2, fn_004364b6_param3* param_3, int param_4);
	virtual ~tTransporterSystem();
	// HYPOTHESIS: a non-virtual member of this class; the symbol table gives no class, and only
	// the address (between this class's functions) and the ECX use point here.
	int dc_GetTransporterCount();
	// HYPOTHESIS: a member of this class too: a jump to tRepairableShipSystem::vfunction10
	// (0x0043d710). 0x00518231 calls it directly on the ship's transporters and takes the result as
	// the bound for dc_GetTransporterStatus's index; 0x0045604d subtracts it from dc_GetTransporterCount.
	int fn_00455db3();
	// HYPOTHESIS: also a member of this class; the symbol table gives none. Its bound matches the
	// 25 elements of m_d4, and the offset it reads is right after that array.
	int dc_GetTransporterStatus(int index);
	// HYPOTHESIS: a member of this class too; the symbol table gives none. It returns an element
	// of m_d4 by index.
	tMinMaxFloat* dc_GetTransporterTimer(int index);
	bool dc_HasReadyTransporter();
	// HYPOTHESIS: a member of this class too; the symbol table gives none.
	int dc_CountReadyTransporters();
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	// HYPOTHESIS: vftable slot 75, declared as in tCloakSystem and tShuttleBaySystem (the base
	// header still has it as void vfunction76()). The second argument is popped and never read.
	virtual float vfunction76(float amount, int param_2);
	// Slot 71's override (0x0045600f), with the base's signature.
	virtual float vfunction72();
	// vftable slot 38 (body at 0x0045604d): the periodic update.
	virtual void vfunction39(float param_1);
	// HYPOTHESIS: a member of this class: it lies between this class's functions, reads +0xb0 and
	// +0xc0 as tTransporterPanel's vfunction5 (0x004935d6) does before calling it, and calls
	// slot 107 of the owner at +0x2c.
	void fn_00456276();
	// 0x0045621a: moves up to count of the 25 transporters whose value is one from state 1 to
	// state 2, sets their values to zero and returns how many it moved.
	int fn_0045621a( int count );
	// HYPOTHESIS: 0x00456a73 to 0x00456f83 are members of this class too: 0x00456aa5 and
	// 0x00456c50 call each other's neighbours with this unchanged.
	int dc_HasHoldItem(int aID);
	// Sends the transported units: from a ship to another, and from the bay when the first
	// cannot. HYPOTHESIS: the names of the parameters.
	bool fn_00456aa5( int id, tEntityShip *source, tEntityShip *target );
	bool fn_00456c50( int id, tEntityShip *source, tEntityShip *target );
	// HYPOTHESIS: the parameters, as dc_AddHoldItems's: 0x0045604d passes 2 (the engineers, as in
	// 0x00456aa5) and the engineering officer's count at +0xb0.
	void fn_00456d49(int aID, int aCount);
	void dc_AddHoldItems(int aID, int aCount);
	bool dc_RemoveHoldItems( int id, int count );
	bool dc_AreUncloakedAndInTransportRange( tEntityShip *ship1, tEntityShip *ship2 );
	// HYPOTHESIS: a member of this class: 0x0051842c calls it on the ship's
	// transporters, with no argument, and sends the units only when it returns true.
	bool dc_CanTransportToTarget();
	// HYPOTHESIS: 0x00456e93 compares the result with 0 and 1, as 0x00456c50 does dc_CheckShieldsAndFindSecondShipShield's.
	int dc_CheckShieldsBetween( tEntityShip *ship1, tEntityShip *ship2 );
	// HYPOTHESIS: -1, 0 or 1; 1 when the second ship's shield facing the first, which it stores, is up.
	int dc_CheckShieldsAndFindSecondShipShield( tEntityShip *ship1, tEntityShip *ship2, tShieldSystem **shield );
	// HYPOTHESIS: a member of this class: tAITBombOfficer's 0x0051b5cc calls it on the ship's
	// transporters with a point. The symbol table's name for the address is a destructor's.
	void fn_00457026( struct tPoint3 aPoint );

	// HYPOTHESIS: members known mostly from the destructor.
	// HYPOTHESIS: the 0x24-byte value objects at +0xd4 are tMinMaxFloat; the destructor shows only
	// the size and the tValueBase base (the array's element destructor is the folded copy at
	// 0x004a719c).
	int field_80;	// HYPOTHESIS: an id, negative for none
	// The four members up to +0x90 are typed by 0x0045604d. HYPOTHESIS: the two bytes are bools.
	bool field_84;	// set once field_88 has reached 0.25 while field_45 holds
	float field_88;	// elapsed time, counted up
	float field_8c;	// remaining time, counted down to zero
	bool field_90;	// set when field_8c runs out
	// A tValue<long>: the constructor (0x00455b58) stores that class's vftable (0x0079955c).
	tValue<long> m_94;
	// HYPOTHESIS: a mode; tTransporterPanel's vfunction5 (0x004935d6) sets 5 or 6 and 0x00456276
	// compares it with 6.
	int field_b0;
	// HYPOTHESIS: the order's details; 0x00455e9a streams them as "fHitAndRunTargetIsWeapon" (a byte),
	// "fHitAndRunTarget" and "fNumberOfMen" (four bytes each). 0x0051842c stores an index in the first two.
	char field_b4;
	int field_b8;
	// The constructor (0x00455b58) expands tObfuscatedNumber's for it, then stores the bare key.
	tObfuscatedNumber field_bc;
	// HYPOTHESIS: an int; the same two functions compare it with 0x80 and with 3.
	int field_c0;
	// The units held; the element type is the one 0x00456d81 builds.
	std::vector<tTransporterHoldItem> m_c4;
	tMinMaxFloat m_d4[25];
	// HYPOTHESIS: element type; the bytes show only a 4-byte read.
	int m_458[25];
};

#endif	// tTransporterSystem_h
