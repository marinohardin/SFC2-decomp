// Unit:      unsorted/tState_Namespace_TutorialSelector__tState_TutorialSelector.cpp
// Functions: 0x004881bd to 0x00488959, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_Tactical.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0047da06_slots.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/tVisObject.h"
#include "unsorted/fn_00488e86_owner.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/tState_TutorialSelector.h"
class tObject;
void fn_0060d7c6();
// Defined in fn_004D3143.cpp; its header does not declare it yet.
bool fn_004d31b2( long arg1, long arg2 );
void fn_004d3306( long arg1 );
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );
// HYPOTHESIS: a free function, as fn_0048575c of tState_SupplyDock.
void fn_0048843b();

void __stdcall fn_00488e97( int a, int b );

// HYPOTHESIS: eleven name/group pairs, with group pointers from 0x0084c1e4 at stride eight.
extern const char *g_0084c1e0[11][2];

// HYPOTHESIS: two globals whose addresses are passed to fn_004d31ed and fn_004d31b2; their types
// are not known.
extern char g_0084c1a8[];
extern char g_0084c1c0[];

// The state's name: a pointer to the string "TutorialSelector" (exe 0x0084c270).
extern char *g_0084c270;

// The names of the exit dialog ("CC_A3_ExitGame") and of three states the selector leads to
// ("VesselLibrary", "Credits" and "FilmRoom").
extern const char *g_0084c248;
extern const char *g_0084c260;
extern const char *g_0084c264;
extern const char *g_0084c26c;

extern bool g_00915c44;

// HYPOTHESIS: the object is a tSetupScript, whose fn_00534fc1 vfunction3 calls on it;
// fn_005EE000.cpp declares it with this class.
class fn_00534f60_owner;
extern fn_00534f60_owner g_00c2f468;

// HYPOTHESIS: walks the missions of one kind: returns the one after the given one, or the first for 0,
// as 0x0060e061 does with one more argument.
void *fn_0060e006( int kind, void *previous );
// The library's sort of the entries between the two pointers (0x004890d1); the last argument is the
// library's null pointer to the element type.
inline void fn_004890d1( fn_0048870a_entry *first, fn_0048870a_entry *last, fn_0048870a_entry *type ) { std::_Sort_0( first, last, type ); }

char fn_0046a713();
void fn_006071c8();
// HYPOTHESIS: returns the object 0x006071c8 is called on.
void *fn_00607150();

// HYPOTHESIS: a table of strings from 0x00915908 up to 0x00915c50, the end address of the
// loop in fn_004886b0.
extern tString g_00915908[];

namespace tState_Namespace_TutorialSelector
{

// The class is in unsorted/tState_TutorialSelector.h.

// FUNCTION: STARFLEETOP 0x004881bd
tState_TutorialSelector::tState_TutorialSelector()
{
	field_90 = 0;
	field_94 = 0;
	field_98 = 0;
	field_9c = 0;
}

// FUNCTION: STARFLEETOP 0x00488274 ??_GtState_TutorialSelector@tState_Namespace_TutorialSelector@@UAEPAXI@Z

// The destructor is the compiler's own: the class declares none.
// FUNCTION: STARFLEETOP 0x00488290 ??1tState_TutorialSelector@tState_Namespace_TutorialSelector@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0048831d
char *tState_TutorialSelector::vfunction13()
{
	return g_0084c270;
}

// The call at 0x004884d8 passes the state. The three tValueI<tString> vtables
// (0x0079b8a4) belong to the allocated values, not the receiver.
// FUNCTION: STARFLEETOP 0x00488323
void tState_TutorialSelector::fn_00488323()
{
	for ( int i = 0; i < 11; i++ )
		fn_004d35e3( g_0084c1e0[i][0], g_0084c1e0[i][1], 0 );

	fn_004d35ac( new tValueI<tString>, "VersionString" );
	fn_004d35ac( new tValueI<tString>, "TutorialDetailsTitle" );
	fn_004d35ac( new tValueI<tString>, "TutorialDetails" );
	fn_004d35ac( &field_b4, "RaceLogo" );
}

}

// FUNCTION: STARFLEETOP 0x0048843b
void fn_0048843b()
{
	for ( int i = 0; i < 11; i++ )
		fn_004d35fa( g_0084c1e0[i][1] );

	delete fn_004d35bf( "VersionString", false );
	delete fn_004d35bf( "TutorialDetailsTitle", false );
	delete fn_004d35bf( "TutorialDetails", false );
	fn_004d35bf( "RaceLogo", false );
}

