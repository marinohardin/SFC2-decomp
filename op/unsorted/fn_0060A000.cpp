// Unit:      unsorted/fn_0060A000.cpp
// Functions: 0x0060a077 to 0x0060a7c9, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>

#include "unsorted/tPanelMgr.h"

// HYPOTHESIS: a member of tPanelMgr, whose callers use it; its container at +0x1f0 is read here as
// the map of panels, and key 1 is the mission panel.
// MATCH-ONLY: tPanelMgr seen as holding the standard map.
struct fn_0060a500_view
{
	char	pad00[0x1f0];
	std::map< int, tMetaClientPanel * >	m_1f0;
};

// FUNCTION: STARFLEETOP 0x0060a500
fn_005ed4ad_object *tPanelMgr::fn_0060a500()
{
	fn_0060a500_view *self = (fn_0060a500_view *)this;
	int key = 1;
	std::map< int, tMetaClientPanel * >::iterator it = self->m_1f0.find( key );
	if (it != self->m_1f0.end()) {
		return reinterpret_cast< fn_005ed4ad_object * >( dynamic_cast< tMetaClientMissionPanel * >( it->second ) );
	}
	return 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0060a597_owner
{
public:
	int fn_0060a597();

	char	pad00[0x22c];
	int	m_22c;
};

// FUNCTION: STARFLEETOP 0x0060a597
int fn_0060a597_owner::fn_0060a597()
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
nSwitch::tAddress* fn_0060a59e_class::fn_0060a59e()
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

// HYPOTHESIS: the same owner as 0x0060a59e; the vector is searched for the player info panel.
class fn_0060a5d6_owner
{
public:
	tPlayerInfoPanel * fn_0060a5d6();

	char	pad00[0x1e0];
	std::vector< tMetaClientPanel * >	m_1e0;
};

// FUNCTION: STARFLEETOP 0x0060a5d6
tPlayerInfoPanel * fn_0060a5d6_owner::fn_0060a5d6()
{
	for (std::vector< tMetaClientPanel * >::iterator it = m_1e0.begin(); it != m_1e0.end(); ++it) {
		tPlayerInfoPanel * panel = dynamic_cast< tPlayerInfoPanel * >( *it );
		if (panel) {
			return panel;
		}
	}
	return 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0060a60e_owner
{
public:
	int fn_0060a60e();

	char	pad00[0x1d4];
	int *	m_1d4;
};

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
int fn_00607d61_class::fn_0060a617()
{
	return ((fn_0060a617_owner *)this)->body_0060a617();
}

#include <map>

#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"

// HYPOTHESIS: the owner is unknown; a map of panels at +0x1f0 is searched for key 2, the news panel.
class fn_0060a61e_owner
{
public:
	tMetaClientNewsPanel * fn_0060a61e();

	char	pad00[0x1f0];
	std::map< int, tMetaClientPanel * >	m_1f0;
};

// FUNCTION: STARFLEETOP 0x0060a61e
tMetaClientNewsPanel * fn_0060a61e_owner::fn_0060a61e()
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
char fn_00607d61_class::fn_0060a66b()
{
	return ((fn_0060a66b_owner *)this)->body_0060a66b();
}
