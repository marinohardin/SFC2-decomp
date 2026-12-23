//	entity_physical.h: tPhysicalEntity, the physical entity, and the objects its members point to.
// Evidence:  the original header of tPhysicalEntity is not known; it sits beside the unit that
//            defines most of its functions.

#ifndef entity_physical_h
#define entity_physical_h 1

#include "unsorted/tEntity.h"
#include "unsorted/tListMember.h"
// HYPOTHESIS: the object 0x00413ac3 is given; only slot 57 (offset 0xe4) is called, with
// the result of 0x00413b34.
class tObject_00413ac3_arg
{
public:
	virtual void vfunction0(); virtual void vfunction1(); virtual void vfunction2();
	virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
	virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8();
	virtual void vfunction9(); virtual void vfunction10(); virtual void vfunction11();
	virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14();
	virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17();
	virtual int vfunction18(int aValue);
	virtual void vfunction19();
	virtual int vfunction20(int aValue);
	virtual void vfunction21(); virtual void vfunction22(); virtual void vfunction23();
	virtual void vfunction24(); virtual void vfunction25(); virtual void vfunction26();
	virtual void vfunction27(); virtual void vfunction28(); virtual void vfunction29();
	virtual void vfunction30(); virtual void vfunction31(); virtual void vfunction32();
	virtual void vfunction33(); virtual void vfunction34(); virtual void vfunction35();
	virtual void vfunction36(); virtual void vfunction37(); virtual void vfunction38();
	virtual void vfunction39(); virtual void vfunction40(); virtual void vfunction41();
	virtual void vfunction42(); virtual void vfunction43(); virtual void vfunction44();
	virtual void vfunction45();
	// HYPOTHESIS: sets a one-byte state and returns the previous one; tMyHud3D::vfunction6
	// (0x004b2725) passes 0 and restores the result afterwards.
	virtual bool vfunction46(bool aValue);
	virtual void vfunction47();
	virtual void vfunction48(); virtual void vfunction49(); virtual void vfunction50();
	virtual void vfunction51(); virtual void vfunction52(); virtual void vfunction53();
	// HYPOTHESIS: sets a matrix; tMyHud3D::vfunction4 (0x004b14db) passes back a copy of
	// the one vfunction55 returned.
	virtual void vfunction54(tMatrix *aMatrix);
	// HYPOTHESIS: returns a matrix; tMyHud3D::vfunction2 (0x004b0a39) transforms a point by it.
	virtual tMatrix *vfunction55();
	virtual void vfunction56();
	virtual void vfunction57(void *aValue);
	// HYPOTHESIS: slots 58 to 77 as tAICaptain's 0x005200c8 calls them to draw lines: 18 and 20
	// set a state and return the old one, 67 begins a set of lines and says whether to draw
	// them, 68 ends it, 69 adds a vertex, 76 sets a colour and 77 takes a value.
	virtual void vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64();
	virtual void vfunction65();
	virtual void vfunction66();
	// HYPOTHESIS: takes an int and returns a truth value; 0x004b0a39 draws only when
	// vfunction67(7) is true, and closes with vfunction68.
	virtual bool vfunction67(int aValue);
	virtual void vfunction68();
	// HYPOTHESIS: takes a vertex position (x, y, z); 0x004b0e1b calls it after vfunction73.
	virtual void vfunction69(float aX, float aY, float aZ);
	// HYPOTHESIS: takes a vertex position as a point; tMyHud3D::fn_004b1692 (0x004b1692)
	// passes one after each vfunction76 colour.
	virtual void vfunction70(tPoint3 *aPoint);
	virtual void vfunction71();
	virtual void vfunction72();
	// HYPOTHESIS: takes a texture coordinate (u, v) for the next vertex.
	virtual void vfunction73(float aU, float aV);
	virtual void vfunction74();
	virtual void vfunction75();
	// HYPOTHESIS: takes a colour (three floats); 0x004b0e1b passes one level three times.
	virtual void vfunction76(float aR, float aG, float aB);
	// HYPOTHESIS: takes one 4-byte argument; 0x004b0a39 passes 0.
	virtual void vfunction77(int aValue);
};

