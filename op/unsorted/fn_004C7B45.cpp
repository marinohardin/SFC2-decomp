// Unit:      unsorted/fn_004C7B45.cpp
// Functions: 0x004c7b45 to 0x004c7d36, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tScrollBar.h"
#include "unsorted/tSlider.h"
#include "unsorted/tPushBtnBase.h"
#include "unsorted/tSpriteCntl.h"

class fn_004c7b45_Object;

extern unsigned char g_00c6933c;	// HYPOTHESIS: only its address is used, so its type is not known

// HYPOTHESIS: finds the object the button scrolls, from the button and its member at +0xe4;
// the caller pushes both and pops them.
tObjBase *fn_004c7c18( fn_004c7b45_Object *button, unsigned char *target );

// HYPOTHESIS: the owner of 0x004c7b45 has no class in the symbol table or any vftable; it may be
// tScrollBarButton, whose constructor follows in this unit. Only the members used are declared.
class fn_004c7b45_Object
{
public:
	void fn_004c7b45();

	unsigned char field_00[ 0xe4 ];
	unsigned char field_E4[ 0x178 - 0xe4 ];	// HYPOTHESIS: says which object to scroll
	unsigned char field_178;	// HYPOTHESIS: set for the button that steps backwards
	int field_17C;
	unsigned long field_180;	// a millisecond clock reading (0x00672870)
	tScrollBar *field_184;
	tSlider *field_188;
	int field_18C;	// HYPOTHESIS: the number of tries left to find the control
};

// HYPOTHESIS: tPushBtn (RTTI: derives from tPushBtnBase) fills the space up to +0x178, where the
// members tScrollBarButton's constructor sets begin. 0x004c7cf2, which the symbol table names
// tPushBtn::~tPushBtn, is the base constructor that constructor calls: it constructs the base and
// the member at +0x140, stores the vftables and returns this.
class tPushBtn : public tPushBtnBase
{
public:
	tPushBtn();
	virtual ~tPushBtn();

	unsigned char field_11C[ 0x140 - 0x11c ];
	tSpriteCntl field_140;
};

class tScrollBarButton : public tPushBtn
{
public:
	tScrollBarButton();
	virtual void vfunction44( tPoint pt );
	virtual void vfunction45( tPoint pt );

	unsigned char field_178;	// HYPOTHESIS: set for the button that steps backwards
	int field_17C;
	unsigned long field_180;
	tScrollBar *field_184;
	tSlider *field_188;
	int field_18C;	// HYPOTHESIS: the number of tries left to find the control
};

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

// The original also stores a second vftable (0x007a3c7c) at +0x110, for the tActionUser part;
// tPushBtnBase.h does not yet declare that base, so the store is missing here. The members set
// here are at the offsets 0x004c7b45 uses.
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

// HYPOTHESIS: a constructor, although the symbol table names it a destructor. The original also
// stores tPushBtn's second vftable (0x007a3d48) at +0x110; see the note on tScrollBarButton's.
// FUNCTION: STARFLEETOP 0x004c7cf2
tPushBtn::tPushBtn() : field_140()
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
