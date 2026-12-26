//	fn_005ef78c_elem.h: the element of the vector 0x005ef78c destroys.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ef78c_elem_h
#define fn_005ef78c_elem_h 1

#include <vector>

// HYPOTHESIS: the element type is not known; a stand-in of 0x3c bytes with a virtual destructor.
class fn_005ef78c_elem
{
public:
	virtual ~fn_005ef78c_elem();
	bool operator<( const fn_005ef78c_elem & other ) const;
	bool operator==( const fn_005ef78c_elem & other ) const;

	char	pad04[0x3c - 0x4];
};

// The copy unsorted/fn_005EF000.cpp defines (0x005ef78c).
template<> std::vector<fn_005ef78c_elem>::~vector();

#endif	// fn_005ef78c_elem_h
