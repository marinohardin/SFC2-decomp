//	tNavigatorBox.h: name from the RTTI; original file unknown.

#ifndef tNavigatorBox_h
#define tNavigatorBox_h 1

// HYPOTHESIS: only the members the deleting destructor needs.
class tNavigatorBox
{
public:
	virtual ~tNavigatorBox();
	tNavigatorBox *scalar_deleting_destructor( unsigned char flags );
};

#endif	// tNavigatorBox_h
