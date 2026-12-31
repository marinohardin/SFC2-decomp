//	tAITBombOfficer.cpp: tAITBombOfficer, the officer that transports transporter bombs.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tPriorityPowerRequest.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/fn_004255b5_class.h"
#include "unsorted/fn_00456213_owner.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tObject_0042496f_member96.h"
#include "unsorted/tObject_008f5170.h"
#include "unsorted/tObject_0096eca8.h"

extern tEntityMgr g_008e1060;

float fn_00412f28();

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e6a0; its name is not known.
// FUNCTION: STARFLEETOP 0x0051b195
// FUNCTION: STARFLEETOP 0x0051b1a6
g_0096d858_Owner g_0096e6a0;

// FUNCTION: STARFLEETOP 0x0051b1b8
tAITBombOfficer::tAITBombOfficer(int aShipID)
	: tAITransportOfficer(aShipID), field_0x2c(0.0f), field_0x30(0.0f), field_0x34(0.0f),
	  field_0x3c(0.0f, 0.0f, 0.0f), field_0x48(0)
{
}

// FUNCTION: STARFLEETOP 0x0051b226
void tAITBombOfficer::vfunction5(tObject_00525081 *param_1)
{
	field_0x48 = param_1;
}

// FUNCTION: STARFLEETOP 0x0051b230
void tAITBombOfficer::vfunction2(int *param_1, int param_2)
{
	field_0x2c = 0.0f;
	field_0x38 = param_2;
	field_0x30 = 0.0f;
	field_0x34 = 0.0f;
	if (fField0c < 0.3)
		return;
	if (field_0x48 && !field_0x48->fn_005253e8(fShipID, 0))
		return;
	if (g_0090be9c->fn_004105b4() > fField0c || !fField08 || param_2 == -1)
		return;
	if (g_00967af4->vfunction4() || !g_008e1060.fn_0042496f(param_2))
		return;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
	if (!ship || !target)
		return;
	float distance = gObject_0096eca8.fn_00528fbc(fShipID, param_2);
	if (((tEntity *)target)->vfunction14() + distance > 59.0f)
		return;
	if (ship->field_0x874 == 0xe || ship->field_0x874 == 0xf || ship->field_0x874 == 0x10)
		return;
	if (target->vfunction63() < 35.0)
		return;
	tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
	bool flag;
	if (cloak && cloak->vfunction102(&flag))
		return;
	tTransporterSystem *transporter =
		(tTransporterSystem *)((tShipSystems *)ship->field_0xad4)->vfunction88();
	if (!transporter || !transporter->dc_HasReadyTransporter())
		return;
	tObject_0044715d_system *system = ship->field_0xad4->vfunction79();
	if (!system)
		return;
	// HYPOTHESIS: an int count at +0xf0 of the system; its class has no shared declaration.
	int available = *(int *)((char *)system + 0xf0);
	if (available <= 0)
		return;
	float radius = fn_00412f28() + 5.0f;
	float radiusSquared = radius * radius;
	tObject_00528ddb *track = gObject_0096eca8.fn_00528ddb(param_2, 0, 4, 0);
	if (!track)
		return;
	field_0x3c = track->fn_00527bfd(0.1f);
	// HYPOTHESIS: the result of 0x004255b5 is a vector of entity pointers.
	std::vector<tEntity *> *list = (std::vector<tEntity *> *)
		gObject_008f5170.fn_004255b5(field_0x3c, radius * 10.0f);
	for (unsigned int i = 0; i < list->size(); i++)
	{
		tEntity *entity = (*list)[i];
		if (entity->fClassification & 2)
		{
			int otherTeam = entity->fTeam;
			int team = ship->field_0x60;
			if (gObject_0090be60->fn_00427581(team, otherTeam) != 6)
			{
				int id = entity->fID;
				tObject_00528ddb *otherTrack = gObject_0096eca8.fn_00528ddb(id, 0, 4, 0);
				tPoint3 point = otherTrack->fn_00527bfd(0.15f);
				tPoint3 offset = field_0x3c - point;
				if (offset.x * offset.x + offset.y * offset.y <= radiusSquared)
					return;
			}
		}
	}
	fn_0051bccb(param_2);
	if (field_0x18 == 0 && ((fn_00456213_owner *)transporter)->fn_00456213() &&
		(!field_0x1d || field_0x20 == 0.0f))
	{
		int count = transporter->fn_00455db3();
		for (int i = 0; i < count; i++)
		{
			if (transporter->dc_GetTransporterStatus(i) == 1)
			{
				field_0x34++;
				if (field_0x34 >= available)
					break;
			}
		}
	}
	if (field_0x34 != 0.0f)
	{
		field_0x2c = 0.0f;
		field_0x30 = field_0x34 * 50.0f;
		int dummy;
		// HYPOTHESIS: the formation at +0x48 is the object the base keeps at +0x10.
		if (field_0x48 && !((tObject_00525270 *)field_0x48)->fn_005259b2(
			fShipID, field_0x38, field_0x30, &dummy, 0))
			field_0x30 = 0.0f;
	}
	else
	{
		field_0x2c = 0.0f;
		field_0x30 = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x0051b5cc
void tAITBombOfficer::vfunction2()
{
	// MATCH-ONLY: the request is found from its amount (4 bytes in, past the vftable pointer),
	// because a cast of this to tPriorityPowerRequest tests for null.
	reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	if (field_0x30 > 0.0f)
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(field_0x38);
		if (ship && target)
		{
			tTransporterSystem *transporter =
				(tTransporterSystem *)((tShipSystems *)ship->field_0xad4)->vfunction88();
			int system = ((tShipSystems *)ship->field_0xad4)->vfunction79();
			if (transporter && system)
				transporter->fn_00457026(field_0x3c);
		}
	}
}
