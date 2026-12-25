#include "unsorted/tObject_0090b730.h"
#include "unsorted/tShipSpecs.h"
#include "unsorted/fn_0048270f_object.h"
#include "unsorted/tState_Skirmish.h"
#include "unsorted/tCampaignState.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0047da06_slots.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: a container with a 12-byte header and 0x20-byte elements starting at +0xc, and an
// element count at +0x100c; its original class is not known.
class fn_0048179b_Object
{
public:
	char* fn_0048179b();
	char	fUnknown_00[0xc];
	char	fElements[0x1000];
	int		fCount;
};

// FUNCTION: STARFLEETOP 0x0048179b
char* fn_0048179b_Object::fn_0048179b()
{
	return (char*)this + 0xc + fCount * 0x20;
}

int __stdcall fn_00481bf2( int id );

// HYPOTHESIS: leaves the current screen, pushes its name on the queue at +0x1124 (declared as
// c_0045dece in tCampaignState.h) and opens the one the control asks for.
// MATCH-ONLY: the original loads ecx with this before 0x00481bf2, as for a member; its claimed
// symbol is a free __stdcall function, so it is called through a member pointer.
// FUNCTION: STARFLEETOP 0x004817ef
void tState_Skirmish::fn_004817ef( int id )
{
	long team = fn_004d3551( (long)field_0x1118, field_0x111c );
	switch (id)
	{
	case 0x10006:
	case 0x10007:
	case 0x10008:
	{
		int slot = id - 0x10006;
		long race;
		if (team != -1)
			race = ((fn_00482eef_Object *)field_0x1154)->fn_00482eef( team, 0 );
		else
			race = 0;
		if (race == -1)
			break;
		fn_004d32c4( field_0x1118 );
		((c_0045dece *)&field_0x1124)->fn_0045dece( &field_0x1118 );
		long kind = ((fn_00482eef_Object *)field_0x1154)->fn_00482ebb( team, slot );
		if (kind == -1)
			kind = 3;
		fn_00481aef( race, kind );
		break;
	}
	case 0x10003:
	case 0x10004:
	case 0x10005:
	{
		fn_004d32c4( field_0x1118 );
		((c_0045dece *)&field_0x1124)->fn_0045dece( &field_0x1118 );
		long kind = ((fn_00482eef_Object *)field_0x1154)->fn_00482ebb( 0, id - 0x10003 );
		if (kind == -1)
			kind = 3;
		fn_00481aef( gObject_0092deb4->vfunction39(), kind );
		break;
	}
	case 0x1001c:
	case 0x1001d:
	case 0x1001e:
	case 0x1001f:
	{
		long race;
		if (team != -1)
			race = ((fn_00482eef_Object *)field_0x1154)->fn_00482eef( team + 1, 0 );
		else
			race = 0;
		fn_004d32c4( field_0x1118 );
		((c_0045dece *)&field_0x1124)->fn_0045dece( &field_0x1118 );
		union { int (__stdcall *fn)( int ); int (tState_Skirmish::*member)( int ); } a;
		a.fn = fn_00481bf2;
		fn_00481aef( race, (this->*a.member)( id ) );
		break;
	}
	case 0x10021:
		fn_004d32c4( field_0x1118 );
		((c_0045dece *)&field_0x1124)->fn_0045dece( &field_0x1118 );
		fn_0048224d();
		break;
	case 0x105:
	case 0x10020:
		fn_004d32c4( field_0x1118 );
		((c_0045dece *)&field_0x1124)->fn_0045dece( &field_0x1118 );
		((fn_0047da06_slots *)gObject_0092deb4)->vfunction38( field_0x10 );
		if (!field_0x1120)
			fn_00482351();
		else
			fn_0048232a();
		break;
	}
}

// The class is in unsorted/fn_00481a1c_List.h.
#include "unsorted/fn_00481a1c_List.h"
extern fn_00481a1c_List g_008949a0;
long __fastcall fn_005c7fb3( char* param_1 );

// HYPOTHESIS: __stdcall (the caller leaves its two arguments to the callee).
// FUNCTION: STARFLEETOP 0x00481a1c
bool __stdcall fn_00481a1c( int a, int b )
{
	bool found = false;
	char (*names)[0x20] = new char[0x80][0x20];
	int count = g_008949a0.fn_0040a6cd( a, b, names[0], 0x80, 0x20 );
	while (count--)
	{
		tShipSpecs specs;
		bool exists = g_008949a0.fn_0040a621( names[count], &specs );
		if (!exists)
			continue;
		long value = specs.m_5e0;
		if (value <= fn_005c7fb3( (char *)&gObject_0090b730 ))
		{
			found = true;
			break;
		}
	}
	delete [] names;
	return found;
}

