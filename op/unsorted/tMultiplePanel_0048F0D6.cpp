// Unit:      unsorted/tMultiplePanel_0048F0D6.cpp
// Functions: 0x0048f0d6 to 0x0048f689, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShadowBase.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlasmaPanel.h"
#include "unsorted/tPhaserPanel.h"
#include "unsorted/tPhaserXPanel.h"
#include "unsorted/tMaulerPanel.h"
#include "unsorted/tPhaserAPanel.h"
#include "unsorted/tPhaserBPanel.h"
#include "unsorted/tPhotonPanel.h"
#include "unsorted/tHeavyPhotonPanel.h"
#include "unsorted/tDisruptorPanel.h"
#include "unsorted/tHeavyDisruptorPanel.h"
#include "unsorted/tAMDPanel.h"
#include "unsorted/tMissilePanel.h"
#include "unsorted/tESGPanel.h"
#include "unsorted/tESGLancePanel.h"
#include "unsorted/tPPDPanel.h"
#include "unsorted/tFusionPanel.h"
#include "unsorted/tHellborePanel.h"
#include "unsorted/tSensorPanel.h"
#include "unsorted/tShieldsPanel.h"
#include "unsorted/fn_00491e52_owner.h"
#include "unsorted/tShuttlePanel.h"
#include "unsorted/tTractorPanel.h"
#include "unsorted/tTransporterPanel.h"

#include "unsorted/tEmptyPanelA6.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tMultiPlasmaPanel.h"
#include "unsorted/tMultiPlasmaXPanel.h"
#include "unsorted/tMultiPhaserPanel.h"
#include "unsorted/tMultiPhaserXPanel.h"
#include "unsorted/tMultiPhaserAPanel.h"
#include "unsorted/tMultiPhaserBPanel.h"
#include "unsorted/tMultiMaulerPanel.h"
#include "unsorted/tMultiPhotonPanel.h"
#include "unsorted/tMultiHeavyPhotonPanel.h"
#include "unsorted/tMultiDisruptorPanel.h"
#include "unsorted/tMultiHeavyDisruptorPanel.h"
#include "unsorted/tMultiESGPanel.h"
#include "unsorted/tMultiESGLancePanel.h"
#include "unsorted/tMultiPPDPanel.h"
#include "unsorted/tMultiFusionPanel.h"
#include "unsorted/tMultiHellborePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntityMgr.h"

// The panel area 6 shows.
extern tArea6Panel *g_00917084;
// HYPOTHESIS: whether that panel is the shields panel.
extern bool g_00917088;
extern tEntityMgr g_008e1060;

