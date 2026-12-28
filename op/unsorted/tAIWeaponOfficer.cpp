// tAIWeaponOfficer (RTTI): an AI officer of a ship's captain.

#include "unsorted/tAIWeaponOfficer.h"
#include "tEntity.h"
#include "tObject_0096eca8.h"
#include "unsorted/tEntityMgr.h"

// tAIWeaponOfficer and the classes it uses are in unsorted/tAIWeaponOfficer.h; empty lines
// keep the line numbers.



































































































































































































































































extern tObject_0096da08 gObject_0096da08;

// HYPOTHESIS: the constructor for one weapon type; the frame setup at 0x00513d82 and the
// body the analysis records at 0x00513d8c. Collects the ship's weapons whose value at 0xf8
// equals the type, with their index in the weapon list.
// FUNCTION: STARFLEETOP 0x00513d82
tAIWeaponOfficer::tAIWeaponOfficer(int aPowerParam, int aOfficerParam, int aType)
	: tAIOfficer(aOfficerParam), tPriorityPowerRequest(aPowerParam),
	  fMinType(aType), fMaxType(-1), field_0x30(-1), fNumEntries(0), field_0x3fc(0)
{
	tObject_0042496f *ship = ((tObject_0042496f *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID));
	if (ship)
	{
		tObject_0042496f_weapon **weapons = ship->field_0xad4->vfunction58();
		for (int i = 0; i < 25; i++)
		{
			tObject_0042496f_weapon *weapon = weapons[i];
			if (weapon && weapon->field_0xf8 == fMinType)
			{
				fEntries[fNumEntries].fWeapon = weapon;
				fEntries[fNumEntries].fIndex = i;
				fNumEntries++;
			}
		}
	}
}










































// FUNCTION: STARFLEETOP 0x00513fd4
int8u tAIWeaponOfficer::fn_00513fd4()
{
	return fNumEntries;
}

