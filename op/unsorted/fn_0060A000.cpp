// Unit:      unsorted/fn_0060A000.cpp
// Functions: 0x0060a077 to 0x0060a7c9, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>

#define FN_0060A54D_CLASS_NAMES 1	// the class with dc_GetRankName
#include "unsorted/tPanelMgr.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/SharedEnums.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/tMetaClientMapPanel.h"

fn_005f745f_object* fn_005f72ab();
long fn_004d3551( long, long );

extern void *g_0087b684;	// points to "InitialMeta"
extern void *g_0087b68c;	// points to "MetaMainNavigatorRadio"
extern void *g_0087b690;	// points to "MetaSideBarRadio"

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// MATCH-ONLY: the value's destructor, inline as in unsorted/fn_005F745F.cpp.
inline fn_0055fe12_value::~fn_0055fe12_value()
{
}

extern char g_00c38458;		// "ASCIICharacterSet"

// The name of a rank.
// FUNCTION: STARFLEETOP 0x0060a077
std::string fn_0060a54d_class::dc_GetRankName( int rank )
{
	switch( rank )
	{
	case 0:
		return "Ensign";
	case 1:
		return "Lieutenant";
	case 2:
		if( !g_00c38458 )
			return "Lt. Commander";
		return "Lieutenant Commander";
	case 3:
		return "Captain";
	case 4:
		return "Commodore";
	case 5:
		if( !g_00c38458 )
			return "Rear Admiral";
		return "Konteradmiral";
	case 6:
		return "Admiral";
	case 7:
		if( !g_00c38458 )
			return "Fleet Admiral";
		return "Flottenadmiral";
	case -1:
		return "Undefined Rank";
	default:
		return "Uknown Rank";
	}
}

// The name of a ship's class.
// FUNCTION: STARFLEETOP 0x0060a21f
std::string fn_0060a54d_class::dc_GetShipClassName( int classType )
{
	switch( classType )
	{
	case kNoClassType:
		return "NoClassType";
	case kClassShuttle:
		return "Shuttle";
	case kClassPseudoFighter:
		return "PF";
	case kClassFreighter:
		return "Freighter";
	case kClassCarrier:
		return "Carrier";
	case kClassFrigate:
		return "Frigate";
	case kClassDestroyer:
		return "Destroyer";
	case kClassWarDestroyer:
		return "War Destroyer";
	case kClassLightCruiser:
		return "Light Cruiser";
	case kClassNewHeavyCruiser:
		return "New Hvy Cruiser";
	case kClassHeavyCruiser:
		return "Heavy Cruiser";
	case kClassHeavyBattlecruiser:
		return "Hvy Btl Cruiser";
	case kClassDreadnought:
		return "Dreadnought";
	case kClassBattleship:
		return "Battleship";
	case kClassBaseStation:
		return "Base Station";
	case kClassBattleStation:
		return "Battle Station";
	case kClassStarBase:
		return "Starbase";
	case kClassMonster:
		return "Monster";
	case kClassPlanets:
		return "Planets";
	case kClassSpecial:
		return "Special";
	default:
		return "Unknown";
	}
}

// Queues a message with its colour.
// HYPOTHESIS: the second argument is a colour, from the values the callers pass.
// FUNCTION: STARFLEETOP 0x0060a4b8
void fn_0060a54d_class::dc_QueueMessage( const std::string& message, long color )
{
	fn_005f72ab()->FUN_005f755c( fn_0055fe12_value( message, color ) );
}

// HYPOTHESIS: a member of tPanelMgr, whose callers use it; its container at +0x1f0 is read here as
// the map of panels, and key 1 is the mission panel.
// MATCH-ONLY: tPanelMgr seen as holding the standard map.
struct fn_0060a500_view
{
	char	pad00[0x1f0];
	std::map< int, tMetaClientPanel * >	m_1f0;
};

