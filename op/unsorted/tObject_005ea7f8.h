//	tObject_005ea7f8.h: a single access wrapper; its functions are in unsorted/fn_005EA000.cpp.

#ifndef tObject_005ea7f8_h
#define tObject_005ea7f8_h 1

#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/tMetaMapControl.h"

typedef std::vector<tMetaMapNormalHex> tObject_005e45a0;

class tObject_005ea7f8 {
public:
	~tObject_005ea7f8();
	void fn_005ea827();

	tObject_005e45a0 *m_00;
	mutable tOptex m_04;
};

#endif
