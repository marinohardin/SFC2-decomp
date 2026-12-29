//	fn_005d6b1f_object.h: the owning pointer whose destructor is 0x005d6b1f; class and file unknown.

#ifndef fn_005d6b1f_object_h
#define fn_005d6b1f_object_h 1

#include "Common/Thread/Thread.h"
#include "unsorted/WONAPI__WONStatus.h"

class fn_005d6b1f_object
{
public:
	~fn_005d6b1f_object();

	char m_flag;
	tInterlockedType< WONAPI::WONStatus >* m_value;
};

#endif	// fn_005d6b1f_object_h
