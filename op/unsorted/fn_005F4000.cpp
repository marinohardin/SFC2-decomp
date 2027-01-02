// Unit:      unsorted/fn_005F4000.cpp
// Functions: 0x005f410b to 0x005f4429, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/fn_00485d3d_value.h"
#include "unsorted/fn_005f3dfb_tree.h"
#include "unsorted/fn_00557334_map.h"
#include "Tiger/tvectormath.h"

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), as in unsorted/fn_005EA000.cpp;
// without it the build stores an unwind state the original does not.
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }

// HYPOTHESIS: the subtree erase of the tree of 0x005f3d32; the value sits after the links.
// FUNCTION: STARFLEETOP 0x005f410b
void fn_005f3dfb_tree::fn_005f410b(fn_005f3dfb_node* root)
{
	for (fn_005f3dfb_node* y = root; y != m_nil; root = y)
	{
		fn_005f410b(y->right);
		y = y->left;
		((fn_00485d3d_value*)&root->value)->~fn_00485d3d_value();
		operator delete(root);
	}
}

// The library's _Construct at 0x0059f5cb, by the element type it is claimed with.
// HYPOTHESIS: this tree's node value is another 0x14-byte type that begins with a database ID; the
// linker folded its copy with that one.
#include <utility>

struct fn_0059ed42_elem;	// unsorted/fn_0059ed42_elem.h
namespace std { void _Construct( fn_0059ed42_elem* _P, const fn_0059ed42_elem& _V ); }

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x005f4143
fn_005f3dfb_iterator fn_005f3dfb_tree::fn_005f4143(fn_005f3dfb_node* x, fn_005f3dfb_node* y, const nDatabase::tID& value)
{
	fn_005f3dfb_node* z = (fn_005f3dfb_node*)operator new(sizeof(fn_005f3dfb_node));
	z->color = 0;
	z->isnil = 0;
	z->parent = y;
	z->left = m_nil;
	z->right = m_nil;
	std::_Construct((fn_0059ed42_elem*)&z->value, (const fn_0059ed42_elem&)value);
	++m_size;
	if (y == m_head || x != m_nil || value < y->value)
	{
		y->left = z;
		if (y == m_head)
		{
			m_head->parent = z;
			m_head->right = z;
		}
		else if (y == m_head->left)
			m_head->left = z;
	}
	else
	{
		y->right = z;
		if (y == m_head->right)
			m_head->right = z;
	}
	for (x = z; x != m_head->parent && x->parent->color == 0; )
		if (x->parent == x->parent->parent->left)
		{
			y = x->parent->parent->right;
			if (y->color == 0)
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->right)
				{
					x = x->parent;
					fn_00556fd0(x);
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00558526(x->parent->parent);
			}
		}
		else
		{
			y = x->parent->parent->left;
			if (y->color == 0)
			{
				x->parent->color = 1;
				y->color = 1;
				x->parent->parent->color = 0;
				x = x->parent->parent;
			}
			else
			{
				if (x == x->parent->left)
				{
					x = x->parent;
					fn_00558526(x);
				}
				x->parent->color = 1;
				x->parent->parent->color = 0;
				fn_00556fd0(x->parent->parent);
			}
		}
	m_head->parent->color = 1;
	return fn_005f3dfb_iterator(z);
}

// HYPOTHESIS: the tree's _Lbound, as 0x005f3dba calls it.
// FUNCTION: STARFLEETOP 0x005f428d
fn_005f3dfb_node* fn_005f3dfb_tree::fn_005f428d(const nDatabase::tID& key) const
{
	fn_005f3dfb_node* x = m_head->parent;
	fn_005f3dfb_node* y = m_head;
	while (x != m_nil)
		if (x->value < key)
			x = x->right;
		else
			y = x, x = x->left;
	return (y);
}

// HYPOTHESIS: the _Ubound of the tree of 0x00557334's map.
// FUNCTION: STARFLEETOP 0x005f42c2
fn_0055741d_tree::node* fn_0055741d_tree::fn_005f42c2(const nDatabase::tID& key) const
{
	node* x = _Head->_Parent;
	node* y = _Head;
	while (x != _Nil)
		if (key < x->_Value)
			y = x, x = x->_Left;
		else
			x = x->_Right;
	return (y);
}

// HYPOTHESIS: the wrapper of 0x005f437f (a pointer at +0, a tOptex at +4), as the class of
// 0x005ea858; its Delete is called with ecx only.
struct fn_005f437f_owner;
void __fastcall fn_005f437f(fn_005f437f_owner* owner);

class tObject_005f42f8
{
public:
	~tObject_005f42f8();
	void* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x005f42f8
tObject_005f42f8::~tObject_005f42f8()
{
	fn_005f437f(reinterpret_cast<fn_005f437f_owner*>(this));
}

// HYPOTHESIS: the body of 0x005ea9a3 (Done at 0x005f4352, then the tOptex at +0), so a
// tAccessPointer instantiation; which one is not identified. Done is folded, hence the cast.
class tObject_005f4327
{
public:
	tOptex field_00;
	~tObject_005f4327();
};

// FUNCTION: STARFLEETOP 0x005f4327
tObject_005f4327::~tObject_005f4327()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the guarding wrapper holds its tOptex at +4.
// FUNCTION: STARFLEETOP 0x005f4352
void tAccessPointer_0060422e::Done()
{
	field_00.Enter();
	if (field_14 != NULL) {
		((tOptex*)((char*)field_18 + 4))->Leave();
		field_14 = NULL;
	}
	field_00.Leave();
}

// HYPOTHESIS: a pointer at +0 and a tOptex at +4, as the class of 0x005ea887; neither it nor the
// pointee is named. The pointee's cleanup is fn_005f1f3c (ecx only), so it is called by that name.
void __fastcall fn_005f1f3c(void* object);

struct fn_005f437f_owner
{
	void* m_00;
	tOptex m_04;
};

#include "Common/Callback.h"

// The SDK's template body, which Common/Callback.h leaves to the units that instantiate it.
// FUNCTION: STARFLEETOP 0x005f4378
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCallback< unsigned long >;

// FUNCTION: STARFLEETOP 0x005f437f
void __fastcall fn_005f437f(fn_005f437f_owner* owner)
{
	owner->m_04.Enter();
	void* object = owner->m_00;
	if (object != NULL) {
		fn_005f1f3c(object);
		::operator delete(object);
		owner->m_00 = NULL;
	}
	owner->m_04.Leave();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f43ee
void fn_005f43ee()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f43fa
void fn_005f43fa()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f4406
void fn_005f4406()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00c39790; its name is not known.
// FUNCTION: STARFLEETOP 0x005f4417
tMatrix g_00c39790;

#include "unsorted/tMetaClientShipPanelCreator.h"

// FUNCTION: STARFLEETOP 0x005f4429
tMetaClientShipPanelCreator::tMetaClientShipPanelCreator()
	: tMetaClientCreator( "MetaClientShipPanel" )
{
}