// Replaces the panel of area 6 with the one for the weapons picked on the player's ship: their
// kind's own panel when they share a kind, or the plain multiple panel (kind 0x36).
// HYPOTHESIS: the entity is a ship, and the byte at +0x136 picks the weapons, as in
// tMultiplePanel's constructor and slot 8.
// FUNCTION: STARFLEETOP 0x0048f0d6
void fn_0048f0d6()
{
	if( g_00917084 )
	{
		delete g_00917084;
		g_00917084 = 0;
	}
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if( !ship )
		return;
	tBaseWeapon **weapons = (tBaseWeapon **)ship->field_0xad4->vfunction58();
	int kind = -1;
	for( int i = 0; i < 0x19; i++ )
	{
		if( weapons[i] && weapons[i]->pad_136[0] )
		{
			switch( weapons[i]->vfunction13() )
			{
			case 0x0d:
			case 0x0e:
			case 0x0f:
			case 0x10:
			case 0x11:
			case 0x13:
			case 0x14:
				if( kind == -1 )
					kind = 0x0d;
				else if( kind != 0x0d )
					kind = 0x36;
				break;
			case 0x2c:
			case 0x2d:
			case 0x2e:
			case 0x2f:
			case 0x30:
			case 0x31:
				if( kind == -1 )
					kind = 0x2c;
				else if( kind != 0x2c )
					kind = 0x36;
				break;
			case 0x32:
				if( kind == -1 )
					kind = 0x32;
				else if( kind != 0x32 )
					kind = 0x36;
				break;
			case 0x19:
				if( kind == -1 )
					kind = 0x19;
				else if( kind != 0x19 )
					kind = 0x36;
				break;
			case 0x1a:
				if( kind == -1 )
					kind = 0x1a;
				else if( kind != 0x1a )
					kind = 0x36;
				break;
			case 0x1b:
			case 0x1c:
				if( kind == -1 )
					kind = 0x36;
				else if( kind != 0x1b )
					kind = 0x36;
				break;
			case 0x18:
				if( kind == -1 )
					kind = 0x18;
				else if( kind != 0x18 )
					kind = 0x36;
				break;
			case 0x00:
				if( kind == -1 )
					kind = 0x00;
				else if( kind != 0x00 )
					kind = 0x36;
				break;
			case 0x02:
				if( kind == -1 )
					kind = 0x02;
				else if( kind != 0x02 )
					kind = 0x36;
				break;
			case 0x03:
			case 0x04:
			case 0x05:
			case 0x06:
				if( kind == -1 )
					kind = 0x03;
				else if( kind != 0x03 )
					kind = 0x36;
				break;
			case 0x08:
				if( kind == -1 )
					kind = 0x08;
				else if( kind != 0x08 )
					kind = 0x36;
				break;
			case 0x15:
				if( kind == -1 )
					kind = 0x15;
				else if( kind != 0x15 )
					kind = 0x36;
				break;
			case 0x16:
				if( kind == -1 )
					kind = 0x16;
				else if( kind != 0x16 )
					kind = 0x36;
				break;
			case 0x17:
				if( kind == -1 )
				{
					kind = 0x36;
					break;
				}
				else if( kind != 0x17 )
					kind = 0x36;
				// The original goes on into the next case here.
			case 0x09:
				if( kind == -1 )
					kind = 0x09;
				else if( kind != 0x09 )
					kind = 0x36;
				break;
			case 0x0b:
				if( kind == -1 )
					kind = 0x0b;
				else if( kind != 0x0b )
					kind = 0x36;
				break;
			default:
				kind = 0x36;
				break;
			}
		}
	}
	switch( kind )
	{
	case 0x0d:
		g_00917084 = new tMultiPlasmaPanel();
		break;
	case 0x13:
		g_00917084 = new tMultiPlasmaXPanel();
		break;
	case 0x2c:
		g_00917084 = new tMultiPhaserPanel();
		break;
	case 0x32:
		g_00917084 = new tMultiPhaserXPanel();
		break;
	case 0x19:
		g_00917084 = new tMultiPhaserAPanel();
		break;
	case 0x1a:
		g_00917084 = new tMultiPhaserBPanel();
		break;
	case 0x1b:
	case 0x1c:
		g_00917084 = new tMultiplePanel();
		break;
	case 0x18:
		g_00917084 = new tMultiMaulerPanel();
		break;
	case 0x00:
		g_00917084 = new tMultiPhotonPanel();
		break;
	case 0x02:
		g_00917084 = new tMultiHeavyPhotonPanel();
		break;
	case 0x03:
		g_00917084 = new tMultiDisruptorPanel();
		break;
	case 0x08:
		g_00917084 = new tMultiHeavyDisruptorPanel();
		break;
	case 0x15:
		g_00917084 = new tMultiESGPanel();
		break;
	case 0x16:
		g_00917084 = new tMultiESGLancePanel();
		break;
	case 0x17:
		g_00917084 = new tMultiPPDPanel();
		break;
	case 0x09:
		g_00917084 = new tMultiFusionPanel();
		break;
	case 0x0b:
		g_00917084 = new tMultiHellborePanel();
		break;
	default:
		g_00917084 = new tMultiplePanel();
		break;
	}
	tMultiplePanel *panel = (tMultiplePanel *)g_00917084;
	panel->vfunction8();
	panel->vfunction4();
	g_00917088 = false;
}

