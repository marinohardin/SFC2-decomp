// Unit:      unsorted/fn_00436945.cpp
// Functions: 0x00436945 to 0x00436a66, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <set>

class tNotifiee;

template<> void std::_Tree<tNotifiee *, tNotifiee *, std::set<tNotifiee *>::_Kfn, std::less<tNotifiee *>, std::allocator<tNotifiee *> >::_Init();

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004369e7_owner
{
public:
	void fn_004369e7();

	char	pad00[0xc0];
	int	m_c0;
};

// FUNCTION: STARFLEETOP 0x004369e7
void fn_004369e7_owner::fn_004369e7()
{
	m_c0 = 0;
}

// The library's tree _Init (<xtree>) for tNotifier's set of tNotifiee pointers.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00436a66
template<> void std::_Tree<tNotifiee *, tNotifiee *, std::set<tNotifiee *>::_Kfn, std::less<tNotifiee *>, std::allocator<tNotifiee *> >::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// MATCH-ONLY: never called; the set's constructor makes VC6 emit the specialization above.
void fn_00436a66_user()
{
	std::set<tNotifiee *> notifiees;
}
