// Unit:      unsorted/fn_0045C288.cpp
// Functions: 0x0045c288 to 0x0045cf8a, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the message's inline destructor, which 0x0045c2be has expanded.

#define CREATE_SHIP_INLINE_DTOR
#include <string>
#include <vector>
#include <string.h>
#include "Tiger/tstring.h"
#include "unsorted/tShip.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"
#include "Tiger/tgStrMgr.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00424d28_class.h"
#include "unsorted/fn_0053434b_object.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: the class is not known; its destructor destroys the two strings.
class fn_0045c288_owner
{
public:
	~fn_0045c288_owner();

	char	pad00[0x8];
	tString	field_08;
	char	pad30[0x34 - 0x8 - sizeof(tString)];
	tString	field_34;
};

// FUNCTION: STARFLEETOP 0x0045c288
fn_0045c288_owner::~fn_0045c288_owner()
{
	// The body is empty in the original: the compiler destroys the two members.
}

extern fn_0040a621_List g_008949a0;
// HYPOTHESIS: the global string manager.
extern tStrMgrCore g_008f5118;

// HYPOTHESIS: the class is not known; 0x0045c2be only hands its this on to 0x0045c65f, which
// takes a number and a position and returns the position to use.
class fn_0045c2be_owner
{
public:
	void fn_0045c2be(const fn_0053434b_object *aShip);
	tPoint3 fn_0045c65f(int a1, tPoint3 aPosition);
};

// Sends the message that creates a ship from its description: where it stands and faces, whose it
// is, its name and its specs.
// FUNCTION: STARFLEETOP 0x0045c2be
void fn_0045c2be_owner::fn_0045c2be(const fn_0053434b_object *aShip)
{
	if (!gNetControl.fn_004317c3())
		return;

	tShipSpecs specs;
	bool known = g_008949a0.fn_0040a621(aShip->field_00, &specs);
	if (!known)
		return;

	tPoint3 position;
	tPoint3 facing;
	if (aShip->fn_0053434b() < 0x14)
	{
		bool found;
		position = g_0090b734->fn_0060f295(aShip->fn_0053434b(), &found);
		facing = g_0090b734->fn_0060f257(aShip->fn_0053434b(), &found);
		if (!found)
			facing = position;
	}
	else
	{
		tMapPoint square;
		square = g_0090b734->fn_0060e904(aShip->field_10, aShip->field_14);
		position = g_0090b734->fn_0060f2d9(square);
		square.x = (short)aShip->field_18;
		square.y = (short)aShip->field_1c;
		facing = g_0090b734->fn_0060f2d9(square);
	}

	tNetMsg_kCreateShipFromSpec msg;
	msg.field_0x4 = position;
	msg.field_0x10 = facing;
	msg.field_0x1c = 0;
	msg.field_0x40 = 1;
	msg.field_0x44 = aShip->field_20;
	msg.field_0x48 = aShip->field_24;
	msg.field_0x274 = aShip->field_34;
	msg.field_0x278 = aShip->field_3c;
	msg.field_0x27c = aShip->field_40;

	bool local = false;
	if (!aShip->field_38 || gObject_0092deb4->vfunction33() == msg.field_0x44)
		local = true;
	msg.field_0x20 = -1;

	tString name;
	if (aShip->field_38)
	{
		name = aShip->field_04;
		msg.field_0x41 = 1;
	}
	else
	{
		msg.field_0x41 = 0;
		if (aShip->field_04)
			name = aShip->field_04;
		else
			name = *reinterpret_cast<fn_00424d28_class&>(g_008f5118).fn_00424d46(specs.m_14);
	}
	name.mEndStrAt(0x1f);
	strncpy(msg.field_0x74, name.mCharStr(0), 0x20);
	msg.field_0x4c = gObject_0090b730.fn_0060c982(msg.field_0x74);
	specs.fn_00408ff5(&msg.field_0x24, 2);

	int player;
	if (local)
		player = gNetControl.fn_004324ab();
	else
	{
		c_0043127f_node *node = gNetControl.fn_00431523(msg.field_0x44);
		if (!node)
			return;
		player = node->field_68;
	}
	msg.field_0x4 = fn_0045c65f(aShip->field_3c, msg.field_0x4);
	gNetControl.mQueueMsg(&msg, 0xd, player, -1, -1.0);
}

