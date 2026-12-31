// Unit:      unsorted/fn_004C7B45.cpp
// Functions: 0x004c7b45 to 0x004c7d36, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tScrollBar.h"
#include "unsorted/tSlider.h"
#include "unsorted/tPushBtnBase.h"
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tPushToggle.h"

class fn_004c7b45_Object;

extern unsigned char g_00c6933c;	// HYPOTHESIS: only its address is used, so its type is not known

// HYPOTHESIS: finds the object the button scrolls, from the button and its member at +0xe4;
// the caller pushes both and pops them.
tObjBase *fn_004c7c18( fn_004c7b45_Object *button, unsigned char *target );

// fn_004c7b45_Object and tScrollBarButton are in unsorted/tScrollBarButton.h; empty lines keep
// the line numbers.














#include "unsorted/tScrollBarButton.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100












#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004c7b39
void fn_004c7b39()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004c7b45
void fn_004c7b45_Object::fn_004c7b45()
{
	field_180 = fn_00672870();

	if ( !field_184 || !field_188 )
	{
		if ( field_18C > 0 )
		{
			field_18C--;
			tObjBase *object = fn_004c7c18( this, field_E4 );
			if ( object )
			{
				field_184 = dynamic_cast<tScrollBar *>( object );
				if ( !field_184 )
					field_188 = dynamic_cast<tSlider *>( object );
			}
		}
	}

	if ( field_184 )
	{
		if ( field_178 )
			field_184->fn_004c8a57( 3, 0 );
		else
			field_184->fn_004c8a57( 4, 0 );
	}
	else if ( field_188 )
	{
		if ( field_178 )
			field_188->vfunction21( field_188->vfunction20() - 10 );
		else
			field_188->vfunction21( field_188->vfunction20() + 10 );
	}
}

// The twin of 0x004c692a: searches the chain at +0x8, then the chain at +0x4.
// HYPOTHESIS: the parameters' types; the body reads a tVisObject and the tString of a name.
// FUNCTION: STARFLEETOP 0x004c7c18
tObjBase *fn_004c7c18( fn_004c7b45_Object *button, unsigned char *target )
{
	if ( button )
	{
		tVisObject *node;
		for ( node = ( (tVisObject *)button )->field_08; node; node = node->field_08 )
		{
			c_00677060_Result *found = g_00c69100.fn_00677060( node->field_48 );
			if ( found && found->field_08.mStrLen() && found->field_08 == *(tString *)target )
				return node;
		}
		for ( node = ( (tVisObject *)button )->field_04; node; node = node->field_04 )
		{
			c_00677060_Result *found = g_00c69100.fn_00677060( node->field_48 );
			if ( found && found->field_08.mStrLen() && found->field_08 == *(tString *)target )
				return node;
		}
	}
	return 0;
}

// The members set here are at the offsets 0x004c7b45 uses.
// FUNCTION: STARFLEETOP 0x004c7ca6
tScrollBarButton::tScrollBarButton()
{
	field_178 = 0;
	field_17C = 0;
	field_180 = 0;
	field_188 = 0;
	field_184 = 0;
	field_18C = 5;
}

// FUNCTION: STARFLEETOP 0x004c7cec
void *tPushBtnBase::vfunction41()
{
	return &g_00c6933c;
}

// HYPOTHESIS: a constructor, although the symbol table names it a destructor. It stores
// the second vftable (0x007a3d48) at +0x110.
// FUNCTION: STARFLEETOP 0x004c7cf2
tPushBtn::tPushBtn() : field_140()
{
}

// FUNCTION: STARFLEETOP 0x004c7d36
tPushBtnBase::tPushBtnBase()
{
}

// FUNCTION: STARFLEETOP 0x004c806d
void tScrollBarButton::vfunction44( tPoint pt )
{
	tPushBtnBase::vfunction44( pt );
	field_17C = fn_00672870();
	((fn_004c7b45_Object *)this)->fn_004c7b45();	// HYPOTHESIS: 0x004c7b45 is a tScrollBarButton member
}

// FUNCTION: STARFLEETOP 0x004c80a1
void tScrollBarButton::vfunction45( tPoint pt )
{
	tPushBtnBase::vfunction45( pt );
	field_180 = 0;
	field_17C = 0;
}

// FUNCTION: STARFLEETOP 0x004c80d1
void tScrollBarButton::vfunction47()
{
	tPushBtnBase::vfunction47();
	if ( field_68 & 0x10 )
	{
		((fn_004c7b45_Object *)this)->fn_004c7b45();	// HYPOTHESIS: 0x004c7b45 is a tScrollBarButton member
		return;
	}
	field_180 = 0;
	field_17C = 0;
}

// FUNCTION: STARFLEETOP 0x004c80f8
void tScrollBarButton::vfunction39()
{
	tPushBtnBase::vfunction39();
	field_180 = 0;
}
