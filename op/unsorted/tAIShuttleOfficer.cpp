// Unit:      unsorted/tAIShuttleOfficer.cpp
// Functions: 0x0051ae36 to 0x0051b152, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/fn_0090be9c_type.h"

extern long g_0083bb28;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: what fn_0051b071_Object returns by index; only slot 8 (offset 0x1c), which returns
// the value compared, is known.
class fn_0051b071_Item
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual int vfunction8();
};

// HYPOTHESIS: the object 0x0051b071 walks; its class is not known. Only slot 138 (offset 0x224),
// which returns the item at an index or null, is used.
class fn_0051b071_Object
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
	virtual void vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();
	virtual void vfunction42();
	virtual void vfunction43();
	virtual void vfunction44();
	virtual void vfunction45();
	virtual void vfunction46();
	virtual void vfunction47();
	virtual void vfunction48();
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53();
	virtual void vfunction54();
	virtual void vfunction55();
	virtual void vfunction56();
	virtual void vfunction57();
	virtual void vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64();
	virtual void vfunction65();
	virtual void vfunction66();
	virtual void vfunction67();
	virtual void vfunction68();
	virtual void vfunction69();
	virtual void vfunction70();
	virtual void vfunction71();
	virtual void vfunction72();
	virtual void vfunction73();
	virtual void vfunction74();
	virtual void vfunction75();
	virtual void vfunction76();
	virtual void vfunction77();
	virtual void vfunction78();
	virtual void vfunction79();
	virtual void vfunction80();
	virtual void vfunction81();
	virtual void vfunction82();
	virtual void vfunction83();
	virtual void vfunction84();
	virtual void vfunction85();
	virtual void vfunction86();
	virtual void vfunction87();
	virtual void vfunction88();
	virtual void vfunction89();
	virtual void vfunction90();
	virtual void vfunction91();
	virtual void vfunction92();
	virtual void vfunction93();
	virtual void vfunction94();
	virtual void vfunction95();
	virtual void vfunction96();
	virtual void vfunction97();
	virtual void vfunction98();
	virtual void vfunction99();
	virtual void vfunction100();
	virtual void vfunction101();
	virtual void vfunction102();
	virtual void vfunction103();
	virtual void vfunction104();
	virtual void vfunction105();
	virtual void vfunction106();
	virtual void vfunction107();
	virtual void vfunction108();
	virtual void vfunction109();
	virtual void vfunction110();
	virtual void vfunction111();
	virtual void vfunction112();
	virtual void vfunction113();
	virtual void vfunction114();
	virtual void vfunction115();
	virtual void vfunction116();
	virtual void vfunction117();
	virtual void vfunction118();
	virtual void vfunction119();
	virtual void vfunction120();
	virtual void vfunction121();
	virtual void vfunction122();
	virtual void vfunction123();
	virtual void vfunction124();
	virtual void vfunction125();
	virtual void vfunction126();
	virtual void vfunction127();
	virtual void vfunction128();
	virtual void vfunction129();
	virtual void vfunction130();
	virtual void vfunction131();
	virtual void vfunction132();
	virtual void vfunction133();
	virtual void vfunction134();
	virtual void vfunction135();
	virtual void vfunction136();
	virtual void vfunction137();
	virtual fn_0051b071_Item *vfunction138(int aIndex);
};

bool fn_0051b071(fn_0051b071_Object *aList, int aValue);
bool fn_0051b0a4(tObject_0042496f *aShip, unsigned short aCount);
bool fn_0051b112(tObject_0042496f *aShip);

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e658; its name is not known.
// FUNCTION: STARFLEETOP 0x0051ae13
// FUNCTION: STARFLEETOP 0x0051ae24
g_0096d858_Owner g_0096e658;

// HYPOTHESIS: converts a plain shuttle into a sensor decoy (kind 3) when the target has drones or
// a weapon of type 0 to 7, and into a scatter pack (kind 2) when the ship has six drones to load.
// FUNCTION: STARFLEETOP 0x0051ae36
tAIShuttleOfficer::tAIShuttleOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	field_0x1c = 0.0f;
}

