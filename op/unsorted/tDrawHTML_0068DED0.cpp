// Unit:      unsorted/tDrawHTML_0068DED0.cpp
// Functions: 0x0068ded0 to 0x0068dff0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDrawHTML.h"

// FUNCTION: STARFLEETOP 0x0068ded0
fn_0068bb30_Flags *tDrawHTML::fn_0068ded0()
{
	fn_0068db60();
	fn_0068bb30_Flags *flags = &field_84;
	flags->field_04 += 20;
	field_04.back()->vfunction8( (int)flags );
	return flags;
}

// FUNCTION: STARFLEETOP 0x0068df00
fn_0068bb30_Flags *tDrawHTML::fn_0068df00()
{
	fn_0068db60();
	fn_0068bb30_Flags *flags = &field_84;
	flags->field_04 -= 20;
	field_04.back()->vfunction8( (int)flags );
	return flags;
}

// FUNCTION: STARFLEETOP 0x0068df30
fn_0068bb30_Flags *tDrawHTML::fn_0068df30()
{
	fn_0068db60();
	fn_0068bb30_Flags *flags = &field_84;
	flags->field_04 += 50;
	field_98.x = 1;
	field_98.y = 1;
	field_04.back()->vfunction8( (int)flags );
	return flags;
}

// FUNCTION: STARFLEETOP 0x0068df70
fn_0068bb30_Flags *tDrawHTML::fn_0068df70()
{
	fn_0068db60();
	fn_0068bb30_Flags *flags = &field_84;
	flags->field_04 += 50;
	field_98.x = 2;
	field_98.y = -1;
	field_04.back()->vfunction8( (int)flags );
	return flags;
}

// FUNCTION: STARFLEETOP 0x0068dfb0
fn_0068bb30_Flags *tDrawHTML::fn_0068dfb0()
{
	fn_0068db60();
	fn_0068bb30_Flags *flags = &field_84;
	flags->field_04 -= 50;
	field_98.x = 0;
	field_98.y = 0;
	field_04.back()->vfunction8( (int)flags );
	return flags;
}

// FUNCTION: STARFLEETOP 0x0068dff0
fn_0068bb30_Flags *tDrawHTML::fn_0068dff0()
{
	fn_0068db40( true );
	field_04.back()->vfunction4( field_98.y );
	if ( field_98.y > 0 )
		field_98.y++;
	return &field_84;
}
