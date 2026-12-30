//	tEntityShip.h: tEntityShip, the ship entity.
// Evidence:  class (RTTI; original file unknown). vftable 0x00796f0c (76 slots); the constructor
//            (0x004146a7, in no symbol row) is called from 0x004097a6 with an allocation of
//            0xb10 bytes, and calls tPhysicalEntity's (0x00412f67); the destructor is 0x004158c1.

#ifndef tEntityShip_h
#define tEntityShip_h 1

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_004288d1_Data.h"
#include "unsorted/tShipSpecs.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tValueBase.h"
#include "unsorted/fn_005717f7_vector.h"

class tCloakSystem;
class tCommunicationsOfficerSystem;
class tEngineeringOfficerSystem;
class tHelmOfficerSystem;
class tScienceOfficerSystem;
class tSensorGroupSystem;
class tSecurityOfficerSystem;

// HYPOTHESIS: tTractorSystem (RTTI, vftable 0x0079e2a4, base tRepairableShipSystem) has no header
// of its own yet; only the method the ship calls is declared, until one is written.
class tTractorSystem : public tRepairableShipSystem
{
public:
	// Four parameters (ret 0x10), as in the other system constructors; the fourth is not read.
	tTractorSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
	// vftable 0x0079e2a4 slot 0 (0x004545cf) calls the destructor at 0x004545eb.
	virtual ~tTractorSystem();
	// The overrides the vftable holds in this unit's range (slot = N - 1): 61 (0x004546d8),
	// 62 (0x004547a9), 71 (0x00454864) and 94 (0x004543e9), with the base's signatures.
	virtual void vfunction62();
	virtual void vfunction63();
	virtual float vfunction72();
	virtual float vfunction95();
	// Slots 69 and 89 (0x00455083, 0x004550d5), with the base's signatures.
	virtual float vfunction70();
	virtual float vfunction90(float param_1, int param_2);
	// Slot 38's override (0x004550e7), with the base's signature.
	virtual void vfunction39(float param_1);
	// HYPOTHESIS: a test tEntityShip::vfunction38 (0x00417b57) makes with its two arguments
	// before handing them on.
	bool fn_004546f0(int aID, char aValue);
	void fn_00454f0a();	// HYPOTHESIS: releases the present holder; 0x004546f0 calls it with no argument
	// HYPOTHESIS: releases the tractor lock; tEntityShip::vfunction39 (0x00417b92) calls it when
	// field_144 holds the ID it is given.
	void fn_004546e1();
	// 0x00454851: stores what vftable slot 37 (vfunction38) returns into field_124.
	void fn_00454851();
	// HYPOTHESIS: the argument is an entity ID compared with the one at +0x138 (0x00454803).
	void fn_00454803(int param_1);
	// HYPOTHESIS: a member, from its use of this; no caller is known.
	bool fn_004548b1();

	// HYPOTHESIS: the destructor calls 0x004552cf on this with 1; the symbol table's name for the
	// address (a tNetMsg_kTractorChangeMessage destructor) does not fit a call with an argument.
	void fn_004552cf(bool param_1);	// the function compares the argument as a byte
	// HYPOTHESIS: slot 62 (0x004547a9) calls 0x00454eca on this with no argument; the symbol
	// table's name for the address is a tNetMsg_kTractorChangeMessage destructor.
	void fn_00454eca();
	// HYPOTHESIS: sends the target field_c4's value (0x00454f5b).
	void fn_00454f5b();
	// Slot 22's override (0x0045508f), with the base's signature.
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	// Slot 73's override (0x004d97e4): returns its first float (fld [esp+4]; ret 8).
	virtual float vfunction74(float param_1, float param_2);
	// Slot 75's override (0x00454c5c): takes an amount and returns what is left of it.
	virtual float vfunction76(float param_1, float param_2);
	// HYPOTHESIS: slot 75 (0x00454c5c) calls it on this with no argument.
	void fn_00454930();
	// HYPOTHESIS: an inline read of field_3c; 0x00454c5c copies it through the FPU, the shape of an
	// inline call returning a float, where a plain member copy is a mov.
	float get_3c() const { return field_3c; }

