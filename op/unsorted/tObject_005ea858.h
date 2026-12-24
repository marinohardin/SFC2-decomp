//	tObject_005ea858.h: a single access wrapper; its functions are in unsorted/fn_005EA000.cpp.

#ifndef tObject_005ea858_h
#define tObject_005ea858_h 1

#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/tMetaMapControl.h"

typedef std::vector<tMetaMapNormalIcon> tObject_005e45d3;

class tObject_005ea858 {
public:
	~tObject_005ea858();
	void fn_005ea887();

	tObject_005e45d3 *m_00;
	mutable tOptex m_04;
};

#endif
