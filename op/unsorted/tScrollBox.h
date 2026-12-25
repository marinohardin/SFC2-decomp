//	tScrollBox.h: name from the RTTI; original file unknown.

#ifndef tScrollBox_h
#define tScrollBox_h 1

// HYPOTHESIS: only the members the deleting destructor needs.
class tScrollBox
{
public:
	virtual ~tScrollBox();
	tScrollBox *scalar_deleting_destructor( unsigned char flags );
};

#endif	// tScrollBox_h
