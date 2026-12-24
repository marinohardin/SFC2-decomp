//	fn_0052afe4_Object.h
//
#if !defined( fn_0052afe4_Object_h )
#define fn_0052afe4_Object_h

// HYPOTHESIS: the class of the member at +4 is unnamed; 0x0052b011 assigns it from another one.
// Its return type is unknown, and its size is the distance to the next word copied.
class fn_0052b011_Object
{
public:
	void fn_0052b011(const fn_0052b011_Object& other);
	char m_unknown0[0x1c];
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