extern char g_0084a8a0[];
long fn_004d33a8( long arg1, long arg2 );

// HYPOTHESIS: shows the vessel library for a race and a ship kind; the two controls are enabled
// when exactly one ship of the list passes 0x00481c1d.
// FUNCTION: STARFLEETOP 0x00481aef
void tState_Skirmish::fn_00481aef( long race, long kind )
{
	field_0x1118 = "VesselLibrary";
	field_0x10 = gObject_0092deb4->vfunction39();
	((fn_0047da06_slots *)gObject_0092deb4)->vfunction38( race );
	fn_004d31ed( field_0x1118, 0, g_0084a8a0, 640, 480 );
	tShipUI *p = &field_0x14;
	// MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
	void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
	(p->*f)( race, kind, (int)"HULL_TEMPLATE", (int)field_0x1118 );
	int count = 0;
	do
	{
		if (((fn_0048270f_object *)this)->fn_00481c1d( &p->m_0c[p->m_100c] ))
			count++;
		p->fn_004cd2f6();
	} while (field_0x14.m_100c != 0);
	fn_004d34c5( 0x10018, count == 1 );
	fn_004d34c5( 0x10019, count == 1 );
	while (!((fn_0048270f_object *)this)->fn_00481c1d( &p->m_0c[p->m_100c] ))
		p->fn_004cd2f6();
	p->fn_004cd739();
	field_0x0c = kind;
	fn_004d33a8( 0x10026, kind - 1 );
}

// HYPOTHESIS: __stdcall (the callee pops its argument and reads no this).
// FUNCTION: STARFLEETOP 0x00481bf2
int __stdcall fn_00481bf2( int id )
{
	switch (id)
	{
	case 0x1001c:
		return 4;
	case 0x1001d:
		return 3;
	case 0x1001e:
		return 2;
	case 0x1001f:
		return 0;
	default:
		return -1;
	}
}

// HYPOTHESIS: true when the ship type of this name exists and its level is one the game allows.
// FUNCTION: STARFLEETOP 0x00481c1d
char fn_0048270f_object::fn_00481c1d( void *entry )
{
	bool allowed = false;
	tShipSpecs specs;
	bool found = g_008949a0.fn_0040a621( (const char *)entry, &specs );
	if ( found )
	{
		long level = specs.m_5e0;
		if ( level <= fn_005c7fb3( (char *)&gObject_0090b730 ) )
			allowed = true;
	}
	return allowed;
}

#include <string>
#include <string.h>
#include "Tiger/tstring.h"
#include "unsorted/tApplication.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0046305c_object.h"
#include "unsorted/fn_00483398_owner.h"
#include "unsorted/fn_004635ea_Object.h"

void fn_0060d7c6();
void *fn_0060e061( int param_1, int param_2, void *param_3 );
const char *fn_0060e219( const tString &name );
void fn_007364c0( char *aDest, const char *aSource );
void fn_00483dd4( fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object* );

// HYPOTHESIS: a member of this class, by the offsets it uses: fills the screen's list with the
// string of each entry 0x0060e061 walks, and selects the entry at index.
// FUNCTION: STARFLEETOP 0x00481c8e
void tState_Skirmish::fn_00481c8e( int index, int param_2 )
{
	fn_0060d7c6();
	if (strcmp( field_0x1118, "CustomSkmsh" ) != 0 && !field_0x1120)
		field_0x1198 = fn_004d3446( 0x10012 );
	else if (strcmp( field_0x1118, "CustomSkirmishADV" ) != 0)
		field_0x1198 = fn_004d3446( 0x10014 );
	else
		field_0x1198 = fn_004d3446( 0x10013 );
	if (field_0x1198)
	{
		field_0x1198->vfunction50();
		void *entry;
		// HYPOTHESIS: the entry's class is not known; only the std::string at +0x14 is read.
		for (entry = fn_0060e061( gObject_0092deb4->vfunction39(), 4, 0 ); entry; entry = fn_0060e061( gObject_0092deb4->vfunction39(), 4, entry ))
		{
			tString text( ((const std::string *)((char *)entry + 0x14))->c_str() );
			field_0x1198->vfunction54( text, -1, 0, -1 );
		}
		if (g_p008cc580->vfunction5( "Bonus", "BonusMissions", 0 ))
		{
			for (entry = fn_0060e061( gObject_0092deb4->vfunction39(), 9, 0 ); entry; entry = fn_0060e061( gObject_0092deb4->vfunction39(), 9, entry ))
			{
				tString text( ((const std::string *)((char *)entry + 0x14))->c_str() );
				field_0x1198->vfunction54( text, -1, 0, -1 );
			}
		}
		fn_00481e33( field_0x1198 );
		field_0x1198->vfunction69( index );
		field_0x1198->vfunction67( 1, 0 );
		fn_00481f7b( index, param_2 );
	}
}

