// Unit:      unsorted/fn_0072A000.cpp
// Functions: 0x0072a330 to 0x0072ae00, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/nSwitch__tUniqueName.h"

#include <map>

class fn_00727a40_owner;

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

#include "unsorted/fn_0072b7c0_tree.h"

// The tree of the directory's map of names, whose single-element erase is 0x0072b7c0.
class fn_0072a580_tree : public fn_0072b7c0_tree
{
public:
	void fn_0072a580();

private:
	// MATCH-ONLY: the library's _Erase and range erase, which the original expanded here; the
	// calls go to the copies by the names they are claimed with.
	void eraseNodes( _Nodeptr _X )
	{
		for( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_0072bba0_Tree*)this )->fn_0072bba0( (fn_0072bba0_Node*)_Right( _Y ) );
			_Y = _Left( _Y );
			_Value( _X ).fn_0072a340();
			_Freenode( _X );
		}
	}
	iterator eraseRange( iterator _F, iterator _L )
	{
		if( size() == 0 || _F != begin() || _L != end() )
		{
			while( _F != _L )
				( (fn_0072b7c0_owner*)this )->fn_0072b7c0( _F++ );
			return _F;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
};

// The library's clear().
// FUNCTION: STARFLEETOP 0x0072a580
void fn_0072a580_tree::fn_0072a580()
{
	eraseRange( begin(), end() );
}

#include "unsorted/fn_0072a7e0_vector.h"
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: declared only, so that it is called (0x00729470), not expanded. The symbol table names
// the smart pointers' shared destructor for tLanguageTag, as in fn_0071E990.cpp.
template<> tSmartPtr<tLanguageTag>::~tSmartPtr();
typedef tSmartPtr<tLanguageTag> fn_00729470_ptr;

// The pair of the directory's map of names (Switch/ObjectDirectory.cpp).
// MATCH-ONLY: the constructor is written as an inline specialization so that the claim has a
// definition in this unit; the explicit instantiation makes the unit emit it.
// FUNCTION: STARFLEETOP 0x0072a620
template<>
inline std::pair< const nSwitch::tUniqueName, fn_00727a40_owner* >::pair( const nSwitch::tUniqueName& _V1, fn_00727a40_owner* const& _V2 ) :
	first( _V1 ), second( _V2 )
{
}

template struct std::pair< const nSwitch::tUniqueName, fn_00727a40_owner* >;

// The library's name for this address, _Destroy of the vector of tSmartPtr<tLanguageTag>, is that of
// 0x007212e0, whose elements have another destructor (0x005d8703 against 0x00729470).
// FUNCTION: STARFLEETOP 0x0072a7e0
void fn_0072a7e0_vector::_Destroy( tSmartPtr<nSwitch::tPacket>* _F, tSmartPtr<nSwitch::tPacket>* _L )
{
	for( ; _F != _L; ++_F )
		( (fn_00729470_ptr*)_F )->~fn_00729470_ptr();
}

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

typedef std::map< nSwitch::tUniqueName, fn_00727a40_owner* > fn_0072aaf0_map;

// The library's _Init of the directory's map of names.
// MATCH-ONLY: written as an inline specialization so that the claim has a definition in this unit,
// and taking its address makes the unit emit it.
// FUNCTION: STARFLEETOP 0x0072aaf0
template<> inline void fn_0072aaf0_map::_Imp::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

struct fn_0072aaf0_emit : public fn_0072aaf0_map::_Imp
{
	static void* fn_0072aaf0_address()
	{
		static void (fn_0072aaf0_map::_Imp::*address)() = &fn_0072aaf0_emit::_Init;
		return &address;
	}
};

void* fn_0072aaf0_use()
{
	return fn_0072aaf0_emit::fn_0072aaf0_address();
}
