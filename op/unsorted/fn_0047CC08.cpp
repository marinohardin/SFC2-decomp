//	fn_0047CC08.cpp: functions by 4 KB page, 0x0047cc08 to 0x0047cf6d.
// Evidence:  page (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/s_00844ed0_entry.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_SingleCampaignScreen.h"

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
#include <fstream>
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