	// tRepairableShipSystem ends at 0x7c and is aligned to 8, so this class starts at 0x80.
	// HYPOTHESIS: a flag; the constructor (0x00454403) clears the byte.
	bool field_80;
	char pad81[0x84 - 0x81];
	// The destructor restores tValueBase's vftable in each of the five values and calls
	// tNotifier's destructor; the constructor's vftable stores give the types.
	tValue<float> field_84;
	tMinMaxFloat field_a0;
	// HYPOTHESIS: the value (+0xdc) is an index; slot 71 (0x00454864) adds the signed byte at
	// 0x008428f4 + it.
	tValue<long> field_c4;
	// The constructor sets it to 1, as field_c4's value and field_14c.
	int field_e0;
	tMinMaxFloat field_e4;
	// HYPOTHESIS: slot 71 (0x00454864) loads the value (+0x120) into field_40; the destructor
	// sets it to 0.
	tValue<float> field_108;
	// HYPOTHESIS: an entity ID (slot 37 returns the ID of the entity slot 33 gives, or -1);
	// slot 62 (0x004547a9) stores -1 here.
	int field_124;
	// HYPOTHESIS: a flag; slot 62 (0x004547a9) tests it for 1 and clears it.
	char field_128;
	char pad129[0x130 - 0x129];
	// A time: the constructor stores the clock at 0x0090bef0 plus 0.025.
	double field_130;
	// HYPOTHESIS: an entity ID; 0x00454803 releases the beam when it changes.
	int field_138;
	// HYPOTHESIS: a handle slot 62 (0x004547a9) hands to slot 13 of the object at 0x0084b47c
	// with the result of slot 36, then clears.
	int field_13c;
	int field_140;
	// HYPOTHESIS: the ID of the entity held by the beam (compared with an ID at 0x00417b92).
	int field_144;
	// HYPOTHESIS: a signed byte cleared to -1 with field_144 (0x004546e1).
	char field_148;
	// HYPOTHESIS: a rotation; tTractorPanel's constructor (0x00492f2f) shows it plus one under the
	// name "mTractorRotate", and field_c4's value under "mTractorPower".
	int field_14c;
#ifdef tTractorSystem_ALLOCATED_SIZE
	// MATCH-ONLY: 0x00449080 allocates 0x158 bytes. Only its unit sets the switch, so that the
	// many other units that include this header see no change.
	// HYPOTHESIS: eight more bytes at the end; no use of them is known.
	char pad150[0x158 - 0x150];
#endif
};
#ifdef tTractorSystem_ALLOCATED_SIZE
typedef char tTractorSystem_size_is_0x158[ sizeof( tTractorSystem ) == 0x158 ? 1 : -1 ];
#else
// HYPOTHESIS: the size (8-byte aligned).
typedef char tTractorSystem_size_is_0x150[ sizeof( tTractorSystem ) == 0x150 ? 1 : -1 ];
#endif

// HYPOTHESIS: the record slot 34 (offset 0x88) of the object at 0xad4 returns; 0x004162b9 reads
// three floats from it, at 0x18, 0x1c and 0x20.
struct tObject_00416d41_bounds
{
	char pad00[0x18];
	float field_18;
	float field_1c;
	float field_20;
};

// HYPOTHESIS: the object slot 86 (offset 0x158) of the object at 0xad4 returns; 0x004162b9 calls
// slot 9 (offset 0x24) for a count.
class tObject_00416d41_list
{
public:
	virtual void vfunction0(); virtual void vfunction1(); virtual void vfunction2();
	virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
	virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8();
	virtual int vfunction9();
	virtual int vfunction10(); virtual void vfunction11(); virtual void vfunction12();
	virtual void vfunction13(); virtual void vfunction14(); virtual void vfunction15();
	virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18();
	virtual void vfunction19(); virtual void vfunction20(); virtual void vfunction21();
	virtual void vfunction22(); virtual void vfunction23(); virtual void vfunction24();
	virtual void vfunction25(); virtual void vfunction26(); virtual void vfunction27();
	virtual void vfunction28(); virtual void vfunction29(); virtual void vfunction30();
	virtual void vfunction31(); virtual void vfunction32(); virtual void vfunction33();
	virtual void vfunction34(); virtual void vfunction35(); virtual void vfunction36();
	virtual void vfunction37(); virtual void vfunction38(); virtual void vfunction39();
	virtual void vfunction40(); virtual void vfunction41(); virtual void vfunction42();
	virtual void vfunction43(); virtual void vfunction44(); virtual void vfunction45();
	virtual void vfunction46(); virtual void vfunction47(); virtual void vfunction48();
	virtual void vfunction49(); virtual void vfunction50(); virtual void vfunction51();
	virtual void vfunction52(); virtual void vfunction53();
	// HYPOTHESIS: slot 54 (offset 0xd8) takes one 4-byte argument; 0x004165e0 passes 0.
	virtual void vfunction54(int param_1);
};

