//	fn_0052a343_elem.h: an element of a vector of the record at unsorted/fn_00529e49_owner.h.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0052a343_elem_h
#define fn_0052a343_elem_h 1

#include <string>
#include <vector>

#include "unsorted/tChatChannel.h"

// HYPOTHESIS: the element type is not known; a stand-in of 0x2c bytes with an out-of-line destructor (0x0052ad19) stands for it.
// Its destructor destroys a string at +0x18 and, through 0x005bd3db (which steps by 0x2c, as
// tChatChannel's vector does), a vector at +0x08; the other bytes are not known.
class fn_0052a343_elem
{
public:
	fn_0052a343_elem( const fn_0052a343_elem & other );
	// HYPOTHESIS: declared throw(); the original's destructor has no unwind frame.
	~fn_0052a343_elem() throw();
	fn_0052a343_elem & operator=( const fn_0052a343_elem & other );
	bool operator<( const fn_0052a343_elem & other ) const;
	bool operator==( const fn_0052a343_elem & other ) const;

	char	pad00[0x8];
	std::vector< tChatChannel >	m_08;
	std::string	m_18;
	char	pad28[0x2c - 0x28];
};

// Defined in unsorted/fn_0052A000.cpp; declared here so that they stay calls.
template<> std::vector<fn_0052a343_elem>::~vector();
template<> std::vector<fn_0052a343_elem> & std::vector<fn_0052a343_elem>::operator=( const std::vector<fn_0052a343_elem> & _X );

#endif
