// Unit:      unsorted/fn_005E9000.cpp
// Functions: 0x005e9002 to 0x005e9f16, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005e907e_owner
{
public:
	int body_005e907e(int a1);
	int fn_005e9f16(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

inline int fn_005e907e_owner::body_005e907e(int a1)
{
	return fn_005e9f16(m_8, 1, a1);
}

#include "unsorted/tMetaClientMapPanel.h"

// FUNCTION: STARFLEETOP 0x005e907e
void fn_005e907e_object::fn_005e907e( long arg )
{
	((fn_005e907e_owner *)this)->body_005e907e(arg);
}

// HYPOTHESIS: a queue like those of unsorted/fn_005F745F.cpp: the destructor pops while the
// count at +0x10 is not zero (0x005e9b49), then frees the block map (0x005d97c1, a body the
// queues share).
class fn_005e95b8_object
{
public:
	~fn_005e95b8_object();
	void fn_005e9b49();
	void fn_005d97c1();

	char	m_00[0x10];
	unsigned int	m_10;
};

// FUNCTION: STARFLEETOP 0x005e95b8
fn_005e95b8_object::~fn_005e95b8_object()
{
	while (m_10 != 0)
		fn_005e9b49();
	fn_005d97c1();
}

// The game's out-of-line copy of the library's std::map insert, for a map of two 4-byte types; it
// calls the tree's insert (0x0057f946).
// HYPOTHESIS: key is int and value long, as for 0x005bbf50.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005e9402
template<> std::map<int, long>::_Pairib std::map<int, long>::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = _Tr.insert( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// MATCH-ONLY: the caller of 0x005e9402 is not written yet; VC6 emits the specialization only
// once the class is instantiated, as in unsorted/fn_005BB000.cpp.
template class std::map<int, long>;
