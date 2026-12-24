//	fn_005e89fd_panel.h: the map panel, as 0x005e89fd is claimed on it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005e89fd_panel_h
#define fn_005e89fd_panel_h 1

#include "unsorted/tMetaClientMapPanel.h"

class fn_005e89fd_panel : public tMetaClientMapPanel
{
public:
	tPoint fn_005e89fd( const tHexPoint& position );
};

#endif	// fn_005e89fd_panel_h
