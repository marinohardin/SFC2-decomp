// Unit:      unsorted/tUIStage_004D3EF7.cpp
// Functions: 0x004d3ef7 to 0x004d3fd6, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tUIStage.h"
#include <stdio.h>
#include "Tiger/tsay.h"
#include "Tiger/tgthread.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tVisGroupAsset.h"
#include "unsorted/c_00c690d0_Object.h"

extern c_00c690d0_Object *g_p00c690d0;

// HYPOTHESIS: only the slot at +0x9c is read (by 0x004d3f0f); the other names hold places.
class fn_004d3ef7_object : public tVisObject
{
public:
	virtual void vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
};

extern tSay g_00c693a0;	// HYPOTHESIS: the tSay 0x004d3fd6 warns through
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences that warning
// HYPOTHESIS: a debug print, empty in the release build, that the linker folded with the thread
// event log. MATCH-ONLY: the cast reaches that body (0x006c9980) under the SDK's name for it.
typedef void (*fn_006c9980_Message)( const char *message );

char *fn_0046abf2();
long fn_004d406d( const char* name );
void fn_00673850();	// HYPOTHESIS: a free function; the call loads no argument and no `this`

// FUNCTION: STARFLEETOP 0x004d3ef7
fn_004d3ef7_object* tUIStage::fn_004d3ef7( long arg1 )
{
	return fn_004d3f0f( fn_004d4687( arg1 ) );
}

// FUNCTION: STARFLEETOP 0x004d3f0f
fn_004d3ef7_object* tUIStage::fn_004d3f0f( tVisObject* arg1 )
{
	fn_004d3ef7_object* object = 0;
	if ( (unsigned long)arg1 > 0 )
	{
		object = (fn_004d3ef7_object*)( g_p00c690d0 ? g_p00c690d0->fn_00674780( (int)arg1 ) : 0 );
		if ( object )
			object->vfunction40();
	}
	return object;
}

// FUNCTION: STARFLEETOP 0x004d3f45
bool tUIStage::fn_004d3f45( long arg1, long arg2, long arg3 )
{
	tVisGroupAsset* group;
	if ( arg3 )
	{
		// HYPOTHESIS: 0x004d4687 returns the asset's id; tUIStage.h declares a pointer.
		unsigned long id = (unsigned long)fn_004d4687( arg3 );
		if ( id <= 0 )
			return false;
		group = (tVisGroupAsset*)g_00c69100.fn_00677060( id );
	}
	else
		group = fn_004d3fd6();
	if ( group )
	{
		for ( std::vector< c_0067b2b0 >::iterator it = group->field_5C.begin(); it != group->field_5C.end(); ++it )
		{
			// HYPOTHESIS: the element's words after its vftable: the asset's id, left and top.
			tBoundAsset* asset = (tBoundAsset*)g_00c69100.fn_00677060( *(int*) &it->field_04[0] );
			if ( asset->field_08 == (const char*)arg1 )
			{
				tRect* rect = (tRect*)arg2;
				int x = *(int*) &it->field_04[4];
				int y = *(int*) &it->field_04[8];
				rect->left = x;
				rect->top = y;
				rect->right = x + asset->field_5C;
				rect->bottom = y + asset->field_5E;
				return true;
			}
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004d3fd6
tVisGroupAsset* tUIStage::fn_004d3fd6()
{
	if ( !m53c )
	{
		char name[ 80 ];
		sprintf( name, "r%s", fn_0046abf2() );
		long id = fn_004d406d( name );
		m53c = (tVisGroupAsset*)g_00c69100.fn_00677060( id );
		if ( !m53c )
		{
			id = fn_004d406d( "r800x600" );
			m53c = (tVisGroupAsset*)g_00c69100.fn_00677060( id );
			if ( !m53c )
			{
				if ( !g_00c69414 )
				{
					const char* message = "Can not find template scene\n";
					( (fn_006c9980_Message)LogThreadEvent )( message );
					g_00c693a0.mSay( message );
				}
				fn_00673850();
			}
		}
	}
	return m53c;
}
