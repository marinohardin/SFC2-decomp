//	tGroupCell.h: name from the exe's RTTI, vftable 0x007b7d0c.

#ifndef tGroupCell_h
#define tGroupCell_h 1

#include "Tiger/tStream.h"

// Two slots, neither a destructor, so none is declared. The table's row for 0x0067ca90 is not a
// constructor: it is a plain function that copies one element to another's place, and it copies
// the four members and stores this vftable, as the implicit copy constructor does.
class tGroupCell
{
public:
	virtual tStream& vfunction1( tStream& stream );	// 0x0067b0f0: writes the four members
	virtual tStream& vfunction2( tStream& stream );	// 0x0067b1e0: reads them

protected:
	// HYPOTHESIS: the types; both slots swap the bytes of each as a dword.
	unsigned long field_04;
	unsigned long field_08;
	unsigned long field_0c;
	unsigned long field_10;
};

// 0x14, as the elements 0x0067c740 copies.
typedef char tGroupCell_size_is_0x14[ sizeof( tGroupCell ) == 0x14 ? 1 : -1 ];

#endif	// tGroupCell_h