// HYPOTHESIS: a member of this class: sorts the names in the control and queues the script of each
// at +0x1138, as 0x004629b7 does for its own control.
// MATCH-ONLY: the queue's and the vector's members are reached through casts to the classes their
// folded bodies are claimed on.
// FUNCTION: STARFLEETOP 0x00481e33
void tState_Skirmish::fn_00481e33( c_00468677_source *control )
{
	((c_0045dece *)&field_0x1138)->fn_0045df74( ((c_0045dece *)&field_0x1138)->mBegin(), ((c_0045dece *)&field_0x1138)->mEnd() );
	if (control)
	{
		fn_005717f7_vector names;
		int count = control->vfunction44();
		while (count--)
		{
			control->vfunction69( count );
			tString text( *control->vfunction68() );
			fn_004635ea_Object name;
			fn_007364c0( name.m00, text.mCharStr( 0 ) );
			((fn_00483398_owner *)&names)->fn_00483398( (int)&name );
			fn_00483dd4( (fn_004635ea_Object *)names.m_first, (fn_004635ea_Object *)names.m_last, 0 );
		}
		control->vfunction50();
		fn_004635ea_Object *p = (fn_004635ea_Object *)names.m_first;
		while (p != (fn_004635ea_Object *)names.m_last)
		{
			tString text( p->m00 );
			control->vfunction54( text, -1, 0, -1 );
			const char *script = fn_0060e219( text );
			((fn_0046305c_object *)&field_0x1138)->fn_0046305c( (const int &)script );
			++p;
		}
	}
}

#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_0052a2ae_owner.h"
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_0046b6ac_Object.h"

void fn_0060de93( char *aRecord );
void *fn_0060df6e();
C_0060e11e *fn_0060e11e();
void fn_004d32ef( long arg1, long arg2, long arg3 );
void __stdcall fn_00482133( int count );
// HYPOTHESIS: a table of three control names; the first shows the mission's title.
extern const char *g_0084a890[];

// HYPOTHESIS: selects the mission at an index of the queue at +0x1138 and a place in it: loads its
// script, shows its map and title, and sets the controls its script allows. The script is read as
// fn_00529e49_owner, the record with a string at +0x24, flags at +0x84 and a vector at +0x8c.
// MATCH-ONLY: the original loads ecx with this before 0x00482133, as for a member; its claimed
// symbol is a free __stdcall function, so it is called through a member pointer.
// FUNCTION: STARFLEETOP 0x00481f7b
void tState_Skirmish::fn_00481f7b( int index, int param_2 )
{
	if (field_0x1138.mEmpty())
		return;
	field_0x1288 = index;
	field_0x128c = param_2;
	field_0x1198->vfunction69( index );
	tString name( *(((c_0045dece *)&field_0x1138)->mBegin() + field_0x1288) );
	fn_0060de93( (char *)&name );
	if (!fn_0060df6e())
		return;
	C_0060e11e *script = fn_0060e11e();
	if (!script)
		return;
	tRect area;
	fn_004d32ef( (long)"cSkirmishMapArea", (long)&area, (long)field_0x1118 );
	area.mOffset( field_0x1280, field_0x1284 );
	tPoint center;
	center.x = (area.left + area.right) / 2;
	center.y = (area.top + area.bottom) / 2;
	((fn_0046b6ac_Object *)&field_0x1228)->fn_0046b6df( &area, (int)&center, (int)&((fn_00529e49_owner *)script)->m_8c[param_2] );
	((fn_0046b6ac_Object *)&field_0x1228)->fn_0046b800( 1 );
	field_0x1290 = field_0x128c;
	tString title( ((fn_00529e49_owner *)script)->m_24 );
	fn_004d3179( g_0084a890[0], title );
	union { void (__stdcall *fn)( int ); void (tState_Skirmish::*member)( int ); } a;
	a.fn = fn_00482133;
	(this->*a.member)( ((fn_0052a2ae_owner *)script)->fn_0052a2ae() );
	if (((fn_00529e49_owner *)script)->m_84 & 2)
		fn_004d34c5( 0x10020, true );
	else
		fn_004d34c5( 0x10020, false );
	fn_00482688();
}