// HYPOTHESIS: the object slot 88 (offset 0x160) of the object at 0xad4 returns; 0x00416085 calls
// slot 116 (offset 0x1d0) with the indices 0 to 3 and compares each result with an entity ID.
class fn_00416085_Object
{
public:
	virtual void vfunction0(); virtual void vfunction1(); virtual void vfunction2();
	virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
	virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8();
	virtual void vfunction9(); virtual void vfunction10(); virtual void vfunction11();
	virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14();
	virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17();
	virtual void vfunction18(); virtual void vfunction19(); virtual void vfunction20();
	virtual void vfunction21(); virtual void vfunction22(); virtual void vfunction23();
	virtual void vfunction24(); virtual void vfunction25(); virtual void vfunction26();
	virtual void vfunction27(); virtual void vfunction28(); virtual void vfunction29();
	virtual void vfunction30(); virtual void vfunction31(); virtual void vfunction32();
	virtual void vfunction33(); virtual void vfunction34(); virtual void vfunction35();
	virtual void vfunction36(); virtual void vfunction37(); virtual void vfunction38();
	virtual void vfunction39(); virtual void vfunction40(); virtual void vfunction41();
	virtual void vfunction42(); virtual void vfunction43(); virtual void vfunction44();
	virtual void vfunction45(); virtual void vfunction46(); virtual void vfunction47();
	virtual void vfunction48(); virtual void vfunction49(); virtual void vfunction50();
	virtual void vfunction51(); virtual void vfunction52(); virtual void vfunction53();
	virtual void vfunction54(); virtual void vfunction55(); virtual void vfunction56();
	virtual void vfunction57(); virtual void vfunction58(); virtual void vfunction59();
	virtual void vfunction60(); virtual void vfunction61(); virtual void vfunction62();
	virtual void vfunction63(); virtual void vfunction64(); virtual void vfunction65();
	virtual void vfunction66(); virtual void vfunction67(); virtual void vfunction68();
	virtual void vfunction69(); virtual void vfunction70(); virtual void vfunction71();
	virtual void vfunction72(); virtual void vfunction73(); virtual void vfunction74();
	virtual void vfunction75(); virtual void vfunction76(); virtual void vfunction77();
	virtual void vfunction78(); virtual void vfunction79(); virtual void vfunction80();
	virtual void vfunction81(); virtual void vfunction82(); virtual void vfunction83();
	virtual void vfunction84(); virtual void vfunction85(); virtual void vfunction86();
	virtual void vfunction87(); virtual void vfunction88(); virtual void vfunction89();
	virtual void vfunction90(); virtual void vfunction91(); virtual void vfunction92();
	virtual void vfunction93(); virtual void vfunction94(); virtual void vfunction95();
	virtual void vfunction96(); virtual void vfunction97(); virtual void vfunction98();
	virtual void vfunction99(); virtual void vfunction100(); virtual void vfunction101();
	virtual void vfunction102(); virtual void vfunction103(); virtual void vfunction104();
	virtual void vfunction105(); virtual void vfunction106(); virtual void vfunction107();
	virtual void vfunction108(); virtual void vfunction109(); virtual void vfunction110();
	virtual void vfunction111(); virtual void vfunction112(); virtual void vfunction113();
	virtual void vfunction114(); virtual void vfunction115();
	virtual tID vfunction116(int aIndex);
	// HYPOTHESIS: a member of this class: 0x0041a164 calls it on what slot 88 returns.
	void fn_004509ac();
};

// HYPOTHESIS: the object slot 83 (offset 0x14c) of the object at 0xad4 returns; 0x00416944 calls
// 0x00437d8d on it for a truth value.
#include "unsorted/fn_00437d8d_Object.h"





// HYPOTHESIS: one of the 25 hardpoint entries slot 57 of the object at 0xad4 returns; 0x004199f4
// calls 0x00419a83 on each with the point found for it, passed by value (three dwords pushed).
// 0x00419a83 stores the point at the unaligned offset 0x137, so the layout is packed.
#pragma pack(push, 1)
class fn_00419a83_Object
{
public:
	void fn_00419a83(tPoint3 aPoint);

	char field_0[0x137];
	tPoint3 field_137;
};
#pragma pack(pop)

