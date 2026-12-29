//	fn_0040c28c_object.h: the class the symbol of 0x0040c28c names (original file unknown).

#ifndef fn_0040c28c_object_h
#define fn_0040c28c_object_h 1

#ifdef fn_0040c28c_object_HOLDS_APP
#include "unsorted/tMyApp.h"
#endif

class fn_0040c28c_object
{
public:
	int fn_006fe8a0(int);
	int fn_0069aa00(int);
	int fn_0069a940();
	int fn_0069a970();
#ifdef fn_0040c28c_object_HOLDS_APP
	// MATCH-ONLY: the global at 0x00898c28 is a tMyApp, but other units name it by this class;
	// with tMyApp as the only member, its implicit constructor is the jump to tMyApp's.
	tMyApp m_app;
#endif
};

#endif	// fn_0040c28c_object_h
