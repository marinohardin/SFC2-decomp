#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"

extern tEntityMgr g_008e1060;
extern int gValue_0090b670;

// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x004bb2af
void fn_004bb2af()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction6();
	}
}

// FUNCTION: STARFLEETOP 0x004bb2e3
void fn_004bb2e3()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction7();
	}
}

// FUNCTION: STARFLEETOP 0x004bb317
void fn_004bb317()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction8();
	}
}

// FUNCTION: STARFLEETOP 0x004bb34b
void fn_004bb34b()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction9();
	}
}

// FUNCTION: STARFLEETOP 0x004bb37f
void fn_004bb37f()
{
	if (gNetControl.fn_004317bd())
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
			ship->field_0xad4->vfunction10();
	}
}

// FUNCTION: STARFLEETOP 0x004bb629
void fn_004bb629()
{
	if (gValue_0090b670 != 2)
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
		if (ship)
		{
			tObject_0043c0f2 *object = ship->field_0xad4->vfunction80();
			object->fn_0043bdb6(0);
		}
	}
}