// HYPOTHESIS: the object at 0xad4 (0x00416da2 calls through it); only slots 34 and 86 are called
// by 0x004162b9, the slots before them are not known.
class tObject_00416d41_ad4
{
public:
	// HYPOTHESIS: releases the object; the ship's destructor stores the result back in field_ad4.
	virtual tObject_00416d41_ad4 *vfunction0();
	virtual float vfunction1(); virtual void vfunction2();
	virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
	virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8();
	virtual void vfunction9(); virtual void vfunction10();
#ifdef TENTITYSHIP_MESSAGE_MEMBERS	// MATCH-ONLY: set by the unit of 0x00418430 alone, so the others keep the class they had
	virtual void vfunction11(int param_1);	// HYPOTHESIS: takes the entity ID of a deep scan
#else
	virtual void vfunction11();
#endif
	virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14();
	virtual void vfunction15();
	// HYPOTHESIS: a test; 0x00416a0e acts on its result.
	virtual bool vfunction16();
	// tShipSystems's vfunction18 (+0x44) takes the flag; 0x004d52b3 passes 0.
	virtual void vfunction17(bool param_1);
	// HYPOTHESIS: takes two values; 0x004168cc forwards its two arguments.
	virtual void vfunction18(int param_1, int param_2);
	// HYPOTHESIS: takes an entity ID; 0x004168ff passes the ship's target.
	virtual void vfunction19(int param_1);
	// HYPOTHESIS: a yes/no question; 0x004168e2 forwards its argument and the fleet entry's
	// 0x004c3a36 reads the result.
	virtual unsigned char vfunction20(int param_1);
	virtual void vfunction21();
	// HYPOTHESIS: takes a float and returns one; 0x00416bea forwards its argument and drops the result.
	virtual float vfunction22(float param_1);
	virtual void vfunction23();
	virtual void vfunction24();
#ifdef tEntityShip_cpp	// MATCH-ONLY: only unsorted/tEntityShip.cpp calls slot 25
	virtual void vfunction25(float param_1);	// HYPOTHESIS: takes the ship's speed (0x00416e4f)
#else
	virtual void vfunction25();
#endif
	virtual void vfunction26();
	// HYPOTHESIS: returns a record with a float at 0x18; 0x004198e0 reads it.
	virtual tObject_00416d41_bounds *vfunction27();
	// HYPOTHESIS: returns a record with a float at 0x18; 0x0041687b reads it.
	virtual tObject_00416d41_bounds *vfunction28();
	virtual void vfunction29();
	virtual void vfunction30(); virtual void vfunction31(); virtual void vfunction32();
	virtual void vfunction33();
	virtual tObject_00416d41_bounds *vfunction34();
	virtual void vfunction35(); virtual void vfunction36(); virtual void vfunction37();
	virtual void vfunction38(); virtual void vfunction39(); virtual void vfunction40();
	virtual void vfunction41(); virtual void vfunction42(); virtual bool vfunction43();
	virtual void vfunction44(); virtual void vfunction45(); virtual void vfunction46();
	virtual void vfunction47(); virtual void vfunction48(); virtual void vfunction49();
	virtual void vfunction50(); virtual void vfunction51(); virtual void vfunction52();
	virtual void vfunction53(); virtual void vfunction54(); virtual void vfunction55();
	// The ship's table of 0x4a system pointers: 0x00443270 returns entry [a] of the result and
	// 0x0044337b calls slot 10 of it; tShipSystemsExt's slot 56 (0x00448868) returns the start
	// of m584, whose entries the class's own functions read as tIndividualShipSystem pointers.
	virtual tIndividualShipSystem **vfunction56();
	// HYPOTHESIS: returns 25 hardpoint entries, 0 where none is mounted (0x004199f4).
	virtual fn_00419a83_Object **vfunction57();
	virtual void vfunction58();
	virtual void vfunction59(); virtual void vfunction60(); virtual void vfunction61();
	virtual void vfunction62(); virtual void vfunction63(); virtual void vfunction64();
	virtual void vfunction65(); virtual void vfunction66(); virtual void vfunction67();
	virtual void vfunction68(); virtual void vfunction69(); virtual void vfunction70();
	virtual void vfunction71(); virtual void vfunction72(); virtual void vfunction73();
	virtual void vfunction74();
	// HYPOTHESIS: returns the ship's tractor system or 0; tEntityShip::vfunction38 (0x00417b57)
	// calls 0x004546f0, in tTractorSystem's range, on it.
	virtual tTractorSystem *vfunction75();
	// HYPOTHESIS: the ship's engineering officer system or 0; tVariableBtn::vfunction53
	// (0x004d52b3) calls 0x0043b86a on the result (+0x130).
	virtual tEngineeringOfficerSystem *vfunction76();
	// HYPOTHESIS: the ship's security officer system or 0; tHitNRunBtn::vfunction43 (0x004d6adb)
	// calls 0x0043ca2b, in tSecurityOfficerSystem's range, on the result (+0x134).
	virtual tSecurityOfficerSystem *vfunction77();
	// HYPOTHESIS: the ship's weapons officer system; 0x00457026 takes a mine off its supply (+0xd8).
	virtual class tWeaponsOfficerSystem *vfunction78();
	// HYPOTHESIS: the ship's helm officer system; tArea3Panel::vfunction3 (0x0048a9c1) calls
	// 0x0043c6d6, a member of that class, on the result (+0x13c).
	virtual tHelmOfficerSystem *vfunction79();
	// HYPOTHESIS: the ship's communications officer system or 0; tCommunicationsPanel's constructor
	// (0x0048ab3a) calls 0x0043b1eb, in that class's range, on the result (+0x140).
	virtual tCommunicationsOfficerSystem *vfunction80();
	virtual void vfunction81();
	// HYPOTHESIS: the ship's science officer system or 0; 0x0041677d calls 0x0043c798, a member
	// of that class, on the result (+0x148).
	virtual tScienceOfficerSystem *vfunction82();
	// HYPOTHESIS: returns a system or 0; 0x00416944 calls 0x00437d8d on it.
	virtual fn_00437d8d_Object *vfunction83();
	// HYPOTHESIS: returns the ship's sensor group; 0x00415ff4 calls 0x0043eca6 on it.
	virtual tSensorGroupSystem *vfunction84();
	virtual void vfunction85();
	virtual tObject_00416d41_list *vfunction86();
	virtual void vfunction87();
	// HYPOTHESIS: returns an object holding four entity IDs; 0x00416085 reads them.
	virtual fn_00416085_Object *vfunction88();
	virtual class tEngineGroupSystem *vfunction89();	// HYPOTHESIS: the ship's engine group or 0; 0x0044394c calls 0x00439555 on it.
	virtual void vfunction90(); virtual void vfunction91(); virtual void vfunction92();
	// HYPOTHESIS: returns an object whose slot 97 0x00415672 calls.
	virtual void *vfunction93();
	virtual void vfunction94();
	// HYPOTHESIS: returns the ship's cloak system; 0x00416a0e calls 0x00438390 on it.
	virtual tCloakSystem *vfunction95();
	virtual void vfunction96(); virtual void vfunction97(); virtual void vfunction98();
	virtual void vfunction99(); virtual void vfunction100(); virtual void vfunction101();
	virtual void vfunction102(); virtual void vfunction103(); virtual void vfunction104();
	virtual void vfunction105(); virtual void vfunction106(); virtual void vfunction107();
	virtual void vfunction108(); virtual void vfunction109(); virtual void vfunction110();
	virtual void vfunction111(); virtual void vfunction112();
		// HYPOTHESIS: takes a float (0x00414d70 passes 1.0).
		virtual void vfunction113(float aValue);
	virtual void vfunction114(); virtual void vfunction115(); virtual void vfunction116();
	virtual void vfunction117(); virtual void vfunction118(); virtual void vfunction119();
	virtual void vfunction120(); virtual void vfunction121(); virtual void vfunction122();
	virtual void vfunction123(); virtual void vfunction124(); virtual void vfunction125();
	virtual void vfunction126(); virtual void vfunction127(); virtual void vfunction128();
	virtual void vfunction129(); virtual void vfunction130(); virtual void vfunction131();
	virtual void vfunction132(); virtual void vfunction133(); virtual void vfunction134();
	virtual void vfunction135(); virtual void vfunction136(); virtual void vfunction137();
	virtual void vfunction138(); virtual void vfunction139(); virtual void vfunction140();
	// HYPOTHESIS: returns a value tEntityShip::vfunction23 (0x00416c02) passes on.
	virtual int vfunction141();
	virtual void vfunction142(); virtual void vfunction143();
	// HYPOTHESIS: takes the arguments of tEntityShip::vfunction26 and returns a truth value.
	virtual bool vfunction144(short a1, int a2, int a3, int a4, int a5);
	virtual void vfunction145(); virtual void vfunction146();
	// HYPOTHESIS: returns the system at an index (0x004157ee passes 0x31 to 0x49), or 0.
	virtual void *vfunction147(int aIndex);
	virtual void vfunction148();
	// HYPOTHESIS: takes a float (0x004432c7 passes its argument on).
	virtual void vfunction149(float aValue);
	// HYPOTHESIS: returns an integer 0x00414f41 passes on.
	virtual int vfunction150();
	virtual void vfunction151(); virtual void vfunction152(); virtual void vfunction153();
	virtual int vfunction154();
	virtual int vfunction155();