// FUNCTION: STARFLEETOP 0x0051ae87
void tAIShuttleOfficer::vfunction2(int *param_1, int param_2)
{
	if (fField0c < 0.3 || g_0090be9c->fn_004105b4() > fField0c)
		return;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
	if (!ship || !ship->field_0xad4 || !target)
		return;
	tShuttleBaySystem *bay = (tShuttleBaySystem *)ship->field_0xad4->vfunction89();
	if (!bay)
		return;
	short count = fn_004a9f1d(fShipID, 0);
	if (count == 0 && !bay->vfunction138(0))
		return;
	bool decoy = fn_0051b0a4(target, 2) || fn_0051b112(target);
	bool scatterPack = fn_0051b0a4(ship, 6);
	if (decoy)
	{
		bool ready = fn_004a9f1d(fShipID, 3) > 0;
		if (!ready)
			ready = fn_0051b071((fn_0051b071_Object *)bay, 3);
		if (!ready)
		{
			if (count == 0)
				((tShuttleConversionBase *)bay->vfunction138(0))->vfunction5();
			tShuttleConversionBase *conversion = fn_004aa2ac((tEntity *)ship, 0, 3);
			if (conversion)
			{
				if (conversion->vfunction3() && conversion->vfunction4())
					((tShuttleBaySystem *)ship->field_0xad4->vfunction89())->vfunction137((int)conversion);
				else
					delete conversion;
			}
		}
	}
	if (scatterPack && fField0c > 0.3 && !fn_0051b071((fn_0051b071_Object *)bay, 2))
	{
		tShuttleConversionBase *conversion = fn_004aa2ac((tEntity *)ship, 0, 2);
		if (conversion)
		{
			if (conversion->vfunction3() && conversion->vfunction4())
				((tShuttleBaySystem *)ship->field_0xad4->vfunction89())->vfunction137((int)conversion);
			else
				delete conversion;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051b071
bool fn_0051b071(fn_0051b071_Object *aList, int aValue)
{
	fn_0051b071_Item *item;
	for (int i = 0; (item = aList->vfunction138(i)) != 0; i++)
	{
		if (item->vfunction8() == aValue)
			return true;
	}
	return false;
}

// HYPOTHESIS: says whether the ship's drone racks together hold at least aCount, counting each
// rack's field_480 less the offset at 0x0083bb28.
// FUNCTION: STARFLEETOP 0x0051b0a4
bool fn_0051b0a4(tObject_0042496f *aShip, unsigned short aCount)
{
	tBaseWeapon **weapons = 0;
	short total = 0;
	if (aShip->field_0xad4)
		weapons = (tBaseWeapon **)aShip->field_0xad4->vfunction58();
	for (short i = 0; i < 25; i++)
	{
		tDroneRack *rack = dynamic_cast<tDroneRack *>(weapons[i]);
		if (rack)
		{
			total += rack->field_480 - g_0083bb28;
			if (total >= aCount)
				return true;
		}
	}
	return false;
}

// HYPOTHESIS: says whether the ship has a weapon whose type (tBaseWeapon's value at 0xf8) is 0 to
// 7; the weapons slot 57 of the ship's 0xad4 object returns are taken to be tBaseWeapons.
// FUNCTION: STARFLEETOP 0x0051b112
bool fn_0051b112(tObject_0042496f *aShip)
{
	tBaseWeapon **weapons = 0;
	if (aShip->field_0xad4)
		weapons = (tBaseWeapon **)aShip->field_0xad4->vfunction58();
	for (short i = 0; i < 25; i++)
	{
		tBaseWeapon *weapon = weapons[i];
		if (weapon && weapon->fWeaponType >= 0 && weapon->fWeaponType <= 7)
			return true;
	}
	return false;
}

// HYPOTHESIS: says whether the ship can use the officer, by what slot 89 (offset 0x160) of its
// 0xad4 object returns.
// FUNCTION: STARFLEETOP 0x0051b152
bool tAIShuttleOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	return ship && ship->field_0xad4 && ship->field_0xad4->vfunction89();
}
