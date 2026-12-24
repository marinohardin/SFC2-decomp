//	fn_0052afe4_Object.h
//
#if !defined( fn_0052afe4_Object_h )
#define fn_0052afe4_Object_h

#include <string>

// HYPOTHESIS: the class of the member at +4 is unnamed; 0x0052b011 assigns it from another one.
// Its members are the ones that function copies, and it returns the object.
class fn_0052b011_Object
{
public:
	fn_0052b011_Object& fn_0052b011(const fn_0052b011_Object& other);
	int m_00;
	int m_04;
	int m_08;
	std::string m_0c;
};

// HYPOTHESIS: the class is unnamed; the function reads as its copy assignment, which leaves the
// word at +0 alone.
class fn_0052afe4_Object
{
public:
	fn_0052afe4_Object& operator=(const fn_0052afe4_Object& other);
	int m_unknown0;
	fn_0052b011_Object m_field4;
	long m_field20;
	long m_field24;
	char m_field28;
};

#endif
