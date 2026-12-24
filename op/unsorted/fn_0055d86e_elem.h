//	fn_0055d86e_elem.h: shared by the units of 0x0055d344 and 0x005fa55e.
#pragma once

#include <string>
#include <vector>

// HYPOTHESIS: the element of the vectors below; 0x2c bytes, with a virtual destructor, assigned by
// 0x0055d656 and copy-constructed by 0x0055d609. Its name is not known.
struct fn_0055d86e_elem
{
	virtual ~fn_0055d86e_elem();
	fn_0055d86e_elem& fn_0055d656(const fn_0055d86e_elem&);
	// MATCH-ONLY: the library's copy assigns through this.
	fn_0055d86e_elem& operator=(const fn_0055d86e_elem& other)
	{
		fn_0055d656(other);
		return *this;
	}
	// HYPOTHESIS: a tChatChannel's members: the data store base's two, then two strings.
	unsigned int m_04;
	unsigned char m_08;
	std::string m_0c;
	std::string m_1c;
};

// HYPOTHESIS: the channel's copy construction 0x0055d609, declared on that stand-in element.
void fn_0055d609(fn_0055d86e_elem*, const fn_0055d86e_elem&);

namespace std
{
template<> inline void _Construct( fn_0055d86e_elem* _P, const fn_0055d86e_elem& _V )
{
	fn_0055d609( _P, _V );
}
}
