//	fn_0046de28_object.h: shared by tState_MetaLogon.cpp and fn_006D7000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046de28_object_h
#define fn_0046de28_object_h 1

#include <string>

class fn_0046de63_Object;

// HYPOTHESIS: an object holding a std::string at +0x00 and a counted pointer at +0x10, the
// shape of 0x005d913f's object, then a flag; its name is not known. 0x006d7fa0 constructs it.
class fn_0046de28_object
{
public:
	fn_0046de28_object();
	~fn_0046de28_object();
	void fn_006d7fd0( const std::string& name );

	std::string m00;
	fn_0046de63_Object* m10;
	char m14;
};

#endif	// fn_0046de28_object_h