// FUNCTION: STARFLEETOP 0x0060a500
fn_005ed4ad_object *tPanelMgr::dc_GetMissionPanel()
{
	fn_0060a500_view *self = (fn_0060a500_view *)this;
	int key = 1;
	std::map< int, tMetaClientPanel * >::iterator it = self->m_1f0.find( key );
	if (it != self->m_1f0.end()) {
		return reinterpret_cast< fn_005ed4ad_object * >( dynamic_cast< tMetaClientMissionPanel * >( it->second ) );
	}
	return 0;
}

// The map panel is the panel with key 0.
// FUNCTION: STARFLEETOP 0x0060a54d
tMetaClientMapPanel *fn_0060a54d_class::dc_GetMapPanel()
{
	// The casts name the find 0x0053aa7a by its claim.
	tPanelMgr *mgr = (tPanelMgr *)this;
	long key = 0;
	fn_0053aa7a_tree::iterator it = ( (fn_0053aa7a_tree *)&mgr->m_0x1f0 )->find( key );
	if (it != ( (fn_0053aa7a_tree *)&mgr->m_0x1f0 )->end()) {
		return dynamic_cast< tMetaClientMapPanel * >( *(tMetaClientPanel **)&(*it).second );
	}
	return 0;
}

#include "unsorted/fn_0060a597_owner.h"


// FUNCTION: STARFLEETOP 0x0060a597
int fn_0060a597_owner::dc_GetBriefing()	// tPanelMgr's tMetaClientBriefing at +0x22c
{
	return m_22c;
}

#include <vector>

#include "unsorted/tMetaClientChatPanelCreator.h"

// HYPOTHESIS: the owner is unknown; a vector of panels at +0x1e0 is searched for the chat panel.
class fn_0060a59e_owner
{
public:
	char	pad00[0x1e0];
	std::vector< tMetaClientPanel * >	m_1e0;
};

#include "Source/MetaClient/MetaClientPlayerList/fn_0060a59e_class.h"

// FUNCTION: STARFLEETOP 0x0060a59e
nSwitch::tAddress* fn_0060a59e_class::dc_GetChatPanel()
{
	fn_0060a59e_owner * self = (fn_0060a59e_owner *)this;
	for (std::vector< tMetaClientPanel * >::iterator it = self->m_1e0.begin(); it != self->m_1e0.end(); ++it) {
		tMetaClientChatPanel * panel = dynamic_cast< tMetaClientChatPanel * >( *it );
		if (panel) {
			return reinterpret_cast< nSwitch::tAddress * >( panel );
		}
	}
	return 0;
}







#include "unsorted/tPlayerInfoPanel.h"

#include "unsorted/fn_0060a5d6_owner.h"









// FUNCTION: STARFLEETOP 0x0060a5d6
tPlayerInfoPanel * fn_0060a5d6_owner::dc_GetPlayerInfoPanel()
{
	for (std::vector< tMetaClientPanel * >::iterator it = m_1e0.begin(); it != m_1e0.end(); ++it) {
		tPlayerInfoPanel * panel = dynamic_cast< tPlayerInfoPanel * >( *it );
		if (panel) {
			return panel;
		}
	}
	return 0;
}

#include "unsorted/fn_0060a60e_owner.h"