	// HYPOTHESIS: an amount and what it is divided by for a time; 0x0044f412 reads both.
	char pad004[0x820 - 0x4];
	int field_820;
	char pad824[0x82c - 0x824];
	short field_82c;
};

// HYPOTHESIS: the object at 0x1bc; 0x004162b9 calls 0x00426563 on it as a fn_00426141_Class.
class tObject_00426563_1bc
{
public:
	// HYPOTHESIS: the object is a fn_00426141_Class (declared only in fn_00426000.cpp), whose
	// member this is; declared here until that class has a header.
	void fn_00426886(unsigned int aMask);
};

// HYPOTHESIS: the object of 0x20e0 bytes at 0xa44 of the ship, built by 0x004287d9; its class
// is not known. 0x004156e3 calls 0x004288d1 on it before returning it.
class fn_004288d1_Object : public fn_004288d1_Data
{
public:
	fn_004288d1_Object( tEntityShip *pShip );	// 0x004287d9
	~fn_004288d1_Object();	// 0x00428888
	void fn_004288d1();
	void fn_00428b63();
	// 0x004288d1 calls it on itself for a tAngle; it does not read the object.
	int fn_004290da(short param_1);
	// HYPOTHESIS: takes two entity IDs and returns a kind; 0x00517f6e tests it for 0, 1, 2, 8, 9.
	int fn_00428bda(int aID, int aTargetID);
	// HYPOTHESIS: the same kind for a direction; 0x0051bccb hands the result to 0x0051a0b1.
	int fn_00428bf7(tAngle aDirection);
#ifdef fn_004288d1_Object_fn_00428bcc_member	// MATCH-ONLY: for 0x00519c02, which loads this object into ecx for the call; 0x00428bcc is claimed as a free __stdcall function
	tAngle *fn_00428bcc(int index);
#endif
};

// HYPOTHESIS: members are placed by the constructor's stores and the offsets the class's
// functions use; types follow the store (fstp is a float, a byte move a byte, a pointer
// is a pointer) and are guesses where only one is seen. Names are field_<offset>: the
// executable names none of them. 0x1c0 is the ship's specification (the constructor calls
// tShipSpecs's at 0x0040891d there), 0x6ac bytes, so 0x86c is the next member, the one the
// ship systems read through their owner pointer.
//
// The slots whose base declaration was wrong are declared now that tPhysicalEntity and tEntity
// type them: 5 (0x00417bc6), 23 (0x00416c17), 24 (0x00419cc4), 30 to 32 (0x00416d41, 0x00416d75,
// 0x00416da2) and 62 to 65 (0x00415b6b, 0x00414b31, 0x00414b38, 0x004155ed).
class tEntityShip : public tPhysicalEntity
{
public:
	tEntityShip();
	virtual ~tEntityShip();