// FUNCTION: STARFLEETOP 0x0048f67f
void tMultiplePanel::vfunction6()
{
	vfunction8();
}

// Replaces the panel of area 6 with the one for the given weapon or system. The weapons' kinds
// are the ones their creators pass to slot 11 (vfunction12), an index into g_00841ddc.
// HYPOTHESIS: the first 1004 bytes match; the rest is not compared, because the function list has
// a row at 0x0048f7b6, a case of this switch, and stops the function at 0x0048fa75. Unproven
// there: the end of the function and the switch's tables, so the kinds of the systems (0x36 to
// 0x5a), those with no weapon creator (0x1b to 0x1e, 0x2a, 0x2b), and the kind that changes
// nothing (the original's jump table has 24 entries, one more than there are panels).
// FUNCTION: STARFLEETOP 0x0048f689
void fn_0048f689( fn_004a7639_Object *aObject )
{
	if( g_00917084 )
	{
		delete g_00917084;
		g_00917084 = 0;
	}
	if( aObject )
	{
		switch( aObject->vfunction13() )
		{
		case 0x0d:
		case 0x0e:
		case 0x0f:
		case 0x10:
		case 0x11:
		case 0x13:
		case 0x14:
			g_00917084 = new tPlasmaPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x2c:
		case 0x2d:
		case 0x2e:
		case 0x2f:
		case 0x30:
		case 0x31:
			g_00917084 = new tPhaserPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x32:
			g_00917084 = new tPhaserXPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x18:
			g_00917084 = new tMaulerPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x19:
			g_00917084 = new tPhaserAPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x1a:
			g_00917084 = new tPhaserBPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x00:
		case 0x01:
			g_00917084 = new tPhotonPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x02:
			g_00917084 = new tHeavyPhotonPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x03:
		case 0x04:
		case 0x05:
		case 0x06:
		case 0x07:
			g_00917084 = new tDisruptorPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x08:
			g_00917084 = new tHeavyDisruptorPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x12:
		case 0x33:
		case 0x34:
		case 0x35:
			g_00917084 = new tAMDPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x1f:
		case 0x20:
		case 0x21:
		case 0x22:
		case 0x23:
		case 0x24:
		case 0x25:
		case 0x26:
		case 0x27:
		case 0x28:
		case 0x29:
			g_00917084 = new tMissilePanel( (tDroneRack *)aObject );
			g_00917088 = false;
			break;
		case 0x15:
			g_00917084 = new tESGPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x16:
			g_00917084 = new tESGLancePanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x17:
			g_00917084 = new tPPDPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x09:
		case 0x0a:
			g_00917084 = new tFusionPanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x0b:
		case 0x0c:
			g_00917084 = new tHellborePanel( (tBaseWeapon *)aObject );
			g_00917088 = false;
			break;
		case 0x50:
			g_00917084 = new tSensorPanel( (tSensorGroupSystem *)aObject );
			g_00917088 = false;
			break;
		case 0x37:
		case 0x38:
		case 0x39:
		case 0x3a:
		case 0x3b:
		case 0x3c:
		{
			tShieldsPanel *panel = new tShieldsPanel( (tBaseWeapon *)aObject );
			if( !g_00917088 )
				((fn_00491e52_owner *)panel)->fn_00491e52();
			g_00917084 = panel;
			g_00917088 = true;
			break;
		}
		case 0x5a:
			g_00917084 = new tShuttlePanel( (tShuttleBaySystem *)aObject );
			g_00917088 = false;
			break;
		case 0x4c:
			g_00917084 = new tTractorPanel( (tTractorSystem *)aObject );
			g_00917088 = false;
			break;
		case 0x4f:
			g_00917084 = new tTransporterPanel( (tTransporterSystem *)aObject );
			g_00917088 = false;
			break;
		case 0x36:
			break;
		default:
			g_00917084 = new tEmptyPanelA6();
			g_00917088 = false;
			break;
		}
	}
	else
		g_00917084 = new tEmptyPanelA6();
	if( g_00917084 )
		g_00917084->vfunction4();
}
