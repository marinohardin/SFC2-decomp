// Unit:      unsorted/fn_004DC200.cpp
// Functions: 0x004dc200 to 0x004dc7da, 15 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// The symbol table gives no class. The object arrives in ecx and has four floats at +0x490 and
// four integers at +0x4a0.
// HYPOTHESIS: a non-virtual tESG2 method (it lies among tESG2's virtuals; tESG2 is 0x508 bytes).
// MATCH-ONLY: a __fastcall free function with raw offsets, until tESG2 declares these members.

#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntity.h"

extern tEntity *g_008e1090[];

// HYPOTHESIS: the integers at +0x470 are entity IDs, -1 when empty. Slot 17 of the entity
// returns its kind and slot 4 removes it.
// MATCH-ONLY: the unused second parameter puts the index on the stack, as a member call would.
// FUNCTION: STARFLEETOP 0x004dc24e
void __fastcall fn_004dc24e(char *self, int, int aIndex)
{
	int *ids = (int *)(self + 0x470);
	if (ids[aIndex] >= 0)
	{
		tEntity *entity = (ids[aIndex] < 0 || ids[aIndex] >= 0x4000) ? 0 : g_008e1090[ids[aIndex]];
		if (entity && entity->vfunction18() == 0xb)
		{
			entity->vfunction5();
			ids[aIndex] = -1;
		}
	}
}

// HYPOTHESIS: the ESG weapon's counterpart of tPhaserBank's 0x004e20f4; the integer at +0x4c4
// is one more than field_104.
// MATCH-ONLY: a __fastcall free function with a raw offset, as the symbol table gives no class.
// The same body as a member of a tBaseWeapon subclass compiles exactly; this free form loads
// ecx before, not after, the two pushes of the first direct call.
// FUNCTION: STARFLEETOP 0x004dc62d
void __fastcall fn_004dc62d(tBaseWeapon *self)
{
	self->vfunction65(0);
	self->fn_004e20d1("ESG", 0xc60c);
	*(int *)((char *)self + 0x4c4) = self->field_104 + 1;
	self->vfunction57(*(int *)((char *)self + 0x4c4) * 128);
	self->vfunction55(*(int *)((char *)self + 0x4c4) * 128);
	self->vfunction67(5.0f);
	self->vfunction69(*(int *)((char *)self + 0x4c4) * 5.0f);
	self->field_2c->vfunction132();
}

// FUNCTION: STARFLEETOP 0x004dc734
void __fastcall fn_004dc734(char* self)
{
    float* values = (float*)(self + 0x490);
    for (int i = 0; i < 4; i++)
    {
        if (values[i] != 0.0f)
        {
            ((int*)values)[i + 4] = 0;
            values[i] = 0.0f;
        }
    }
}
