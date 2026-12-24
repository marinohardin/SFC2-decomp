//	fn_00466399_owner.h: the class 0x00466399 is claimed on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00466399_owner_h
#define fn_00466399_owner_h 1

#include <utility>
#include <vector>

// The library's vector::insert( iterator, size_type, const T& ), claimed in fn_00466000.cpp.
template<> void std::vector< std::pair<void *, int> >::insert( iterator _P, size_type _M, const std::pair<void *, int>& _X );

// HYPOTHESIS: the object is a std::vector of pairs (tState_GameBrowser +0xc4), and 0x00466399
// its push_back.
class fn_00466399_owner
{
public:
	int fn_00466399(int a1);
	// MATCH-ONLY: inline, so that the call in 0x00466399 names the library's insert (0x004663aa).
	// The member pointer keeps 0x00466399's int result; the reference keeps its push from memory.
	int fn_004663aa(const int& position, int count, int value)
	{
		typedef std::vector< std::pair<void *, int> > tPairs;
		typedef void (tPairs::*tInsert)(tPairs::iterator, tPairs::size_type, const tPairs::value_type&);
		typedef int (fn_00466399_owner::*tCall)(int, int, int);
		return (this->*reinterpret_cast<tCall>((tInsert)&tPairs::insert))(position, count, value);
	}

	char	pad00[0x8];
	int	m_8;
};

#endif	// fn_00466399_owner_h
