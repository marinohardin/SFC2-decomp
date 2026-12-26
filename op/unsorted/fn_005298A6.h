//	fn_005298A6.h: two small classes the exe does not name, built by the constructors in
//	unsorted/fn_005298A6.cpp. tMapObject holds one of each, at +0x04 and +0x20, and its
//	constructor calls both constructors.

#ifndef fn_005298A6_h
#define fn_005298A6_h 1

#include <xstring>

// HYPOTHESIS: the 8-byte class 0x005298a6 builds; it clears both words. The names are not known.
class fn_005298a6_Object
{
public:
	// MATCH-ONLY: nothrow for tMapObject.cpp only (0x00529952 has no unwind frame; other units
	// that build this class keep theirs).
#ifdef FN_005298A6_NOTHROW
	__declspec(nothrow)
#endif
	fn_005298a6_Object();
	int m_field0;
	int m_field4;
};

// HYPOTHESIS: the class of the object this constructor builds is unnamed; only the two words it
// sets and the string at +0xc are known.
class fn_005298b0_Object
{
public:
	fn_005298b0_Object();
	fn_005298b0_Object(int field0, int field4, int field8, std::basic_string<char, std::char_traits<char>, std::allocator<char> > fieldC);
	bool fn_00529937(const fn_005298b0_Object& other) const;
	int m_field0;
	int m_field4;
	// HYPOTHESIS: a word the constructor leaves unset.
	int m_field8;
	std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_fieldC;
};

#endif	// fn_005298A6_h
