// Unit:      unsorted/fn_0042F000.cpp
// Functions: 0x0042f0f0 to 0x0042f121, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tModel0.h"
#include "unsorted/t3DVisual_Model.h"

// FUNCTION: STARFLEETOP 0x0042f0f0
fn_0042f100_Member::fn_0042f100_Member()
{
    field_00 = false;
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
}

// HYPOTHESIS: the destructor tModel0.h declares for the member tModel0 holds at +0x2c.
// FUNCTION: STARFLEETOP 0x0042f100
fn_0042f100_Member::~fn_0042f100_Member()
{
    if (field_04)
        delete field_04;
    if (field_0c)
        delete field_0c;
}

// HYPOTHESIS: a member of t3DVisual_Model, as its caller declares it; it does not use this.
// FUNCTION: STARFLEETOP 0x0042f121
tPart_0042f918 *t3DVisual_Model::fn_0042f121(unsigned long end, tStream_BasicFile *stream, tEntry_0042f918 *entries, char *strings)
{
	tModel0 *model = new tModel0;
	if (model)
	{
		if (!model->vfunction2(end, stream, entries, strings))
		{
			delete model;
			model = 0;
		}
	}
	return (tPart_0042f918 *)model;
}