// FUNCTION: STARFLEETOP 0x0060a60e
int fn_0060a60e_owner::fn_0060a60e()
{
	return *m_1d4;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0060a617_owner
{
public:
	int body_0060a617();

	char	pad00[0x218];
	int	m_218;
};

inline int fn_0060a617_owner::body_0060a617()
{
	return m_218;
}

#include "unsorted/fn_00607d61_class.h"

// FUNCTION: STARFLEETOP 0x0060a617
int fn_00607d61_class::dc_GetCurrentPanelNumber()	// tPanelMgr's +0x218, the key of the panel last entered
{
	return ((fn_0060a617_owner *)this)->body_0060a617();
}

#include <map>

#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"

// The class is in unsorted/fn_0060a61e_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_0060a61e_owner.h"








// FUNCTION: STARFLEETOP 0x0060a61e
tMetaClientNewsPanel * fn_0060a61e_owner::dc_GetNewsPanel()
{
	int key = 2;
	std::map< int, tMetaClientPanel * >::iterator it = m_1f0.find( key );
	if (it != m_1f0.end()) {
		return dynamic_cast< tMetaClientNewsPanel * >( it->second );
	}
	return 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0060a66b_owner
{
public:
	char body_0060a66b();

	char	pad00[0x225];
	char	m_225;
};

inline char fn_0060a66b_owner::body_0060a66b()
{
	return m_225;
}

// FUNCTION: STARFLEETOP 0x0060a66b
char fn_00607d61_class::dc_IsExitDialogOpen()	// tPanelMgr's +0x225, set while "Exit_Meta" is open
{
	return ((fn_0060a66b_owner *)this)->body_0060a66b();
}

// Empties the four lists of view labels.
// FUNCTION: STARFLEETOP 0x0060a672
void fn_0060a54d_class::dc_ClearDropLists()
{
	tPanelMgr *mgr = (tPanelMgr *)this;
	for (int i = 0; i < 4; i++) {
		mgr->m_0x00c[i].clear();
	}
}

// Changes to the panel of the navigator's selected button.
// FUNCTION: STARFLEETOP 0x0060a690
void tPanelMgr::dc_EnterSelectedNavigatorPanel()	// the button of "MetaMainNavigatorRadio"
{
	long key = fn_004d3551( (long)g_0087b684, (long)g_0087b68c ) - 1;
	// The casts name the find 0x0053aa7a by its claim.
	fn_0053aa7a_tree::iterator it = ( (fn_0053aa7a_tree *)&m_0x1f0 )->find( key );
	if (it != ( (fn_0053aa7a_tree *)&m_0x1f0 )->end()) {
		dc_CloseSavedGamesWindow();
		if (key != m_0x218) {
			dc_LeaveNavigatorPanel();
			m_0x218 = key;
			(*(tMetaClientPanel **)&(*it).second)->dc_EnterPanel();
		}
	}
}

// Leaves the current panel.
// FUNCTION: STARFLEETOP 0x0060a6fd
void tPanelMgr::dc_LeaveNavigatorPanel()
{
	fn_0053aa7a_tree::iterator it = ( (fn_0053aa7a_tree *)&m_0x1f0 )->find( *(const long *)&m_0x218 );
	if (it != ( (fn_0053aa7a_tree *)&m_0x1f0 )->end()) {
		(*(tMetaClientPanel **)&(*it).second)->dc_LeavePanel();
	}
}

// Changes to the panel of the side bar's selected button.
// FUNCTION: STARFLEETOP 0x0060a730
void tPanelMgr::dc_EnterSelectedSideBarPanel()	// the button of "MetaSideBarRadio"
{
	long key = fn_004d3551( (long)g_0087b684, (long)g_0087b690 ) - 1;
	// The casts name the find 0x0053aa7a by its claim.
	fn_0053aa7a_tree::iterator it = ( (fn_0053aa7a_tree *)&m_0x204 )->find( key );
	if (it != ( (fn_0053aa7a_tree *)&m_0x204 )->end() && key != m_0x220) {
		dc_LeaveSideBarPanel();
		m_0x220 = key;
		(*(tMetaClientPanel **)&(*it).second)->dc_EnterPanel();
	}
}

// Leaves the current side bar panel.
// FUNCTION: STARFLEETOP 0x0060a796
void tPanelMgr::dc_LeaveSideBarPanel()
{
	fn_0053aa7a_tree::iterator it = ( (fn_0053aa7a_tree *)&m_0x204 )->find( *(const long *)&m_0x220 );
	if (it != ( (fn_0053aa7a_tree *)&m_0x204 )->end()) {
		(*(tMetaClientPanel **)&(*it).second)->dc_LeavePanel();
	}
}
