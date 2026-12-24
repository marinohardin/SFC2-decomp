//	fn_0052a343_elem.h: an element of a vector of the record at unsorted/fn_00529e49_owner.h.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0052a343_elem_h
#define fn_0052a343_elem_h 1

#include <string>
#include <vector>

#include "unsorted/tChatChannel.h"
#include "unsorted/fn_0052ad9b_elem.h"

// HYPOTHESIS: the element type is not known; a stand-in of 0x2c bytes with an out-of-line destructor (0x0052ad19) stands for it.
// Its copy constructor (0x0052ac58) and assignment (0x0052ac19) copy two words, a vector at +0x08,
// a string at +0x18 and a word at +0x28.
class fn_0052a343_elem
{
public:
	fn_0052a343_elem( const fn_0052a343_elem & other );
	// HYPOTHESIS: declared throw(); the original's destructor has no unwind frame.
	~fn_0052a343_elem() throw();
	fn_0052a343_elem & operator=( const fn_0052a343_elem & other );
	bool operator<( const fn_0052a343_elem & other ) const;
	bool operator==( const fn_0052a343_elem & other ) const;

	int	m_00;
	int	m_04;
	std::vector< fn_0052ad9b_elem >	m_08;
	std::string	m_18;
	int	m_28;
};

// Defined in unsorted/fn_0052A000.cpp; declared here so that they stay calls.
template<> std::vector<fn_0052a343_elem>::~vector();
template<> std::vector<fn_0052a343_elem> & std::vector<fn_0052a343_elem>::operator=( const std::vector<fn_0052a343_elem> & _X );

#endif