// HYPOTHESIS: the object that 0x00413a8d stores at 0x88 of the entity; slot 9 (offset 0x24)
// returns a float, and 0x00413ac3 calls slot 6 (offset 0x18).
class tObject_00413a8d_arg
{
public:
	virtual void vfunction0();
	// HYPOTHESIS: slot 1 (offset 4) disposes of the object and returns the pointer to store
	// in its place; the destructor 0x00413de0 stores the result back at 0x88.
	virtual tObject_00413a8d_arg *vfunction1();
	virtual void vfunction2();
	virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
	// HYPOTHESIS: (object, float, flag); 0x00413ac3 passes the object it was given, 0.0 and 0.
	virtual void vfunction6(tObject_00413ac3_arg *aObject, float aValue, int aFlag);
	// HYPOTHESIS: (object, float, float, flag); 0x004162b9 passes the object, the result of
	// tEntityShip's slot 73, 0.0 or 1.0 minus a ratio, and a flag.
	virtual void vfunction7(tObject_00413ac3_arg *aObject, float aValue1, float aValue2, int aFlag);
	virtual void vfunction8();
	virtual float vfunction9();
	// HYPOTHESIS: looks up a named point ("HardPoint%d") and returns whether it was found;
	// 0x004199f4 passes a tPoint3 to fill and the name.
	virtual bool vfunction10(tPoint3 *aPoint, const char *aName);
	virtual void vfunction11(); virtual void vfunction12();
	virtual void vfunction13(); virtual void vfunction14(); virtual void vfunction15();
	virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18();
	virtual void vfunction19(); virtual void vfunction20(); virtual void vfunction21();
	virtual void vfunction22(); virtual void vfunction23(); virtual void vfunction24();
	// HYPOTHESIS: slots 25 and 26 return floats; 0x004160ee subtracts the second from the first.
	virtual float vfunction25();
	virtual float vfunction26();
};

// HYPOTHESIS: the object at 0x8c of the entity; the destructor 0x00413de0 disposes of it
// through slot 1 (offset 4) and stores the result back, as it does for the one at 0x88.
class tObject_00413de0_8c
{
public:
	virtual void vfunction0();
	virtual tObject_00413de0_8c *vfunction1();
};

// The class of the member at 0x1a4, from its vftable (0x007958b0) and the slot names the
// analysis gives it; only the slot order is known, not the parameter types.
class tDynamicMemoryFreeList
{
public:
	// The constructor of tPhysicalEntity (0x00412f67) holds it inline.
	tDynamicMemoryFreeList();
	// HYPOTHESIS: an inline destructor that empties the list; the destructor 0x00413de0
	// stores this vftable and calls mClearList (slot 18) directly for the member at 0x1a4.
	virtual ~tDynamicMemoryFreeList();
	virtual void vfunction2();
	virtual void *vfunction3();	// HYPOTHESIS: the first member; 0x00413614 walks the list from it
	virtual tListMember *vfunction4();	// HYPOTHESIS: the last member; 0x006267b0 wraps to it
	virtual tListMember *mGetPreviousListMember(tListMember *aMember);
	virtual tListMember *mGetNextListMember(tListMember *aMember);
	virtual tListMember *mGetPreviousCircularListMember(tListMember *aMember);
	virtual tListMember *mGetNextCircularListMember(tListMember *aMember);
	virtual tListMember *mGetListMemberAtThisIndex(long index);
	virtual unsigned char mAddToFrontOfList(tListMember *aMember);
	virtual unsigned char mAddToBackOfList(tListMember *aMember);
	virtual unsigned char mInsertAfterListMember(tListMember *aListMember, tListMember *aMember);
	virtual unsigned char mInsertBeforeListMember(tListMember *aMember, tListMember *aListMember);
	virtual unsigned char mRemoveFromList(tListMember *aMember);
	virtual unsigned char mIsListMember(tListMember *aMember);
	virtual bool vfunction16();
	virtual long vfunction17();	// HYPOTHESIS: the member count; 0x0043666d returns field_0xc
	virtual long mGetZeroIndexedListMemberPosition(tListMember *aMember);
	virtual void mClearList();
	virtual void mDeleteListMembers();
	virtual void vfunction21();
	virtual void mDumpList();

