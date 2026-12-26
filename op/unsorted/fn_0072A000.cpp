// Unit:      unsorted/fn_0072A000.cpp
// Functions: 0x0072a330 to 0x0072ae00, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0072a380 is not defined in a unit yet.
void fn_0072a380();

// FUNCTION: STARFLEETOP 0x0072a370
void fn_0072a370()
{
	atexit(fn_0072a380);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fde0; its name is not known.
// FUNCTION: STARFLEETOP 0x0072a3b0
// FUNCTION: STARFLEETOP 0x0072a3a0
fn_0074d8ad_Object g_00c7fde0;

#include "unsorted/fn_0072aa40_tree.h"



















































#include "unsorted/fn_0072a3d0_tree.h"


































// The tree's destructor.
// FUNCTION: STARFLEETOP 0x0072a3d0
void fn_0072a3d0_tree::fn_0072a3d0()
{
	eraseRange( iterator( m_head->left ), iterator( m_head ) );
	operator delete( m_head );
	m_head = 0;
	m_size = 0;
	operator delete( m_nil );
	m_nil = 0;
}

#include <vector>
#include "unsorted/nSwitch__tPacket.h"

// MATCH-ONLY: declared only, so that it is called (0x00729470), not expanded. The symbol table names
// the smart pointers' shared destructor for tLanguageTag, as in fn_0071E990.cpp.
#include "unsorted/tLanguageTag.h"
template<> tSmartPtr<tLanguageTag>::~tSmartPtr();
typedef tSmartPtr<tLanguageTag> fn_00729470_ptr;

// The packets' vector's _Destroy: nSwitch::tObjectDirectory's slot 31 (0x007296c0) calls it to erase
// from the vector whose elements it hands to slot 17, which takes a tPacket. The library name of
// this address, the same vector of tSmartPtr<tLanguageTag>, is that of 0x007212e0, whose elements
// have another destructor (0x005d8703 against 0x00729470).
// FUNCTION: STARFLEETOP 0x0072a7e0
template<> void std::vector< tSmartPtr<nSwitch::tPacket> >::_Destroy( tSmartPtr<nSwitch::tPacket>* _F, tSmartPtr<nSwitch::tPacket>* _L )
{
	for( ; _F != _L; ++_F )
		( (fn_00729470_ptr*)_F )->~fn_00729470_ptr();
}

// MATCH-ONLY: never called; a use, so that the specialization above is emitted.
class fn_0072a7e0_use : public std::vector< tSmartPtr<nSwitch::tPacket> >
{
	static void ( std::vector< tSmartPtr<nSwitch::tPacket> >::*use )( tSmartPtr<nSwitch::tPacket>*, tSmartPtr<nSwitch::tPacket>* );
};
void ( std::vector< tSmartPtr<nSwitch::tPacket> >::*fn_0072a7e0_use::use )( tSmartPtr<nSwitch::tPacket>*, tSmartPtr<nSwitch::tPacket>* ) = &fn_0072a7e0_use::_Destroy;

// FUNCTION: STARFLEETOP 0x0072aa40
fn_0072aa40_tree::iterator fn_0072aa40_tree::fn_0072aa40( iterator first, iterator last )
{
	if( m_size == 0 || first.m_node != m_head->left || last.m_node != m_head )
	{
		while( first != last )
			fn_0072b0b0( first++ );
		return first;
	}
	else
	{
		fn_0072b510( m_head->parent );
		m_head->parent = m_nil;
		m_size = 0;
		m_head->left = m_head;
		m_head->right = m_head;
		return iterator( m_head->left );
	}
}
