//	fn_0060d7c1_Object.h: the elements of the vector at 0x00c3abe8.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0060d7c1_Object_h
#define fn_0060d7c1_Object_h 1

#include <xstring>

// HYPOTHESIS: the elements of the vector at 0x00c3abe8; the class's name is unknown. Only the
// destructor (called through 0x0060d7c1) and the members these functions read are declared.
class fn_0060d7c1_Object
{
public:
	~fn_0060d7c1_Object();

	char unknown_00[4];
	std::string m_04;
	std::string m_14;	// 0x0060e173 and 0x0060e219 look an entry up by it
	char unknown_24[0x44 - 0x24];
	int m_44;
	unsigned int m_48;
	char unknown_4c[0x7c - 0x4c];
	int m_7c;
	char unknown_80[0x138 - 0x80];
	short m_138;	// HYPOTHESIS: the number 0x0060e0cf looks an entry up by
	char unknown_13a[0x13c - 0x13a];
	int m_13c;		// 0x0060e135 clears it in every entry
};

#endif	// fn_0060d7c1_Object_h