// Moves a position 25 units off, to the side or corner that bits 4 to 7 of the number give.
// FUNCTION: STARFLEETOP 0x0045c65f
tPoint3 fn_0045c2be_owner::fn_0045c65f(int a1, tPoint3 aPosition)
{
	tPoint3 offset;
	switch (a1 & 0xf0)
	{
	case 0x10:
		offset.mSet(0.0f, -25.0f, 0.0f);
		break;
	case 0x20:
		offset.mSet(0.0f, 25.0f, 0.0f);
		break;
	case 0x70:
		offset.mSet(25.0f, -25.0f, 0.0f);
		break;
	case 0x80:
		// The original's own values: the same as for 0x40.
		offset.mSet(-25.0f, 25.0f, 0.0f);
		break;
	case 0x30:
		offset.mSet(-25.0f, -25.0f, 0.0f);
		break;
	case 0x40:
		offset.mSet(-25.0f, 25.0f, 0.0f);
		break;
	case 0x50:
		offset.mSet(-25.0f, 0.0f, 0.0f);
		break;
	case 0x60:
		offset.mSet(25.0f, 0.0f, 0.0f);
		break;
	default:
		offset.mSet(0.0f, 0.0f, 0.0f);
		break;
	}
	tPoint3 position(aPosition.x + offset.x, aPosition.y + offset.y, aPosition.z + offset.z);
	return position;
}

// HYPOTHESIS: a byte-sized flag; only the read is known.
extern char g_0090bf20;

// FUNCTION: STARFLEETOP 0x0045c701
char fn_0045c701()
{
	return g_0090bf20;
}

#include "unsorted/tPoliticalTensionMatrix.h"

// MATCH-ONLY: declared here so that the library's _Construct stays a call (0x00427a53).
namespace std
{
void _Construct( tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension *_P, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& _V );
}