namespace tState_Namespace_TutorialSelector
{

// FUNCTION: STARFLEETOP 0x004884b0
bool tState_TutorialSelector::vfunction2()
{
	field_5c = 500000;
	field_b0 = false;
	fn_0060d7c6();
	fn_00488323();
	// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
	((tCRandomSequence *)g_0090be9c)->mSetSeed( (int32u)g_00c7c120.mGetTick() );
	g_00898c24->vfunction9( "arrow" );
	fn_004d31ed( vfunction13(), 1, g_0084c1a8, 640, 480 );
	fn_004d31b2( (long)"TutorialList", (long)g_0084c1c0 );

	tString version( gObject_0090b730.fn_0060ca77() );
	fn_004d3179( "VersionString", version );
	field_8c = false;
	field_64 = "";
	field_94 = fn_004d3446( 0x10005 );
	field_98 = fn_004d3446( 0x10006 );
	field_9c = fn_004d3446( 0x10007 );
	if ( field_94 )
		field_94->vfunction67( 1, 0 );
	if ( field_98 )
		field_98->vfunction67( 1, 0 );
	if ( field_9c )
		field_9c->vfunction67( 1, 0 );
	fn_0048870a();

	gObject_0092deb4->vfunction86();
	gObject_0092deb4->vfunction109();
	int count = gObject_0092deb4->vfunction9();
	while ( count > 0 )
		gObject_0092deb4->vfunction15( --count );
	gObject_0090b730.fn_0060cac6();
	return true;
}

// HYPOTHESIS: a member of this class from the offsets it uses; the symbol table names none.
// FUNCTION: STARFLEETOP 0x00488653
void tState_TutorialSelector::fn_00488653()
{
	if ( field_94 )
		field_94->vfunction50();
	if ( field_98 )
		field_98->vfunction50();
	if ( field_9c )
		field_9c->vfunction50();
	// MATCH-ONLY: the range erase (0x00425ed6), kept as a vector of tObject pointers'.
	std::vector< tObject * > &objects = *(std::vector< tObject * > *)&field_a0;
	objects.erase( objects.begin(), objects.end() );
	// MATCH-ONLY: the original loads the vector into ecx for the call to 0x00488e97, whose symbol is a free function's.
	union { void (__stdcall *plain)( int, int ); void (fn_005717f7_vector::*member)( int, int ); } erase;
	erase.plain = fn_00488e97;
	fn_005717f7_vector &entries = field_0c;
	(entries.*erase.member)( (int)entries.m_first, (int)entries.m_last );
}

}

// HYPOTHESIS: __stdcall free function. The original pops its one argument and never reads
// ecx, so it could also be a member that does not use this; the symbol table gives no class.
// FUNCTION: STARFLEETOP 0x004886b0
int __stdcall fn_004886b0(const tString &name)
{
	for (int i = 0; i < 21; i++)
	{
		if (name == g_00915908[i])
			return i;
	}
	return 0;
}

// HYPOTHESIS: __stdcall free function, as fn_004886b0; copies out the string for the lowest
// set bit among the first 21.
// FUNCTION: STARFLEETOP 0x004886e0
void __stdcall fn_004886e0(unsigned long flags, tString &name)
{
	int i;
	for (i = 0; i < 21; i++)
	{
		if (flags & (1 << i))
			break;
	}
	name = g_00915908[i];
}