	virtual void vfunction3();
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	virtual void vfunction5();
	// HYPOTHESIS: takes a float (0x00417bc6 subtracts it from the member at 0xa90).
	virtual void vfunction6(float aValue);
	virtual void vfunction7(tObject_0041018e_arg *param_1, int param_2);
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual void vfunction13(tID aID);
	virtual void vfunction17();
	virtual int vfunction23();
	// HYPOTHESIS: returns a float: 0x00416c17 ends in fld of one of two constants.
	virtual float vfunction24();
	// HYPOTHESIS: takes an entity ID and indexes the entity table with it (0x00419cc4).
	virtual void vfunction25(tID aID);
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);
	virtual tMatrix *vfunction28(bool aValue);
	// HYPOTHESIS: slots 30 and 31 return a truth value (0x00416d41 ends in mov al, 1; 0x00416d75
	// in setne al); slot 32 (0x00416da2) jumps to a slot of the object at 0xad4 and returns
	// its result, or 0.
	virtual bool vfunction31();
	virtual bool vfunction32();
	virtual void *vfunction33();
	virtual void vfunction38(int aID, bool aValue);
	virtual void vfunction39(int aID);

	// Slots 62 to 65 override tPhysicalEntity's (0x00415b6b divides by the float at 0x8a4 after
	// a call through slot 54; 0x00414b31 returns the float at 0xac8); slots 66 to 75 are new in
	// this class (tPhysicalEntity's vftable ends at slot 65).
	virtual float vfunction63();
	virtual float vfunction64();
	// HYPOTHESIS: slot 64 returns the float at 0x8a8.
	virtual float vfunction65();
	// HYPOTHESIS: the original returns a 16-bit angle (0x004155ed ends with xor ax, ax).
	virtual short vfunction66(char param_1);
	virtual void vfunction67(tObject_00413ac3_arg *aView);
	// HYPOTHESIS: a truth value: 0x004160ee ends in mov al, 1 or xor al, al.
	virtual bool vfunction68();
	// HYPOTHESIS: a truth value: 0x00416944 tests it as a byte.
	virtual void vfunction69(bool param_1);
	// HYPOTHESIS: returns the dword at 0x878.
	virtual int vfunction70();
	// HYPOTHESIS: takes an entity (0x00415ff4 reads its ID at 0x1c and looks it up).
	virtual int vfunction71(tEntity *aEntity);
	// HYPOTHESIS: copies the point of the tractor clump for the ID at 0x194 to the address
	// given; 0x00417b2a pops 8 bytes and does not use the second argument.
	virtual void vfunction72(tPoint3 *param_1, float param_2);
	// HYPOTHESIS: the same for a free ship: the way it goes in the time given (0x00417bc6);
	// 0x004556aa passes a zeroed point, then scales the point by slot 54's value.
	virtual void vfunction73(tPoint3 *param_1, float param_2);
	// HYPOTHESIS: a factor from the cloak system's level (0x00416db7); 1.0 without a cloak.
	virtual float vfunction74();
	// HYPOTHESIS: returns the 16-bit value at 0x92e.
	virtual short vfunction75();
	virtual void vfunction76(int param_1);

	// HYPOTHESIS: 0x004103e2 lies in tEntity's range; it is declared here because the headers
	// of tEntity and tPhysicalEntity are outside this lane. It takes the view.
	void fn_004103e2(tObject_00413ac3_arg *aView);
	// HYPOTHESIS: a test of the ship, called by 0x004162b9 to choose between two ways to draw.
	bool fn_00419c87();
	bool fn_00419ca5();
	// HYPOTHESIS: the parameter types of these three, from their stores and callees.
	void fn_00419be7(int aKind);
	void fn_00419c3e(int aValue);
	void fn_00419d82(const char *aName);
	void fn_00419818(const tPoint3 &aPoint);
	void fn_00419873(short param_1, short param_2, short param_3);
	// HYPOTHESIS: a member of this class: it moves the three values at 0x948 towards their targets
	// and adds what each moved to the angle given.
	void fn_00417582(short *param_1, short *param_2, short *param_3, float param_4);
	// HYPOTHESIS: a member of this class (it uses the values at 0x948 and 0xa28 and the object at
	// 0xad4): it advances three phases by their rates and sets the wobble angles at 0x92a.
	void fn_004177cb(float param_1, float param_2, float param_3, float param_4);
#ifdef tEntityShip_cpp
	void fn_004177c8(float param_1, float param_2, float param_3, float param_4);
	void fn_inline_8b8(float aValue) { field_8b8 = aValue; }
	// HYPOTHESIS: an inline scaling of a speed by the kind at 0xa8c; each product in 0x00416e4f loads
	// its float by itself, the way an inline function's argument is.
	float fn_inline_a8c(float aValue) const { return (field_a8c * 100 + 1) * aValue; }