// MATCH-ONLY: the library's vector assignment for the tensions, written out as the instance's
// explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x0045c707
template<>
std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::operator=( const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; it makes the compiler emit the assignment above out of line.
void fn_0045c707_use( std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& a, const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& b )
{
	a = b;
}

#include "unsorted/fn_0045cbfa_list.h"

































#include "unsorted/fn_0045cf63_owner.h"













// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0045cb75_owner
{
public:
	int fn_0045cb75(int a1);
	int fn_0045cca4(tNetMsg_kCreateShipFromSpec* _P, unsigned int _M, int a3);

	char	pad00[0x8];
	tNetMsg_kCreateShipFromSpec*	m_8;
};

#include "unsorted/fn_0045c8e3_vector.h"
// The classes that stood here are in that header; the blank lines keep this unit's
// line numbers.


































































// FUNCTION: STARFLEETOP 0x0045c8e3
fn_0045c8e3_vector &fn_0045c8e3_vector::fn_0045c8e3(const fn_0045c8e3_vector &_X)
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		fn_0045c8e3_elem *_S = copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const fn_0045c8e3_elem *_S = _X.begin() + size();
		copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		operator delete( _First );
		_First = allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

#include "unsorted/tObject_00479331.h"

#include "unsorted/fn_0045cade_object.h"






#include "unsorted/fn_0045cabb_map.h"
#include "unsorted/fn_0042511e_tree.h"

// MATCH-ONLY: the tree's set-up is claimed as fn_0042511e_tree's (0x0042511e); inline, so the
// constructor below calls that body and this unit emits no _Init of its own.
template<> inline void std::map<int, int>::_Imp::_Init()
{
	((fn_0042511e_tree*)this)->fn_0042511e();
}

// The constructor of std::map<int, int> from its predicate and allocator.
// FUNCTION: STARFLEETOP 0x0045cabb
template<> std::map<int, int>::map(const std::less<int>& pred, const std::allocator<int>& al)
	: _Tr(pred, false, al)
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the constructor above.
#pragma inline_depth( 0 )
void fn_0045cabb_use(const std::less<int>& pred, const std::allocator<int>& al)
{
	std::map<int, int> map(pred, al);
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0045cade
int *fn_0045cade_object::fn_0045cade(char *key)
{
	// MATCH-ONLY: the cast names the tree insert 0x0057f946 by its one declaration.
	fn_00479331_result r = reinterpret_cast<tObject_00479331*>(this)->fn_0057f946(fn_00479331_value(*(const long*)key, long()));
	return (int*)&(*r.first).second;
}

struct fn_0045cf36_elem;
void fn_0045cf36(fn_0045cf36_elem* _P, const fn_0045cf36_elem& _V);

// HYPOTHESIS: a vector of tNetMsg_kCreateShipFromSpec; the name of its class is not recovered.
class fn_0045cb3f_vector
{
public:
	void fn_0045cb3f();
	// HYPOTHESIS: the vector's erase of one element.
	tNetMsg_kCreateShipFromSpec* fn_0045cc0e(tNetMsg_kCreateShipFromSpec* _P);
	static tNetMsg_kCreateShipFromSpec* copy(const tNetMsg_kCreateShipFromSpec* _F,
		const tNetMsg_kCreateShipFromSpec* _L, tNetMsg_kCreateShipFromSpec* _X)
		{for (; _F != _L; ++_X, ++_F)
			_X->fn_0045993d(*_F);
		return (_X); }
	void _Destroy(tNetMsg_kCreateShipFromSpec* _F, tNetMsg_kCreateShipFromSpec* _L)
		{for (; _F != _L; ++_F)
			_F->tNetMsg_kCreateShipFromSpec::~tNetMsg_kCreateShipFromSpec(); }
	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	static tNetMsg_kCreateShipFromSpec* allocate(int _N)
		{if (_N < 0)
			_N = 0;
		return ((tNetMsg_kCreateShipFromSpec*)operator new((unsigned int)_N * sizeof(tNetMsg_kCreateShipFromSpec))); }
	static tNetMsg_kCreateShipFromSpec* copy_backward(tNetMsg_kCreateShipFromSpec* _F,
		tNetMsg_kCreateShipFromSpec* _L, tNetMsg_kCreateShipFromSpec* _X)
		{while (_F != _L)
			(--_X)->fn_0045993d(*--_L);
		return (_X); }
	static void fill(tNetMsg_kCreateShipFromSpec* _F, tNetMsg_kCreateShipFromSpec* _L,
		const tNetMsg_kCreateShipFromSpec& _X)
		{for (; _F != _L; ++_F)
			_F->fn_0045993d(_X); }
	tNetMsg_kCreateShipFromSpec* _Ucopy(const tNetMsg_kCreateShipFromSpec* _F,
		const tNetMsg_kCreateShipFromSpec* _L, tNetMsg_kCreateShipFromSpec* _P)
		{for (; _F != _L; ++_P, ++_F)
			fn_0045cf36((fn_0045cf36_elem*)_P, *(const fn_0045cf36_elem*)_F);
		return (_P); }
	void _Ufill(tNetMsg_kCreateShipFromSpec* _F, unsigned int _N, const tNetMsg_kCreateShipFromSpec& _X)
		{for (; 0 < _N; --_N, ++_F)
			fn_0045cf36((fn_0045cf36_elem*)_F, *(const fn_0045cf36_elem*)&_X); }

	char	m00;
	tNetMsg_kCreateShipFromSpec*	_First;
	tNetMsg_kCreateShipFromSpec*	_Last;
	tNetMsg_kCreateShipFromSpec*	_End;
};

#pragma inline_depth( 0 )
// FUNCTION: STARFLEETOP 0x0045cb3f
void fn_0045cb3f_vector::fn_0045cb3f()
{
	tNetMsg_kCreateShipFromSpec* last = _Last;
	for( tNetMsg_kCreateShipFromSpec* p = _First; p != last; ++p )
		p->tNetMsg_kCreateShipFromSpec::~tNetMsg_kCreateShipFromSpec();
	operator delete( _First );
	_First = 0;
	_Last = 0;
	_End = 0;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0045cb75
int fn_0045cb75_owner::fn_0045cb75(int a1)
{
	return fn_0045cca4(m_8, 1, a1);
}

// HYPOTHESIS: the library's tree range erase; 0x0045cc74 erases a subtree and 0x0060ac82 one
// element. m_8 is the nil node and m_10 the size.
// FUNCTION: STARFLEETOP 0x0045cb86
fn_0045cbfa_list::iterator fn_0045cbfa_list::fn_0045cb86(iterator first, iterator last)
{
	if (m_10 == 0 || first != iterator(m_4->next) || last != iterator(m_4))
	{
		while (first != last)
			fn_0060ac82(first++);
		return first;
	}
	fn_0045cc74(m_4->parent);
	m_4->parent = m_8, m_10 = 0;
	m_4->next = m_4, m_4->right = m_4;
	return iterator(m_4->next);
}

// FUNCTION: STARFLEETOP 0x0045cbfa
void fn_0045cbfa_list::fn_0045cbfa()
{
	fn_0045cb86(iterator(m_4->next), iterator(m_4));
}

#pragma inline_depth( 1 )
// FUNCTION: STARFLEETOP 0x0045cc0e
tNetMsg_kCreateShipFromSpec* fn_0045cb3f_vector::fn_0045cc0e(tNetMsg_kCreateShipFromSpec* _P)
{
	copy(_P + 1, _Last, _P);
	_Destroy(_Last - 1, _Last);
	--_Last;
	return (_P);
}
#pragma inline_depth()

// HYPOTHESIS: the library's subtree erase; m_8 is the nil node, and a node's first and third
// words are its children.
// FUNCTION: STARFLEETOP 0x0045cc74
void fn_0045cbfa_list::fn_0045cc74(node* root)
{
	for (node* y = root; root != m_8; root = y)
	{
		fn_0045cc74(y->right);
		y = y->next;
		operator delete(root);
	}
}

#pragma inline_depth( 1 )
#pragma warning( disable : 4716 )
// The library's vector::insert( iterator, size_type, const T& ) for the messages.
// HYPOTHESIS: the original returns nothing; the return type and a3, the address of the value to
// insert, are declared as the caller 0x0045cb75 uses them.
// FUNCTION: STARFLEETOP 0x0045cca4
int fn_0045cb75_owner::fn_0045cca4(tNetMsg_kCreateShipFromSpec* _P, unsigned int _M, int a3)
{
	fn_0045cb3f_vector* v = (fn_0045cb3f_vector*)this;
	if (v->_End - v->_Last < _M)
	{
		unsigned int _N = v->size() + (_M < v->size() ? v->size() : _M);
		tNetMsg_kCreateShipFromSpec* _S = v->allocate(_N);
		tNetMsg_kCreateShipFromSpec* _Q = v->_Ucopy(v->_First, _P, _S);
		v->_Ufill(_Q, _M, *(const tNetMsg_kCreateShipFromSpec*)a3);
		v->_Ucopy(_P, v->_Last, _Q + _M);
		v->_Destroy(v->_First, v->_Last);
		operator delete(v->_First);
		v->_End = _S + _N;
		v->_Last = _S + v->size() + _M;
		v->_First = _S;
	}
	else if (v->_Last - _P < _M)
	{
		v->_Ucopy(_P, v->_Last, _P + _M);
		v->_Ufill(v->_Last, _M - (v->_Last - _P), *(const tNetMsg_kCreateShipFromSpec*)a3);
		v->fill(_P, v->_Last, *(const tNetMsg_kCreateShipFromSpec*)a3);
		v->_Last += _M;
	}
	else if (0 < _M)
	{
		v->_Ucopy(v->_Last - _M, v->_Last, v->_Last);
		v->copy_backward(_P, v->_Last - _M, v->_Last);
		v->fill(_P, _P + _M, *(const tNetMsg_kCreateShipFromSpec*)a3);
		v->_Last += _M;
	}
}
#pragma warning( default : 4716 )
#pragma inline_depth()

#include <new>

// HYPOTHESIS: the element type is not recovered; only its copy constructor (0x004598d4) is called.
struct fn_0045cf36_elem
{
	fn_0045cf36_elem(const fn_0045cf36_elem&);
};

// HYPOTHESIS: the library's _Construct for that element.
// FUNCTION: STARFLEETOP 0x0045cf36
void fn_0045cf36(fn_0045cf36_elem* _P, const fn_0045cf36_elem& _V)
{
	new ((void*)_P) fn_0045cf36_elem(_V);
}

// FUNCTION: STARFLEETOP 0x0045cf63
fn_0045cf63_owner& fn_0045cf63_owner::fn_0045cf63(const fn_0045cf63_owner& other)
{
	m_4 = other.m_4;
	m_8 = other.m_8;
	m_c = other.m_c;
	m_10 = other.m_10;
	m_14 = other.m_14;
	return *this;
}

// The assignment of the ships is claimed on its specialization in fn_0045D000.cpp.
template<>
std::vector< tShip >& std::vector< tShip >::operator=( const std::vector< tShip >& _X );

// HYPOTHESIS: the implicit assignment of tPlayingTeamInfo, used by the vector above.
// FUNCTION: STARFLEETOP 0x0045cf8a ??4tPlayingTeamInfo@@QAEAAV0@ABV0@@Z
