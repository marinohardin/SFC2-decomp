//	tState_Namespace_SingleCampaignScreen__tState_SingleCampaignScreen_0047CC08.cpp: functions by 4 KB page, 0x0047cc08 to 0x0047cf6d.
// Evidence:  page (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/s_00844ed0_entry.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_SingleCampaignScreen.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_0047935a_tree.h"
#include "unsorted/fn_0047d982_owner.h"
#include "unsorted/tObject_00479331.h"
#include "unsorted/tVisObject.h"

// MATCH-ONLY: defined in unsorted/fn_0047D000.cpp (0x0047dda0).
namespace std { template<> void vector<tCampaignInfo>::push_back( const tCampaignInfo &value ); }

// HYPOTHESIS: the table of controls this state registers, in the entry type the other states use. In
// the exe's data the first word of each entry is a number (0x104, 0x10000, 0x10003...) and the second
// points to the control's name, so the field names of the shared type do not fit.
extern s_00844ed0_entry g_0084a010[12];
// "CharacterName", "TourText", "MapDetailsTitle" and "MapDetails".
extern const char *g_0084a070;
extern const char *g_0084a074;
extern const char *g_0084a0bc;
extern const char *g_0084a0c0;

namespace tState_Namespace_SingleCampaignScreen
{

// FUNCTION: STARFLEETOP 0x0047cc08
void tState_SingleCampaignScreen::fn_0047cc08()
{
	for (int i = 0; i < 12; i++)
		fn_004d35e3( g_0084a010[i].name, g_0084a010[i].group, 0 );

	fn_004d35ac( &field_d24, "RaceLogo" );
	fn_004d35ac( &field_d44, g_0084a070 );
	// HYPOTHESIS: slot 5 returns a tString by reference (the original hands its result straight to
	// tString::operator=); the shared header still declares it const char *.
	field_d44 = *(const tString *)gObject_0092deb4->vfunction5();
	fn_004d35ac( new tValueI<tString>, g_0084a074 );
	fn_004d35ac( new tValueI<tString>, g_0084a0bc );
	fn_004d35ac( new tValueI<tString>, g_0084a0c0 );
}

}

// HYPOTHESIS: the owner is unknown (ecx is not read); it unregisters what 0x0047cc08 registers.
// FUNCTION: STARFLEETOP 0x0047cd54
void fn_0047cd54()
{
	for (int i = 0; i < 12; i++)
		fn_004d35fa( g_0084a010[i].group );

	fn_004d35bf( "RaceLogo", false );
	fn_004d35bf( g_0084a070, false );
	fn_004d35bf( g_0084a074, true );
	fn_004d35bf( g_0084a0bc, true );
	fn_004d35bf( g_0084a0c0, true );
}

#include <windows.h>
#include "unsorted/fn_00404230_open.h"
#include <sstream>

// HYPOTHESIS: reads every campaign file of a directory into the list; the owner is unknown (the
// original ignores ecx).
// FUNCTION: STARFLEETOP 0x0047cdb2
void __stdcall fn_0047cdb2( const char *directory, std::vector<tCampaignInfo> *campaigns )
{
	campaigns->clear();
	std::stringstream pattern;
	pattern << directory << "\\*.mct";
	WIN32_FIND_DATAA found;
	HANDLE find = FindFirstFileA( pattern.str().c_str(), &found );
	if ( find != INVALID_HANDLE_VALUE )
	{
		do
		{
			std::stringstream path;
			path << directory << "\\" << found.cFileName;
			std::ifstream file( path.str().c_str(), std::ios::in | std::ios::binary );
			tCampaignInfo info( file );
			campaigns->push_back( info );
		} while ( FindNextFileA( find, &found ) );
		FindClose( find );
	}
}

// HYPOTHESIS: prefixes put before the title and the text of the map's details, as in
// tState_GameBrowser.
extern char g_008444c0[];
extern char g_00844dd0[];

// MATCH-ONLY: the library vector's copy constructor, claimed under the other type's name (0x00571b81).
inline fn_005717f7_vector::fn_005717f7_vector( const fn_00571b81_vector& x )
{
	( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( x );
}

namespace tState_Namespace_SingleCampaignScreen
{

// Shows the selected campaign's title and description, and takes over its list at +0xa8.
// HYPOTHESIS: the list's values are the keys 0x0047d982 looks up in the map at +0xd9c.
// FUNCTION: STARFLEETOP 0x0047cf6d
void tState_SingleCampaignScreen::fn_0047cf6d()
{
	int index = field_d84->vfunction70();
	if ( field_d84 != 0 )
	{
		( (tVisObject *)field_d84 )->fn_0045f4c2();
		if ( field_d84->vfunction70() >= 0 && field_d84->vfunction70() < field_d88.size() )
		{
			tString text = tString( g_008444c0 ) + tString( field_d88[index].m_48.c_str() );
			fn_004d3179( g_0084a0bc, text );
			text = tString( g_00844dd0 ) + tString( field_d88[index].m_58.c_str() );
			fn_004d3179( g_0084a0c0, text );
		}
	}

	( (fn_0047935a_tree *)&field_d9c )->clear();
	fn_005717f7_vector list( (const fn_00571b81_vector &)field_d88[index].m_a8 );
	for ( void **it = list.m_first; it != list.m_last; ++it )
		*( (tObject_00479331 *)&field_d9c )->fn_00479331( (char *)it ) = *(int *)it;
	( (fn_0047d982_owner *)this )->fn_0047da06( gObject_0092deb4->vfunction39() );
	( (fn_0047d982_owner *)this )->fn_0047d982( 0 );
}

}
