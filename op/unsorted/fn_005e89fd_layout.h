//	fn_005e89fd_layout.h: the cell layout of the map view.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005e89fd_layout_h
#define fn_005e89fd_layout_h 1

class tHexPoint;

// HYPOTHESIS: the object at +0x120 of the panel (the cell layout of the map view); its class is
// not recovered, only the getters this function calls are placed.
class fn_005e89fd_layout
{
public:
	int fn_005e8efa();
	int fn_005e8efe();
	int fn_005e8f02( const tHexPoint& position );
	int fn_005e8f25();
	int fn_005e8f29();
};

#endif	// fn_005e89fd_layout_h
