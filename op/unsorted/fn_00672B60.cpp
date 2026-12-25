// Unit:      unsorted/fn_00672B60.cpp
// Functions: 0x00672b60 to 0x00672f80, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tTigerQ3Glue.h"
#include "unsorted/tTigerQ3BltPart.h"
#include "unsorted/tQBoxRectListEx.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/sfcstreams.h"

// HYPOTHESIS: the class of the object the glue holds at +0x04 is not known; only its slot 46
// (+0xb8), called with no argument, is used here.
class c_tTigerQ3Glue_Field04
{
public:
	virtual void fn_slot0();
	virtual void fn_slot1();
	virtual void fn_slot2();
	virtual void fn_slot3();
	virtual void fn_slot4();
	virtual void fn_slot5();
	virtual void fn_slot6();
	virtual void fn_slot7();
	virtual void fn_slot8();
	virtual void fn_slot9();
	virtual void fn_slot10();
	virtual void fn_slot11();
	virtual void fn_slot12();
	virtual void fn_slot13();
	virtual void fn_slot14();
	virtual void fn_slot15();
	virtual void fn_slot16();
	virtual void fn_slot17();
	virtual void fn_slot18();
	virtual void fn_slot19();
	virtual void fn_slot20();
	virtual void fn_slot21();
	virtual void fn_slot22();
	virtual void fn_slot23();
	virtual void fn_slot24();
	virtual void fn_slot25();
	virtual void fn_slot26();
	virtual void fn_slot27();
	virtual void fn_slot28();
	virtual void fn_slot29();
	virtual void fn_slot30();
	virtual void fn_slot31();
	virtual void fn_slot32();
	virtual void fn_slot33();
	virtual void fn_slot34();
	virtual void fn_slot35();
	virtual void fn_slot36();
	virtual void fn_slot37();
	virtual void fn_slot38();
	virtual void fn_slot39();
	virtual void fn_slot40();
	virtual void fn_slot41();
	virtual void fn_slot42();
	virtual void fn_slot43();
	virtual void fn_slot44();
	virtual void fn_slot45();
	virtual void fn_slot46();
};

extern unsigned char g_00c6982c;
extern tQBoxRectListEx g_00c68c10;
extern tTigerQ3BltPart g_00c68c68;

// HYPOTHESIS: the types of the arguments.
void fn_00673020( void *arg1, int arg2 );
void fn_006733a0( void *arg1 );

// HYPOTHESIS: draws a frame: empties the list of rectangles, calls the held object, then draws
// by the mode at +0x14; mode 1 also hands the list a rectangle of the blit part's size.
// FUNCTION: STARFLEETOP 0x00672f80
void tTigerQ3Glue::fn_00672f80( void *arg1 )
{
	if ( arg1 && g_00c6982c && field_04[0] )
	{
		g_00c68c10.field_08 = 0;
		((c_tTigerQ3Glue_Field04*)field_04[0])->fn_slot46();
		switch ( field_04[4] )
		{
			case 2:
				fn_006733a0( arg1 );
				break;
			case 3:
				fn_006733a0( arg1 );
				break;
			case 1:
			{
				fn_00673020( arg1, field_04[0] );
				tGLRectI r = { 0, 0, g_00c68c68.field_10[2], g_00c68c68.field_10[3] };
				// HYPOTHESIS: 0x00672aa0 takes a rectangle here; the symbol table has it under
				// the stream's name.
				((tSFCStream*)&g_00c68c10)->mWriteStringToStream( (char*)&r );
				break;
			}
		}
	}
}
