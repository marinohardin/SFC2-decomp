//	fn_004d27fa_owner.h: the object 0x004d27fa adds a text to.
// Evidence:  fn_004D2000.cpp's functions (original name and file unknown)

#ifndef fn_004d27fa_owner_h
#define fn_004d27fa_owner_h 1

#include "unsorted/fn_004d2420_holder.h"
#include "unsorted/fn_004d2b75_map.h"

class fn_004d27fa_owner
{
public:
	void fn_004d27fa(const char* text);
	fn_004d2420_holder* fn_004d288f(const char* text);
	char m_0x00[0x28];
	fn_004d2b75_map m_0x28;
	char m_0x30[0x24];
	fn_004d2420_holder m_0x54;
};

#endif // fn_004d27fa_owner_h
