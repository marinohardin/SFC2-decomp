//	fn_0045c8e3_vector.h: the vector whose assignment is 0x0045c8e3, and its element.
// Evidence:  calls (original names unknown); tMatchedMission's assignment (0x0045bd12) copies its
//            list of teams through it

#ifndef fn_0045c8e3_vector_h
#define fn_0045c8e3_vector_h 1

#include <string>
#include <vector>

#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: the element of the vector below; 0x58 bytes with a virtual destructor, assigned by
// 0x0045cf8a. It is copy-constructed by std::_Construct for tPlayingTeamInfo.
struct fn_0045c8e3_elem
{
	virtual ~fn_0045c8e3_elem();

	// HYPOTHESIS: the members by the widths of the copies; +0x2c is not copied.
	int		m_04;
	char	m_08;
	std::string	m_0c;
	int		m_1c;
	int		m_20;
	int		m_24;
	int		m_28;
	int		m_2c;
	int		m_30;
	char	m_34;
	int		m_38;
	std::vector<tShip>	m_3c;
	int		m_4c;
	int		m_50;
	char	m_54;
};

namespace std
{
void _Construct( tPlayingTeamInfo *_P, const tPlayingTeamInfo& _V );
}

// HYPOTHESIS: an STL vector (an allocator byte, then first, last and end) with the library's
// helpers inline; the member is its operator=.
struct fn_0045c8e3_vector
{
	char m00;
	fn_0045c8e3_elem *_First;
	fn_0045c8e3_elem *_Last;
	fn_0045c8e3_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	unsigned int capacity() const
		{return (_First == 0 ? 0 : _End - _First); }
	const fn_0045c8e3_elem *begin() const
		{return (_First); }
	const fn_0045c8e3_elem *end() const
		{return (_Last); }
	static fn_0045c8e3_elem *copy(const fn_0045c8e3_elem *_F, const fn_0045c8e3_elem *_L,
		fn_0045c8e3_elem *_X)
		{for (; _F != _L; ++_X, ++_F)
			*(tPlayingTeamInfo*)_X = *(const tPlayingTeamInfo*)_F;
		return (_X); }
	void _Destroy(fn_0045c8e3_elem *_F, fn_0045c8e3_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_0045c8e3_elem(); }
	fn_0045c8e3_elem *_Ucopy(const fn_0045c8e3_elem *_F, const fn_0045c8e3_elem *_L,
		fn_0045c8e3_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			std::_Construct((tPlayingTeamInfo*)_P, *(const tPlayingTeamInfo*)_F);
		return (_P); }
	fn_0045c8e3_elem *_Allocate(int _N, fn_0045c8e3_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_0045c8e3_elem *)operator new((unsigned int)_N * sizeof (fn_0045c8e3_elem))); }
	fn_0045c8e3_elem *allocate(unsigned int _N, const void *)
		{return (_Allocate((int)_N, (fn_0045c8e3_elem *)0)); }

	fn_0045c8e3_vector &fn_0045c8e3(const fn_0045c8e3_vector &_X);
};

#endif	// fn_0045c8e3_vector_h