namespace tState_Namespace_TutorialSelector
{

// FUNCTION: STARFLEETOP 0x0048870a
void tState_TutorialSelector::fn_0048870a()
{
	tString unused;
	fn_00488653();

	fn_0048870a_mission *mission = 0;
	fn_0048870a_entry added;
	while ( ( mission = (fn_0048870a_mission *)fn_0060e006( 2, mission ) ) != 0 )
	{
		added.m_00 = mission;
		added.m_04 = mission->m_80;
		( (fn_00488e86_owner *)&field_0c )->fn_00488e86( (int)&added );
	}
	std::vector< fn_0048870a_entry > &entries = *(std::vector< fn_0048870a_entry > *)&field_0c;
	fn_004890d1( entries.begin(), entries.end(), 0 );

	for ( std::vector< fn_0048870a_entry >::iterator it = entries.begin(); it != entries.end(); ++it )
	{
		fn_0048870a_entry entry = *it;
		fn_0048870a_mission *shown = entry.m_00;
		( (fn_00571a58_owner *)&field_a0 )->fn_00571a69( (int)&shown );

		tString title( shown->m_14.c_str() );
		field_94->vfunction54( title, -1, 0, -1 );

		tString race;
		// MATCH-ONLY: the original loads this into ecx for the call to 0x004886e0, which ignores it.
		union { void (__stdcall *plain)( unsigned long, tString & ); void (tState_TutorialSelector::*member)( unsigned long, tString & ); } name;
		name.plain = fn_004886e0;
		(this->*name.member)( shown->m_48, race );
		field_98->vfunction54( race, -1, 0, -1 );

		tString number( "" );
		number.mAppendInt32s( shown->m_6c, 1 );
		field_9c->vfunction54( number, -1, 0, -1 );
	}

	if ( (unsigned int)field_94->vfunction44() > 0 )
	{
		field_94->vfunction69( 0 );
		field_98->vfunction69( 0 );
		field_9c->vfunction69( 0 );
		{
			// MATCH-ONLY: as in vfunction3, this goes into ecx for the call to 0x004886b0.
			union { int (__stdcall *plain)( const tString & ); int (tState_TutorialSelector::*member)( const tString & ); } find;
			find.plain = fn_004886b0;
			field_b4 = (this->*find.member)( *field_98->vfunction68() ) + 1;
		}
		field_94->vfunction67( 1, 0 );
		field_98->vfunction67( 1, 0 );
		field_9c->vfunction67( 1, 0 );
	}
	fn_00488c53();
}

// FUNCTION: STARFLEETOP 0x00488934
bool tState_TutorialSelector::vfunction4()
{
	fn_0048843b();
	fn_004d3306( (long) "TutorialList" );
	fn_004d32c4( vfunction13() );
	return true;
}

// FUNCTION: STARFLEETOP 0x00488959
void tState_TutorialSelector::vfunction3()
{
	c_0046aa10_message msg;

	if ( g_00915c44 )
		g_00915c44 = false;

	while ( fn_0046aa10( &msg ) )
	{
		if ( field_b0 )
		{
			switch ( msg.id )
			{
			case 0x1000e:
				{
					static tObject_0040ce21 marker( "I gave up!" );
					fn_004d32c4( g_0084c248 );
					fn_00469e0c( "Upsell" );
				}
				return;
			case 0x1000f:
				field_b0 = false;
				fn_004d32c4( g_0084c248 );
				break;
			}
		}
		else
		{
			switch ( msg.id )
			{
			case 0x202:
				// HYPOTHESIS: the message's second word is the list that sent it.
				if ( (c_00468677_source *)msg.m_04 == field_94 )
				{
					field_98->vfunction69( field_94->vfunction70() );
					field_9c->vfunction69( field_94->vfunction70() );
				}
				else if ( (c_00468677_source *)msg.m_04 == field_98 )
				{
					field_94->vfunction69( field_98->vfunction70() );
					field_9c->vfunction69( field_98->vfunction70() );
				}
				else if ( (c_00468677_source *)msg.m_04 == field_9c )
				{
					field_94->vfunction69( field_9c->vfunction70() );
					field_98->vfunction69( field_9c->vfunction70() );
				}
				( (tVisObject *)field_94 )->fn_0045f4c2();
				( (tVisObject *)field_98 )->fn_0045f4c2();
				( (tVisObject *)field_9c )->fn_0045f4c2();
				{
					// MATCH-ONLY: the original loads this into ecx for the call to 0x004886b0, which ignores it.
					union { int (__stdcall *plain)( const tString & ); int (tState_TutorialSelector::*member)( const tString & ); } find;
					find.plain = fn_004886b0;
					field_b4 = (this->*find.member)( *field_98->vfunction68() ) + 1;
				}
				fn_00488c53();
				break;
			case 0x102:
				fn_004d31ed( g_0084c248, 0, 0, 640, 480 );
				field_b0 = true;
				break;
			case 0x10002:
				// MATCH-ONLY: the cast passes the object in ecx to the symbol the table names.
				( (void (__fastcall *)( void * ))fn_006071c8 )( fn_00607150() );
				return;
			case 0x10000:
				gNetControl.fn_00433c46();
				fn_0046a713();
				return;
			case 0x1000a:
				fn_00469e0c( g_0084c264 );
				return;
			case 0x10001:
			case 0x10010:
				{
					reinterpret_cast<fn_0047da06_slots *>( gObject_0092deb4 )->vfunction38( field_b4.m18 - 1 );
					tString *name = field_94->vfunction68();
					if ( name )
					{
						gObject_0090b730.fn_0060ca42( 3 );
						gObject_0092deb4->vfunction114( 1 );
						( (tSetupScript &)g_00c2f468 ).fn_00534fc1( name->mCharStr(), true, 2 );
						return;
					}
				}
				break;
			case 0x1000c:
				fn_00469e0c( g_0084c260 );
				break;
			case 0x1000b:
				fn_00469e0c( "HotKeys" );
				break;
			case 0x1000d:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( g_0084c26c );
				return;
			}
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00488c52 _$E17

}
