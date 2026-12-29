// Unit:      unsorted/tTigerQ3Glue_00672B60.cpp
// Functions: 0x00672b60 to 0x00672f80, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TGLPIXFMT_PLAIN_DESTRUCTOR	// MATCH-ONLY: 0x00672f30 expands the destructor (unsorted/tGLPixFmt.h)
#include "unsorted/tTigerQ3Glue.h"
#include "unsorted/tTigerQ3BltPart.h"
#include "unsorted/tQBoxRectListEx.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/sfcstreams.h"
#include "unsorted/tSysMemSurf.h"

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
extern tSysMemSurf g_00c68ba8;

void gFileDeInit( void );

// HYPOTHESIS: the types of the arguments.
void fn_00673020( void *arg1, int arg2 );
void fn_006733a0( void *arg1 );

#include "unsorted/c_00692f60_Error.h"
#include "unsorted/tApplication.h"
#include "unsorted/tCastMgr.h"
#include "unsorted/tEvtMgr.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tUIStage.h"

void fn_00757300();
void fn_00672ed0();
void *fn_004d3de4();
void fn_004d3dd3( char *aDest );
void fn_00692ff0( tString &a, tString &b, int c );
int fn_00693020( char *a, char *b, int c );
void TextStreamCompress( char *text, tSFCStream &s );

// HYPOTHESIS: opens the 3D glue for the application: the file system, the stage, the blit part of
// the application's size, the sprite cast and the event queue; each step reports what it throws.
// FUNCTION: STARFLEETOP 0x00672b60
bool tTigerQ3Glue::fn_00672b60( tApplication *app, int arg2, int arg3, int mode )
{
	try
	{
		fn_00757300();
	}
	catch ( c_00692f60_Error error )
	{
		{ tString title( "Error" ); fn_00692ff0( title, error.f_00, 0 ); }
		fn_00672f40();
		return false;
	}
	fn_006945c0();
	if ( g_00c690d0 )
		g_00c690d0->fn_00674090();
	try
	{
		field_04[0] = (int)fn_004d3de4();
	}
	catch ( c_00692f60_Error error )
	{
		{ tString title( "Error" ); fn_00692ff0( title, error.f_00, 0 ); }
		fn_00672f40();
		return false;
	}
	try
	{
		if ( !( (tMainStage *)field_04[0] )->vfunction37() )
		{
			fn_00672f40();
			return false;
		}
	}
	catch ( c_00692f60_Error error )
	{
		{ tString title( "Error" ); fn_00692ff0( title, error.f_00, 0 ); }
		fn_00672f40();
		return false;
	}
	int width = app->fn_0069a940();
	int height = app->fn_0069a970();
	if ( !g_00c68c68.fn_00694430( 0, 0, width, height ) )
	{
		fn_00693020( "Error", "Could not initialize blitter object.\n", 0 );
		fn_00672f40();
		return false;
	}
	fn_00672ed0();
	if ( mode == 2 || mode == 3 )
	{
		g_00c68c68.field_424 = (void (*)( void *, int ))TextStreamCompress;
		g_00c68c68.field_428 = (int)&g_00c68c10;
	}
	char name[80];
	name[0] = 0;
	fn_004d3dd3( name );
	if ( name[0] )
	{
		try
		{
			( (tCastMgr *)&g_00c69100 )->fn_00676250( name );
		}
		catch ( c_00692f60_Error error )
		{
			{ tString title( "Error" ); fn_00692ff0( title, error.f_00, 0 ); }
			fn_00672f40();
			return false;
		}
	}
	try
	{
		g_00c69828.tEvtMgr::vfunction1();
	}
	catch ( c_00692f60_Error error )
	{
		{ tString title( "Error" ); fn_00692ff0( title, error.f_00, 0 ); }
		fn_00672f40();
		return false;
	}
	try
	{
		( (tMainStage *)field_04[0] )->fn_00693640();
		( (tMainStage *)field_04[0] )->vfunction46();
		( (tMainStage *)field_04[0] )->vfunction40();
	}
	catch ( c_00692f60_Error error )
	{
		{ tString title( "Error" ); fn_00692ff0( title, error.f_00, 0 ); }
		fn_00672f40();
		return false;
	}
	field_04[1] = (int)app;
	field_04[2] = arg2;
	field_04[3] = arg3;
	field_04[4] = mode;
	return true;
}

// HYPOTHESIS: describes the surface at 0x00c68ba8 over the blit part's bits, in the pixel format
// of id 2.
// FUNCTION: STARFLEETOP 0x00672ed0
void fn_00672ed0()
{
	static tGLPixFmt format( (tGLPixFmt::ePixFmtID)2 );
	g_00c68ba8.mSetSurfaceDesc( format, g_00c68c68.field_18, g_00c68c68.field_1c, g_00c68c68.field_14,
		g_00c68c68.field_10, 0, 0x100 );
}

// MATCH-ONLY: the atexit destructor of the format above, which the compiler writes.
// FUNCTION: STARFLEETOP 0x00672f30 _$E34

// HYPOTHESIS: closes what 0x00672b60 opened.
// FUNCTION: STARFLEETOP 0x00672f40
void tTigerQ3Glue::fn_00672f40()
{
	if ( field_04[0] )
	{
		( (tMainStage *)field_04[0] )->vfunction38();
		( (tMainStage *)field_04[0] )->vfunction41();
		field_04[0] = 0;
	}
	gFileDeInit();
	g_00c68c68.fn_00694490();
	field_04[4] = 0;
}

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
				tGLRectI r = { 0, 0, g_00c68c68.field_18, g_00c68c68.field_1c };
				// HYPOTHESIS: 0x00672aa0 takes a rectangle here; the symbol table has it under
				// the stream's name.
				((tSFCStream*)&g_00c68c10)->mWriteStringToStream( (char*)&r );
				break;
			}
		}
	}
}
