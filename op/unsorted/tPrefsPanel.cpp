//	tPrefsPanel.cpp: tPrefsPanel, the preferences panel of the tactical screen.
// Unit:      unsorted/tPrefsPanel.cpp
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tApplication.h"
#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tHelpMgr_Base.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tUIStage.h"

long fn_004d338b( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d3416( long arg1 );
void __cdecl fn_004aba3c( char value );
void __cdecl fn_004aba46();

// HYPOTHESIS: the radio button of "CameraRadio" for each camera the manager's slot 8 returns.
extern int g_0084c61c[];
extern const char g_0079ff98[];
extern char g_00c38458;		// "ASCIICharacterSet"
extern tUIStage g_0092e4a0;
extern tScrollText_Base *g_00969088;
// HYPOTHESIS: the help manager: slot 9 switches the quick tips on or off and slot 10 returns the
// flag, as in tHelpMgr_SFC.
extern tHelpMgr_Base *g_009252b4;

// HYPOTHESIS: the object at 0x00918888 is the camera manager, as slot 1 of tState_Tactical has it.
#define CAMERA_MGR ( (tState_Namespace_Tactical::tCameraMgr *) gObject_00918888 )

// HYPOTHESIS: layout recovered from the constructor; unknown members are padding.
class tPrefsPanel : public tArea3Panel
{
public:
	tPrefsPanel( int param_1 );
	virtual void vfunction3( int *param_1 );
	virtual void vfunction4();

	int m_n08;	// HYPOTHESIS: the panel's kind; the constructor sets 10
	char m_pad0c[8];
	int m_n14;	// HYPOTHESIS: type; the constructor's argument
};

// FUNCTION: STARFLEETOP 0x0048c969
tPrefsPanel::tPrefsPanel( int param_1 )
	: m_n14( param_1 )
{
	m_n08 = 10;
	m_psz04 = "A3_PREFS";
	fn_004d3331( m_psz04 );
	if( gObject_0092deb4->vfunction57() )
	{
		char name[128];
		g_0092e4a0.fn_004d4aac( "Area3SpeedDragBar", name );
		fn_004d346f( name, m_psz04 );
	}
	fn_004d3564( m_psz04, "CameraRadio", g_0084c61c[CAMERA_MGR->vfunction9()] );
	bool lock = CAMERA_MGR->vfunction11();
	fn_004d33a8( 0x10088, lock ? 1 : 0 );
}

// Handles a click on one of the panel's controls; the argument points at the control's id.
// HYPOTHESIS: fn_004d3416 returns the control's new state; its claimed declaration says void.
// MATCH-ONLY: the call goes through a cast until that declaration is corrected.
// FUNCTION: STARFLEETOP 0x0048ca35
void tPrefsPanel::vfunction3( int *param_1 )
{
	switch( *param_1 )
	{
	default:
		tArea3Panel::vfunction3( param_1 );
		break;
	case 0x10120:
		{
			int state = fn_004d338b( 0x10120 );
			switch( state )
			{
			case 1:
				fn_004aba3c( 1 );
				break;
			case 0:
				fn_004aba46();
				break;
			}
			g_p008cc580->vfunction6( "UI", "Grid", state );
		}
		break;
	case 0x1011f:
		{
			int state = fn_004d338b( 0x1011f );
			if( ( state == 0 && !g_009252b4->fn_00508f68() ) || ( state == 1 && g_009252b4->fn_00508f68() ) )
				state = ( (long (*)( long )) fn_004d3416 )( 0x1011f );
			// The original leaves the text unset for any other state.
			const char *text;
			switch( state )
			{
			case 1:
				text = !g_00c38458 ? "QuickTips enabled" : "Quicktips ein";
				g_009252b4->fn_004c5091( 1 );
				break;
			case 0:
				text = !g_00c38458 ? "QuickTips disabled" : "Quicktips aus";
				g_009252b4->fn_004c5091( 0 );
				break;
			}
			g_00969088->vfunction7( text, 0 );
			g_p008cc580->vfunction6( "UI", "QuickTip", state );
		}
		break;
	case 0x10088:
		{
			bool lock = CAMERA_MGR->vfunction11() ^ true;
			CAMERA_MGR->vfunction10( lock );
			fn_004d33a8( 0x10088, lock ? 1 : 0 );
			const char *text;
			if( lock )
				text = !g_00c38458 ? "Camera lock on target enabled" : "Kamera folgt Ziel";
			else
				text = !g_00c38458 ? "Camera lock on target disabled" : "Kamera folgt Ziel nicht";
			g_00969088->vfunction7( text, (long) g_0079ff98 );
		}
		break;
	case 0x10087:
		switch( fn_004d3551( (long) m_psz04, (long) "CameraRadio" ) )
		{
		case 4:
			CAMERA_MGR->vfunction8( 2 );
			break;
		case 3:
			CAMERA_MGR->vfunction8( 5 );
			break;
		case 2:
			CAMERA_MGR->vfunction8( 3 );
			break;
		case 1:
			CAMERA_MGR->vfunction8( 0 );
			break;
		}
		break;
	}
}