#endif
	// HYPOTHESIS: a member of this class: it reads the entity's ID and position, as 0x004182dd does.
	// It lays a mine at the point, and beams it out when the last argument is set.
	void fn_00417d69(tPoint3 aPoint, tID aMineID, int aType, bool aTransport);
#ifdef tEntityShip_fn_00417ee8_member	// MATCH-ONLY: only unsorted/fn_00417000.cpp sets it, so that no other unit changes
	// HYPOTHESIS: a member of this class, as above: it sends units to the target.
	void fn_00417ee8(int aKind, tID aTargetID, int aCount, tID aOtherID, int aFlag);
	// HYPOTHESIS: an inline reader of the ID: 0x00417ee8 loads it into a register before the push.
	tID fn_inline_1c() const { return fID; }
#endif
	void fn_004198e0();
	void fn_0041994b();
	void fn_004199f4();
	// HYPOTHESIS: takes the ID of the entity 0x00416a0e acted for; the symbol table names 0x00419e84
	// a destructor of tNetMsg_kSendVoice, which its callers' use contradicts.
	void fn_00419e84(int aID);
	// HYPOTHESIS: a member of this class: it sets the floats at 0x8b4, 0x8b8 and 0x8c4 for one of
	// nine kinds and keeps the kind at 0xa40.
	void fn_00419aa0(int aKind);
	// HYPOTHESIS: starts one of the four timers 0x0041a0d4 runs down, taking 50 off 0x8b8.
	void fn_0041a061();
	void fn_0041a0d4();
	// HYPOTHESIS: a member of this class, by the object at 0xad4 it works through.
	void fn_0041a164();
	void fn_00414b47(int param_1);
	// HYPOTHESIS: queues a movement message; callers reach it through tObject_0042496f.
	// HYPOTHESIS: sets the flag at +0x5c of the object at +0x14, if there is one.
	void fn_00419d71(char aFlag);
#ifdef tEntityShip_fn_00414bab_member	// MATCH-ONLY: only unsorted/tEntityShip.cpp sets it, since the declaration changes 0x00458b0c
	bool fn_00414bab(short aCenter, short aAngle, int aSpan);
#endif
	void fn_00414bfa(tNetMsg *aMsg);
	void fn_00414cad(tNetMsg *aMsg);
	void fn_00414cf5(tNetMsg *aMsg);
	// HYPOTHESIS: reads the ship's weapon groups from its file, or sorts the 25 hardpoints into them.
	void fn_00414d96();
	void fn_00414d2f(tNetMsg *aMsg);
	int fn_00414d69();
	// HYPOTHESIS: an integer 0x00512404 (tAIFusionOfficer's slot 12) compares for two ships.
	int fn_00414f41();
	tPoint3 fn_00415479();
	// HYPOTHESIS: returns aPoint (the original leaves it in eax on both paths).
	tPoint3 *fn_0041553a(tPoint3 *aPoint, char *aFlag);
	void fn_004155c1(tPoint3 *aPoint);
	void fn_00415628(short param_1, int param_2);
	void fn_0041563f(int param_1);
	void fn_00415652(int param_1);
	int fn_00415672(int param_1);
	int fn_004156b8(int param_1);
	fn_004288d1_Object *fn_004156e3();
	// HYPOTHESIS: a member of this class, by the members it sets: it gives the ship its control, the
	// visuals of the model named and of its broken form, and the object at 0x1bc.
	void fn_004156f9(const char *aName);
	int fn_004157ee(int param_1, int param_2, int param_3);
	// HYPOTHESIS: whether a system of type 0x15 has any charge; the largest goes to *aLargest.
	bool fn_0041584e(int *aLargest);
	// HYPOTHESIS: orders two ships by the ratio of slot 13 to slot 62, then by radius and ID.
	bool fn_00415aed(tEntityShip *aOther);
	// HYPOTHESIS: moves the ship's vertical offset (the z of the point 0x004130d0 returns) away from
	// the ships it would run into, or back to 0 while the ship stands still.
	void fn_00415b96();
	void fn_00419e4a(int param_1);
	// HYPOTHESIS: a member of this class: it lies among this class's functions and reads the
	// entity's ID and position. It beams a mine out to the point; the last argument is not read.
	void fn_004182dd(int aType, tID aMineID, tPoint3 aPoint, int param_4);
#ifdef TENTITYSHIP_MESSAGE_MEMBERS	// MATCH-ONLY: as above
	// HYPOTHESIS: a member of this class, by the call in 0x00418430, which hands it the five
	// members of a kTransportMen message.
	void fn_00417ee8(int param_1, int param_2, int param_3, int param_4, int param_5);
	// HYPOTHESIS: inline writers of seven floats: 0x00418430 copies each through the FPU, the way
	// an inline function's float argument is copied. The original names are not known.
	void fn_inline_8a0(float aValue) { field_8a0 = aValue; }
	void fn_inline_8a4(float aValue) { field_8a4 = aValue; }
	void fn_inline_8a8(float aValue) { field_8a8 = aValue; }
	void fn_inline_8ac(float aValue) { field_8ac = aValue; }
	void fn_inline_8b0(float aValue) { field_8b0 = aValue; }
	void fn_inline_8b4(float aValue) { field_8b4 = aValue; }
	void fn_inline_8b8(float aValue) { field_8b8 = aValue; }
