//	fn_0059a3cf_elem.h
//
//	The value 0x0059a3a2 constructs in place. Its functions are in unsorted/fn_0059A000.cpp.
//
#if !defined( fn_0059a3cf_elem_h )
#define fn_0059a3cf_elem_h

#include "Common/SmartPtr.h"
#include "unsorted/fn_00599c87_tree.h"

// HYPOTHESIS: a reference counted object with 0x0c bytes of another base before tRefCount.
struct fn_0059a3cf_base
{
	virtual ~fn_0059a3cf_base();

	char	m_04[0x08];
};

class fn_0059a3cf_refobject : public fn_0059a3cf_base, public tRefCount
{
};

// The member at +0x04 is the tree's entry: 0x00599b5d copies it here and in the tree's 0x00599a04.
struct fn_0059a3cf_elem
{
	fn_0059a3cf_elem(const fn_0059a3cf_elem&);

	tConstSmartPtr<fn_0059a3cf_refobject>	m_00;
	fn_0059918c_entry	m_04;
};

void fn_0059a3a2(fn_0059a3cf_elem* _P, const fn_0059a3cf_elem& _V);

#endif