// FUNCTION: STARFLEETOP 0x00513fd8
short tAIWeaponOfficer::vfunction7_for_tAIOfficer()
{
	short count = 0;
	for (int i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon && fEntries[i].fWeapon->vfunction134())
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x00514011
short tAIWeaponOfficer::fn_00514011(float param_1)
{
	short count = 0;
	for (int i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon &&
			(fEntries[i].fWeapon->vfunction134() || fEntries[i].fWeapon->vfunction135(0) <= param_1))
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x00514067
short tAIWeaponOfficer::fn_00514067(float param_1)
{
	short count = 0;
	for (int i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon && fEntries[i].fWeapon->field_0xf8 < 0x25 &&
			(fEntries[i].fWeapon->vfunction134() || fEntries[i].fWeapon->vfunction135(0) <= param_1))
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x00514108
short tAIWeaponOfficer::vfunction8_for_tAIOfficer()
{
	short count = 0;
	for (int i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon && fEntries[i].fWeapon->vfunction138())
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x00514141
int tAIWeaponOfficer::vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	int result = (int)obj->field_0x0;
	int total = 0;
	int local = 0;
	if (!param_2)
	{
		if (fField10 && !fField10->fn_00525270(fShipID))
			return 0;
		if (fField10 && !fField10->fn_005259b2(fShipID, field_0x30, result, &local, vfunction14()))
			return 0;
	}
	tObject_0042496f *ship = ((tObject_0042496f *)gObject_008e1060.fn_0042496f(fShipID));
	if (!ship)
		return 0;
	ship->vfunction24();
	for (int i = 0; i < fNumEntries && i < param_3; i++)
	{
		if (obj->field_0x4[i])
		{
			obj->field_0x4[i] = 0;
			if (!fEntries[i].fWeapon->vfunction136(1))
			{
				ship->vfunction61();
				tObject_0043c0f2 *member = ship->field_0xad4->vfunction80();
				if (member)
					member->fn_0043c0f2();
				if (!param_2)
					total += obj->field_0x60[i];
			}
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x005140c6
short tAIWeaponOfficer::vfunction9_for_tAIOfficer()
{
	short count = 0;
	for (int i = 0; i < fNumEntries; i++)
	{
		if (fEntries[i].fWeapon && fEntries[i].fWeapon->field_0xf8 < 0x25 &&
			fEntries[i].fWeapon->vfunction138())
			count++;
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x0051426b
bool tAIWeaponOfficer::vfunction10_for_tAIOfficer(int *param_1)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
	{
		if (obj->field_0x4[i])
			return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x005142a6
void tAIWeaponOfficer::fn_005142a6(int8u param_1)
{
	field_0x3fc = param_1;
}

// FUNCTION: STARFLEETOP 0x005142b3
float tAIWeaponOfficer::vfunction11_for_tAIOfficer(int *param_1, int param_2,
	tObject_005142b3 *param_3, int param_4)
{
	if (param_3->field_0x280 <= 0)
		return 0.0f;
	tObject_0042496f *ship = ((tObject_0042496f *)gObject_008e1060.fn_0042496f(fShipID));
	if (!ship)
		return 0.0f;
	tObject_00429103 *value = ship->fn_004156e3();
	field_0x2c = (int)param_1;
	field_0x30 = param_2;
	int8u row = vfunction15(param_1, value, param_3, &gObject_0096da08);
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	obj->fn_00513d1b();
	vfunction12(param_1, param_2);
	vfunction13(param_1, param_2);
	for (int i = 0; i < fNumEntries; i++)
	{
		int8u pick = vfunction17(i, row, &gObject_0096da08);
		float value = gObject_0096da08.fRows[pick].field_0x4[i];
		obj->field_0x4[i] = vfunction16(i, value, row,
			&gObject_0096da08, param_4, field_0x30);
		if (obj->field_0x4[i])
		{
			obj->field_0x0 += gObject_0096da08.fRows[0].field_0x4[i];
			obj->field_0x60[i] = (int)gObject_0096da08.fRows[0].field_0x4[i];
		}
		else
			obj->field_0x60[i] = 0;
	}
	return obj->field_0x0;
}

// FUNCTION: STARFLEETOP 0x005143d2
// HYPOTHESIS: the meaning of the rows; the name is the analysis's slot number. Fills one
// row of param_4 per entry of param_3, at most 15: the entry's value, then for each weapon
// entry a value from slot 18 and that value weighted by slot 19 and the entry's range.
int8u tAIWeaponOfficer::vfunction15(int *param_1, tObject_00429103 *param_2,
	tObject_005142b3 *param_3, tObject_0096da08 *param_4)
{
	int8u count = param_3->field_0x280;
	if (count > 15)
		count = 15;
	for (int i = 0; i < count; i++)
	{
		tObject_005142b3_entry *entry = &param_3->field_0x0[i];
		// HYPOTHESIS: the original read the range through its own pointer; the loop's entry
		// pointer in the original points at +0xc, which only this local reproduces.
		float *range = &entry->field_0xc;
		float next = i + 1 < count ? entry[1].field_0x10
			: gObject_0096eca8.fn_00528a88();
		if (entry->field_0x4 != 0xff)
		{
			param_4->fRows[i].field_0x0 = entry->field_0x10;
			float weight = vfunction19(entry->field_0x10);
			param_4->fRows[i].field_0x7c = false;
			float factor = 1.0f;
			if (*range <= 0.0f)
			{
				param_4->fRows[i].field_0x7c = true;
				factor = 2.0f;
			}
			else if (*range < 10.0f)
				factor = 1.5f;
			for (int j = 0; j < fNumEntries; j++)
			{
				float value = vfunction18(j, param_2, entry);
				if (value != 0.0f)
				{
					value = fEntries[j].fWeapon->vfunction106() * value;
					if (param_2->fn_00429103(next, fEntries[j].fIndex, 0))
						param_4->fRows[i].field_0x40[j] = value;
					else
						param_4->fRows[i].field_0x40[j] = value * 0.1f;
					param_4->fRows[i].field_0x4[j] =
						param_4->fRows[i].field_0x40[j] * (factor * weight);
				}
				else
				{
					param_4->fRows[i].field_0x40[j] = 0.0f;
					param_4->fRows[i].field_0x4[j] = 0.0f;
				}
			}
		}
		else
		{
			param_4->fRows[i].field_0x0 = entry->field_0x10;
			for (int j = 0; j < fNumEntries; j++)
			{
				param_4->fRows[i].field_0x40[j] = 0.0f;
				param_4->fRows[i].field_0x4[j] = 0.0f;
			}
		}
	}
	return count;
}

// FUNCTION: STARFLEETOP 0x0051460b
// HYPOTHESIS: the name is the analysis's slot number; decides whether weapon entry param_1
// is flagged, from its value in the first row of param_4, the distance from this ship to the
// ship at 0x30, and the sum of slot 63 of this ship and ship param_6. param_3 and param_5 are
// not read.
bool tAIWeaponOfficer::vfunction16(int param_1, float param_2, int8u param_3,
	tObject_0096da08 *param_4, int param_5, int param_6)
{
	// HYPOTHESIS: as in 0x005145c6, the original reads only the signed low byte of the entry.
	char entry = param_1;
	float mine = ((tObject_0042496f *)gObject_008e1060.fn_0042496f(fShipID))->vfunction63();
	float other = ((tObject_0042496f *)gObject_008e1060.fn_0042496f(param_6))->vfunction63();
	float sum = mine + other;
	// HYPOTHESIS: 0x004246e4 is declared for two entities; the ships are passed as such.
	float distance = gObject_008e1060.fn_004246e4(
		(tEntity *)((tObject_0042496f *)gObject_008e1060.fn_0042496f(fShipID)),
		(tEntity *)((tObject_0042496f *)gObject_008e1060.fn_0042496f(field_0x30)));
	float *value = &param_4->fRows[0].field_0x4[entry];
	if (*value > 0.0f && !field_0x3fc && param_4->fRows[0].field_0x7c == true)
		return true;
	// HYPOTHESIS: the original's exit follows the false result and its true results share
	// one block; a chain of returns builds the same instructions with the exit after the
	// first true result, so the rest is written as one expression, which leaves 5 bytes
	// of difference in how the result is made. Tried, all with the exit after the first true
	// result: a bool set in an else-if chain, the last test inverted to return false first, this
	// expression with `? true : false`, and this expression in a bool local. A goto to the first
	// true result moves that result to the end instead.
	return distance < 4.0 || sum < 2.0f ||
		(*value > 0.0f && (param_2 - 1.0f <= *value || sum < 30.0f) &&
		(!field_0x3fc || !param_4->fRows[0].field_0x7c));
}

// FUNCTION: STARFLEETOP 0x005146f0
// HYPOTHESIS: the name is the analysis's. Unless param_2 is -1: passes the selector and
// param_2 to slot 3 of the power request with its value, then for each weapon entry with a
// nonzero float in the object the selector picks whose index there differs from the entry's
// own, gives the weapon the byte of that object at 0x128.
void tAIWeaponOfficer::vfunction2_for_tAIOfficer(int *param_1, int param_2)
{
	if (param_2 == -1)
		return;
	float power = fn_00524109();
	vfunction3_for_tPriorityPowerRequest(param_1, param_2, power);
	gObject_0096eca8.fn_0052944d(0.0f, param_1);
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
	{
		if (obj->field_0x24[i] != 0.0f && fEntries[i].field_0xc != obj->field_0x13[i])
			fEntries[i].fWeapon->vfunction65(field_0x128[obj->field_0x13[i]].field_0x1);
	}
}

// FUNCTION: STARFLEETOP 0x005147ab
// HYPOTHESIS: the meaning; the name is the analysis's slot number. For each weapon entry,
// until one with no object in the selected object at 0x188, walks the chain of objects at
// 0x128 from the entry's object and passes each one's amount to 0x005238d7.
void tAIWeaponOfficer::vfunction13(int *param_1, int param_2)
{
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	for (int i = 0; i < fNumEntries; i++)
	{
		char sel = obj->field_0x13[i];
		if (sel == -1)
			return;
		char count = fEntries[i].fWeapon->vfunction106();
		float amount = field_0x128[sel].field_0x4;
		float first = field_0x128[sel].field_0x8;
		bool same = !(field_0x128[sel].field_0x4 > field_0x128[fEntries[i].field_0xc].field_0x4);
		for (int j = 0; j < count; j++)
		{
			if (fEntries[i].fWeapon->vfunction135(j) == 0.0f && same)
			{
				field_0x8->fn_005238d7(1, first, 1, field_0xc, param_1);
			}
			else
			{
				float value = amount;
				char cur = sel;
				char next;
				char part;
				do
				{
					int mode = field_0x128[cur].field_0x0 ? 2 : 1;
					next = field_0x128[cur].field_0xc;
					if (next != -1)
					{
						part = (char)field_0x128[next].field_0x4;
						value -= part;
					}
					field_0x8->fn_005238d7(mode, value, 1, field_0xc, param_1);
					value = part;
					cur = next;
				} while (next != -1);
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051492b
// HYPOTHESIS: the meaning; the name is the analysis's. Unless param_2 is -1, spends param_3
// over the weapon entries of the object the selector picks: for each entry, walks the chain
// of objects at 0x128 from its own until a whole number of the weapon's shots is paid for,
// records that share, and returns what is left.
float tAIWeaponOfficer::vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2,
	float param_3)
{
	if (param_2 != -1)
	{
		tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
		for (int i = 0; i < fNumEntries; i++)
		{
			// HYPOTHESIS: the original tests the selector again after the test of the share.
			char sel;
			while ((sel = obj->field_0x13[i]) != -1)
			{
				char count = fEntries[i].fWeapon->vfunction106();
				float amount = field_0x128[sel].field_0x4;
				float first = field_0x128[sel].field_0x8;
				bool same = !(field_0x128[sel].field_0x4 > field_0x128[fEntries[i].field_0xc].field_0x4);
				int j;
				for (j = 0; j < count && param_3 > 0.0f; j++)
				{
					float cost = fEntries[i].fWeapon->vfunction135(j) == 0.0f && same
						? first : amount;
					if (cost > param_3)
						break;
					param_3 -= cost;
				}
				if (j > 0)
					obj->field_0x24[i] = j / count;
				else
				{
					obj->field_0x24[i] = 0.0f;
					obj->field_0x13[i] = field_0x128[sel].field_0xc;
				}
				if (obj->field_0x24[i] != 0.0f || obj->field_0x13[i] == -1)
					break;
			}
		}
	}
	return param_3;
}

// FUNCTION: STARFLEETOP 0x00514599
// HYPOTHESIS: the name is the analysis's slot number; it asks param_2 for a value for the
// weapon entry's index and the fields of param_3.
float tAIWeaponOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2,
	tObject_005142b3_entry *param_3)
{
	return param_2->fn_004291a7(fEntries[param_1].fIndex, param_3->field_0x0,
		param_3->field_0x4);
}

// FUNCTION: STARFLEETOP 0x005145bd
// HYPOTHESIS: the weight 0x005143d2 applies to an entry's value; this class weighs every
// entry the same and ignores the argument.
float tAIWeaponOfficer::vfunction19(float param_1)
{
	return 1.0f;
}

// FUNCTION: STARFLEETOP 0x005145c6
// HYPOTHESIS: the name is the analysis's slot number; returns the row of param_3, among the
// first param_2, with the highest value for weapon entry param_1 (the last one on a tie).
int8u tAIWeaponOfficer::vfunction17(int param_1, int8u param_2, tObject_0096da08 *param_3)
{
	// HYPOTHESIS: the original reads only the signed low byte of the entry index. Declaring
	// the parameter char builds this function the same but changes the code of its caller
	// 0x005142b3; an int parameter narrowed here matches both.
	char entry = param_1;
	float best = param_3->fRows[0].field_0x4[entry];
	int row = 0;
	for (int i = 1; i < param_2; i++)
	{
		if (param_3->fRows[i].field_0x4[entry] >= best)
		{
			best = param_3->fRows[i].field_0x4[entry];
			row = i;
		}
	}
	return row;
}

// FUNCTION: STARFLEETOP 0x00513e90
// FUNCTION: STARFLEETOP 0x00513fc2
tAIWeaponOfficer::~tAIWeaponOfficer()
{
}

// HYPOTHESIS: not a class of the original. 0x00513eac is not a function of its own: the
// original is `mov eax, <ehhandler>; call __EH_prolog`, the /O1 frame setup of the
// constructor whose body the analysis records separately at 0x00513eb6; its unwind funclet
// 0x00768300 names this address as its parent.
// MATCH-ONLY: the address was held by an empty tAIWeaponOfficer(), which no longer compiles
// to a stub now that the class has its bases and members; this class with a virtual table
// keeps the same 9-byte stub (mov eax, ecx; set the virtual table; ret), as 0x00413dd6 does.
class tObject_00513eac
{
public:
	tObject_00513eac();
	virtual void vfunction1();
};

// HYPOTHESIS: the code at 0x00513eac (its exception-frame setup and body) is rebuilt as
// tAIWeaponOfficer::tAIWeaponOfficer, which claims 0x00513eac. This empty definition is not the original; it stays
// until that code moves here, because a caller or a vtable needs it.
tObject_00513eac::tObject_00513eac()
{
}

// HYPOTHESIS: the parameter names and the meaning of the range. The body after the frame
// setup at 0x00513eac. Collects the ship's weapons
// whose value at 0xf8 lies in the officer's range, with their index in the weapon list.
// The compiler emits the frame setup and this body as one function, so scored against
// 0x00513eb6 alone everything after the frame setup is offset by 10 bytes.
// FUNCTION: STARFLEETOP 0x00513eac
tAIWeaponOfficer::tAIWeaponOfficer(int aPowerParam, int aOfficerParam, int aMinType, int aMaxType)
	: tAIOfficer(aOfficerParam), tPriorityPowerRequest(aPowerParam),
	  fMinType(aMinType), fMaxType(aMaxType), field_0x30(-1), fNumEntries(0), field_0x3fc(0)
{
	tObject_0042496f *ship = ((tObject_0042496f *)gObject_008e1060.fn_0042496f(fShipID));
	if (ship)
	{
		tObject_0042496f_weapon **weapons = ship->field_0xad4->vfunction58();
		for (int i = 0; i < 25; i++)
		{
			tObject_0042496f_weapon *weapon = weapons[i];
			if (weapon && weapon->field_0xf8 >= fMinType && weapon->field_0xf8 <= fMaxType)
			{
				fEntries[fNumEntries].fWeapon = weapon;
				fEntries[fNumEntries].fIndex = i;
				fNumEntries++;
			}
		}
	}
}