#endif
	// HYPOTHESIS: returns fID; the symbol table's class for the address is only one of those whose
	// vftables hold it.
	tID fn_00754a9b();
	bool fn_00416085();
	void fn_004160c2();
	void fn_004165b7();
	void fn_004165d4();
	// HYPOTHESIS: takes no argument; 0x004165e0 calls it when the ship dies with field_add set.
	void fn_0041677d();
	void fn_0041687b();
	double fn_0041689a(int param_1);
	void fn_004168b5(double param_1, int param_2);
	void fn_004168cc(int param_1, int param_2);
	unsigned char fn_004168e2(int param_1);
	void fn_004168f4();
	void fn_00416bea(float param_1);

	// HYPOTHESIS: inline readers of six floats: 0x00422edb copies each through the FPU, the way
	// an inline function's float result is copied. The original names are not known.
	float fn_inline_8a0() const { return field_8a0; }
	float fn_inline_8a4() const { return field_8a4; }
	float fn_inline_8ac() const { return field_8ac; }
	float fn_inline_8b0() const { return field_8b0; }
	float fn_inline_8b4() const { return field_8b4; }
	float fn_inline_8b8() const { return field_8b8; }

	// 0x1bc is cleared by the constructor.
	tObject_00426563_1bc *field_1bc;
	tShipSpecs field_1c0;
	int field_86c;
	int field_870;
	int field_874;
	int field_878;
	bool field_87c;
	// HYPOTHESIS: a string: the name of the ship's weapon group file (0x00414d96 and the destructor
	// append it to "assets\WeaponGroups\").
	char field_87d[0x8a0 - 0x87d];
	float field_8a0;
	float field_8a4;
	float field_8a8;
	float field_8ac;
	float field_8b0;
	float field_8b4;
	float field_8b8;
	float field_8bc;
	float field_8c0;
	float field_8c4;
	float field_8c8;
	tPoint3 field_8cc;
	tPoint3 field_8d8;
	float field_8e4;
	tPoint3 field_8e8;
	tPoint3 field_8f4;
	tPoint3 field_900;
	tPoint3 field_90c;
	tPoint3 field_918; float field_924;	// HYPOTHESIS: a test point and its signed radius (0x00422737)
	short field_928;
	short field_92a;
	short field_92c;
	short field_92e;
	float field_930;
	int field_934;
	int field_938;
	char pad93c[0x940 - 0x93c];
	float field_940;
	int field_944;
	float field_948[12];
	// HYPOTHESIS: the time 0x00428b63 was last called on the object at 0xa44 (0x00415e63).
	double field_978;
	tMatrix field_980;
	tMatrix field_9c4;
	int field_a08;
	bool field_a0c;
	char pada0d[0xa10 - 0xa0d];
	int field_a10;
	bool field_a14;
	char pada15[0xa18 - 0xa15];
	// HYPOTHESIS: four objects the constructor allocates, of 8, 16, 8 and 8 bytes, each with a
	// vftable of its own (0x00796efc, 0x00796eec, 0x00796edc, 0x00796ecc); their classes are
	// not known.
	void *field_a18;
	void *field_a1c;
	void *field_a20;
	void *field_a24;
	// HYPOTHESIS: the strength of the wobble on each axis: the target (0 or 1), then the present
	// value, which 0x004177cb moves towards it.
	float field_a28[3];
	float field_a34[3];
	int field_a40;
	// HYPOTHESIS: an object of 0x20e0 bytes, built by 0x004287d9 with this entity.
	fn_004288d1_Object *field_a44;
	char pada48[0xa54 - 0xa48];
	// HYPOTHESIS: records of 100 bytes, allocated and cleared by 0x00414b47.
	void *field_a54[10];
	float field_a7c;
	float field_a80;
	float field_a84;
	float field_a88;
	int field_a8c;
	float field_a90;
	int field_a94;
	// HYPOTHESIS: five doubles set from the global time at 0x00c7c148 by the constructor.
	double field_a98[5];
	double field_ac0;
	float field_ac8;
	int field_acc;
	int field_ad0;
	// HYPOTHESIS: the object 0x00448e4b returns when given this entity and 0.
	tObject_00416d41_ad4 *field_ad4;
	bool field_ad8;
	bool field_ad9;
	bool field_ada;
	bool field_adb;
	bool field_adc;
	bool field_add;
	char padade[0xae0 - 0xade];
	fn_005717f7_vector field_ae0;
	bool field_af0;
	char padaf1[0xaf4 - 0xaf1];
	int field_af4;
	// HYPOTHESIS: four timers: whether each is running, and the time it has left (0x0041a0d4).
	bool field_af8[4];
	float field_afc[4];
	float field_b0c;
};

typedef char tEntityShip_size_is_0xb10[ sizeof( tEntityShip ) == 0xb10 ? 1 : -1 ];

#endif	// tEntityShip_h