	// HYPOTHESIS: first member, last member and member count, from mAddToFrontOfList (0x00626810).
	tListMember *field_0x4;
	tListMember *field_0x8;
	long field_0xc;
};

inline tDynamicMemoryFreeList::tDynamicMemoryFreeList()
{
	field_0xc = 0;
	field_0x4 = 0;
	field_0x8 = 0;
}

// The original also holds an instance (0x00407cf1, with its deleting destructor 0x00407d14),
// claimed here; one definition, the same in every unit, so every copy is a COMDAT any will do.
// FUNCTION: STARFLEETOP 0x00407d14
// FUNCTION: STARFLEETOP 0x00407cf1
inline tDynamicMemoryFreeList::~tDynamicMemoryFreeList() { mClearList(); }

class tPhysicalEntity: public tEntity
{
public:
public:
	// HYPOTHESIS: the slots not yet recovered are placeholders that keep the vftable order;
	// vfunctionN is slot N-1 of the vftable; slot 0 is the scalar deleting destructor. Slots 1
	// to 21 are tEntity's; the ones this class overrides are declared here.
	tPhysicalEntity();
	virtual ~tPhysicalEntity();
	virtual void vfunction3();
	// HYPOTHESIS: draws the model through the object passed in; its type is not known.
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	virtual void vfunction5();
	virtual void vfunction7(tObject_0041018e_arg *param_1, int param_2);
	virtual void vfunction11(tSFCStream &s, int32u mode);
	// HYPOTHESIS: returns an integer; 0x0041351b subtracts from its result in eax.
	virtual int vfunction23();
	// HYPOTHESIS: returns a float: 0x00414205 divides by an int with fidiv, and tEntityShip's
	// override (0x00416c17) loads float constants.
	virtual float vfunction24();
	// HYPOTHESIS: takes an entity ID; every override ends with ret 4, and tEntityShip's
	// (0x00419cc4) indexes the entity table with it.
	virtual void vfunction25(tID aID);
	// HYPOTHESIS: five arguments; the first is 2 bytes, pushed unextended by 0x00413614.
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);
	// HYPOTHESIS: (source ID, direction, amount, seed, flags), from the tNetMsg_kDamage it
	// fills; 0x00413448 passes (-1, 0, 10001, 0, 12).
	virtual void vfunction27(int aID, short aDirection, unsigned aAmount, int aSeed, char aFlags);
	// HYPOTHESIS: the flag 0x00413b34 takes, passed on unchanged, with its matrix returned;
	// vfunction29 transforms a point by the result.
	virtual tMatrix *vfunction28(bool aValue);
	// HYPOTHESIS: returns the point transformed by the matrix from vfunction28(aValue).
	virtual tPoint3 vfunction29(const tPoint3 &aPoint, bool aValue);
	// HYPOTHESIS: returns the point rotated by the matrix 0x00413b34 builds.
	virtual tPoint3 vfunction30(const tPoint3 &aPoint);
	// HYPOTHESIS: slots 30 and 31 return a truth value in al (the default 0x004bc9b0 and
	// 0x0046c44f are xor al, al; tEntityShip's and tEntity_Seeker's end in mov al, 1 or sete al).
	virtual bool vfunction31();
	virtual bool vfunction32();
	// HYPOTHESIS: slot 32 returns a pointer or an int: the default (0x00402fa5) is xor eax, eax
	// and tEntityShip's override (0x00416da2) jumps to a slot of the object at 0xad4.
	virtual void *vfunction33();
	// HYPOTHESIS: returns the member at 0x10c, archived as "fNumberWeAreTractoring".
	virtual int vfunction34();
	// HYPOTHESIS: whether the ID is among the field_0x10c IDs at field_0x100 (the IDs this
	// entity tractors, since 0x10c is archived as "fNumberWeAreTractoring").
	virtual bool vfunction35(int aID);
	virtual void vfunction36(int aID);
	virtual void vfunction37(int aID);
	virtual void vfunction38(int aID, bool aValue);
	virtual void vfunction39(int aID);
	// HYPOTHESIS: returns a pointer to the member at 0x11c; its type is not known.
	virtual int *vfunction40();
	// HYPOTHESIS: takes one argument (ret 4) and passes it with the member at 0x11c to
	// 0x007364c0; its type is not known.
	virtual void vfunction41(int aValue);
	// HYPOTHESIS: returns the name buffer at 0x13c that vfunction43 sets.
	virtual char *vfunction42();
	virtual void vfunction43(char *aName);
	// HYPOTHESIS: returns the name buffer at 0x15c that vfunction45 sets.
	virtual char *vfunction44();
	virtual void vfunction45(char *aName);
	// HYPOTHESIS: takes an entity and its ID; vfunction50 calls it for each entity in a list.
	virtual void vfunction46(tPhysicalEntity *aEntity, int aID);
	// HYPOTHESIS: takes an entity ID; vfunction52 calls it on each entity in a list.
	virtual void vfunction47(int aID);
	virtual void vfunction48();
	// HYPOTHESIS: the argument is another entity; 0x00413ea8 reads its flags at 0x18, its
	// team at 0x60 and calls its slots 22 and 11.
	virtual bool vfunction49(tPhysicalEntity *aEntity);
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53(tID aID);
	// HYPOTHESIS: stores its argument in the float member at 0x17c that vfunction55 returns.
	virtual void vfunction54(float aValue);
	// The original loads the member at 0x17c with fld, so the member is a float.
	virtual float vfunction55();
	// HYPOTHESIS: sets the tPoint3 member at 0x198 from three coordinates; the original
	// takes the member's address first, as an inlined tPoint3::mSet does.
	virtual void vfunction56(float aX, float aY, float aZ);
	// HYPOTHESIS: returns by value the tPoint3 member at 0x198 that vfunction56 sets; the
	// original copies it through the hidden return pointer and returns that pointer.
	virtual tPoint3 vfunction57();
	virtual void vfunction58();
	// HYPOTHESIS: returns the 4-byte member at 0x18c, loaded with mov eax, so an integer or
	// pointer; its meaning is not known.
	virtual int vfunction59();
	// HYPOTHESIS: sets the ID at 0x18c that vfunction59 returns.
	virtual void vfunction60(int aID);
	// HYPOTHESIS: sets the one-byte flag at 0x190; its meaning is not known.
	virtual void vfunction61();
	// HYPOTHESIS: clears the one-byte flag at 0x190 that vfunction61 sets.
	virtual void vfunction62();
	// Slots 62, 64 and 65 are pure in the original: this class's vftable holds 0x00737f86
	// (_purecall) in them. The vftable has 66 slots, 0 to 65; tEntity_Weapon, tEntity_Seeker
	// and tEntityShip override these three.
	// HYPOTHESIS: returns a float (tEntity_Seeker's override 0x0041e09b loads the member at 0x260,
	// tEntityShip's 0x00415b6b divides by one; the default shared by the weapons, 0x00504078,
	// loads a constant).
	virtual float vfunction63() = 0;
	// HYPOTHESIS: forwards to vfunction63 through the vftable (0x00410667 is mov eax, [ecx];
	// jmp [eax+0xf8]), so it returns a float as well; tEntityShip overrides it (0x00414b31).
	virtual float vfunction64();
	// HYPOTHESIS: returns a float: the shared default 0x00504078 and tEntityShip's override
	// 0x00414b38 both end in fld.
	virtual float vfunction65() = 0;
	// HYPOTHESIS: returns a 16-bit value and takes a byte (ret 4): tEntityShip's override
	// (0x004155ed) tests byte [esp+8] and returns an angle in ax; the default (0x0041c23c) is
	// xor ax, ax.
	virtual short vfunction66(char aValue) = 0;

	// HYPOTHESIS: the parameter type and the return type; 0x004105dd pushes its one
	// argument unchanged, and 0x00413ac3 passes the result to its object's slot 57.
	tMatrix *fn_00413b34(bool aValue);

	// HYPOTHESIS: returns by value the first column of the matrix from fn_00413b34(true).
	tPoint3 fn_00413bc1();
	// HYPOTHESIS: a non-virtual member; its vftable slot, if it has one, is not recovered.
	void fn_00413a8d(tObject_00413a8d_arg *aObject);

	// HYPOTHESIS: the base entity's override of the same slot (tEntity::vfunction3), called
	// directly.
	void fn_004101d3();
	tPoint3 fn_004130d0();
	tPoint3 fn_004130f1();

	// HYPOTHESIS: a member of the list at 0x1a4, one per tractor beam: the beam entity's ID
	// and the target's, as 0x00413614 fills them; the two links are cleared on construction.
	class tTractorItem : public tListMember
	{
	public: tTractorItem() {}
		tTractorItem *scalar_deleting_destructor(unsigned char flags);
		tID fEntityID; tID fTargetID; };
	// HYPOTHESIS: called with 0x2000 when a beam locks on a ship and 0x4000 when it lets go.
	void fn_004102d9(int aFlag, tID aID, int a3, int a4, int a5);
	// HYPOTHESIS: the object set by 0x00413a8d; its type is not known.
	tObject_00413a8d_arg *field_0x88;
	tObject_00413de0_8c *field_0x8c;
	// HYPOTHESIS: three 2-byte members, archived with a size of 2.
	short field_0x90;
	short field_0x92;
	short field_0x94;
	char field_0x96[0x2];
	// HYPOTHESIS: the entity's matrix, rebuilt by 0x00413b34 at most once per value of the
	// global at 0x00c7c140, which it stores at 0xdc.
	tMatrix field_0x98;
	int field_0xdc;
	// Three 2-byte members and two points, as the constructor (0x00412f67) clears them.
	// 0x00413112 keeps the previous value of the first point in the second.
	short field_0xe0;
	short field_0xe2;
	short field_0xe4;
	tPoint3 field_0xe6;
	tPoint3 field_0xf2;
	char field_0xfe[0x2];
	// HYPOTHESIS: an array of field_0x10c ints, allocated when reading.
	int *field_0x100;
	int field_0x104;
	// HYPOTHESIS: an int set from vfunction38's flag argument, widened with movzx.
	int field_0x108;
	int field_0x10c;
	bool field_0x110;
	char field_0x111[0x3];
	int field_0x114;
	int field_0x118;
	int field_0x11c;
	char field_0x120[0x1c];
	// HYPOTHESIS: a 32-character name buffer; vfunction43 copies at most 31 characters into it.
	char field_0x13c[0x20];
	// HYPOTHESIS: a second 32-character name buffer; vfunction45 copies at most 31
	// characters into it.
	char field_0x15c[0x20];
	float field_0x17c;
	// HYPOTHESIS: an array of field_0x10c ints, allocated when reading.
	int *field_0x180;
	int field_0x184;
	int field_0x188;
	int field_0x18c;
	// HYPOTHESIS: a one-byte flag, since vfunction61 stores 1 into it with a byte move.
	bool field_0x190;
	char field_0x191[0x3];
	int field_0x194;
	tPoint3 field_0x198;
	tDynamicMemoryFreeList field_0x1a4;
	int field_0x1b4;
	int field_0x1b8;
};
#endif	// entity_physical_h
