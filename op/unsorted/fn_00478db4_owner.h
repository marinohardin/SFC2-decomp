//	fn_00478db4_owner.h: the class of fn_00478db4 and the functions beside it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00478db4_owner_h
#define fn_00478db4_owner_h 1

#include <string>
#include "unsorted/fn_004d290d_object.h"

// HYPOTHESIS: the owning class is not identified; members are named by offset, and the text at
// +0x144 is a std::string (assigned through std::string::assign at 0x0040428e).
class fn_00478db4_owner
{
public:
	bool fn_00478507();
	void fn_00478a9e(int code);
	void fn_00478db4();
	std::string fn_00478def(const std::string &arg);
	std::string fn_00478e2a(const std::string &arg);
	void fn_00478ec6(const std::string &text, int seconds, bool exit);
	double fn_00478f66();
	void fn_00479149();
	void fn_00479156(const std::string &text, const std::string &name);

	char pad_000[0x0c];
	std::string m_0c;
	char pad_01c[0xd4 - 0x1c];
	fn_004d290d_object m_d4;
	bool m_138;
	char pad_139[0x13c - 0x139];
	long m_13c;
	char pad_140[0x144 - 0x140];
	std::string m_144;
	std::string m_154;
	char pad_164[0x168 - 0x164];
	double m_168;
	double m_170;
	long m_178;
	bool m_17c;
};

#endif
