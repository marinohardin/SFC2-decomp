//	fn_0055d86e_elem.h: shared by the units of 0x0055d344 and 0x005fa55e.
#pragma once

// HYPOTHESIS: the element of the vectors below; 0x2c bytes, with a virtual destructor, assigned by
// 0x0055d656 and copy-constructed by 0x0055d609. Its name is not known.
struct fn_0055d86e_elem
{
	virtual ~fn_0055d86e_elem();
	void fn_0055d656(const fn_0055d86e_elem&);
	// MATCH-ONLY: the library's copy assigns through this.
	fn_0055d86e_elem& operator=(const fn_0055d86e_elem& other)
	{
		fn_0055d656(other);
		return *this;
	}
	char pad04[0x28];
};
