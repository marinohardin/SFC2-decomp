//	tTextEdit.h: name from the RTTI; original file unknown.

#ifndef tTextEdit_h
#define tTextEdit_h 1

#include "unsorted/tControl.h"

// HYPOTHESIS: only what the deleting destructor needs; the rest of the class is not declared.
class tTextEdit : public tControl
{
public:
	virtual ~tTextEdit();
	void *scalar_deleting_destructor( unsigned char flags );
};

#endif	// tTextEdit_h
