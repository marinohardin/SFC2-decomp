#include "Tiger/tgStrMgr.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tEvtMgr.h"
#include "unsorted/tHelpMgr_Base.h"
#include "unsorted/tIndividualShipSystem.h"	// g_0084b47c

extern tHelpMgr_Base *g_009252b4;
void fn_00682a40();
void fn_00683df0();

// The implicit destructor of tMainStage.
// FUNCTION: STARFLEETOP 0x004d3caf ??1tMainStage@@UAE@XZ

// MATCH-ONLY: never called; it makes VC6 emit the implicit destructor above in this unit.
void fn_destroy_main_stage( tMainStage* stage )
{
	stage->tMainStage::~tMainStage();
}

// FUNCTION: STARFLEETOP 0x004d3d34
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tUIStage* tUIStage::scalar_deleting_destructor( unsigned char flags )
{
	fn_004d3d50();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: a string manager global that does not throw on a failed lookup.
// FUNCTION: STARFLEETOP 0x004d3d8e
// FUNCTION: STARFLEETOP 0x004d3d82
// FUNCTION: STARFLEETOP 0x004d3d75
tStrMgrCore g_0092e458 = 0;

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// HYPOTHESIS: the data at 0x00855798 is a fixed string; its text is not known.
extern const char g_00855798[];

// HYPOTHESIS: the stage object that 0x004d3e88 uses; its name is not known.
// FUNCTION: STARFLEETOP 0x004d3db8
// FUNCTION: STARFLEETOP 0x004d3dac
// FUNCTION: STARFLEETOP 0x004d3da2
tUIStage g_0092df18;

// FUNCTION: STARFLEETOP 0x004d3dc2
void fn_004d3dc2(char* aDest)
{
	strcpy(aDest, g_00855798);
}

// FUNCTION: STARFLEETOP 0x004d3dd3
void fn_004d3dd3(char* aDest)
{
	strcpy(aDest, "./Assets/Sprites/sprites.q3");
}

// HYPOTHESIS: the object at 0x00c690d0; its class is not known here.
extern void* g_00c690d0;

// FUNCTION: STARFLEETOP 0x004d3de4
void* fn_004d3de4()
{
	return g_00c690d0;
}

// FUNCTION: STARFLEETOP 0x004d3dea
bool tUIStage::fn_004d3dea()
{
	if( !g_009252b4->fn_004c4fbb() )
		return false;
	fn_004d3ef7( (long)"Dummy" );
	g_0092e458.mLoadStringFile( "assets/strings/aastrings.txt", false );
	return true;
}

// FUNCTION: STARFLEETOP 0x004d3e1f
void tUIStage::vfunction30()
{
	tObjBase::vfunction30();
	g_009252b4->fn_004c4de4();
}

// FUNCTION: STARFLEETOP 0x004d3e2f
void tUIStage::fn_004d3e2f()
{
	g_009252b4->fn_004c500b();
	fn_006749a0( 0 );
	fn_00673a20();
	fn_00682a40();
	fn_00683df0();
	g_0092e458.mDone();
	if( field_10 )
		vfunction35( 0 );
}

// FUNCTION: STARFLEETOP 0x004d3e75
void tUIStage::fn_004d3e75()
{
	fn_006749a0(0);
	fn_00673a20();
}

extern tUIStage g_0092df18;

// FUNCTION: STARFLEETOP 0x004d3e88
void fn_004d3e88()
{
	g_0092df18.fn_004d3e75();
}

// FUNCTION: STARFLEETOP 0x004d3e92
bool tUIStage::fn_004d3e92( c_tListBox_Base_Event *event )
{
	if( !g_009252b4->fn_004c50cf( (int *)event ) )
	{
		if( fn_00673aa0( event ) )
		{
			if( event->field_00 == 4 && g_0084b47c )
				g_0084b47c->vfunction7( 0x86, -1 );
		}
		else
		{
			if( event->field_00 != 0xe )
				return false;
			if( event->field_04 == 0x65 )
				g_00c69828.fn_00693150( 0, 1 );
		}
	}
	return true;
}
