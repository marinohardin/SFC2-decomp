// Functions of the 0x006e3000 page; original file unknown.

#include <windows.h>
#include <list>
#include <map>
#include <string>

#include "unsorted/tLock_006e3000.h"


























#include "unsorted/tObject_006e3000_shared.h"
#include "unsorted/fn_006dbc40_Value.h"
// The declaration that stood here is in tObject_006e3000_shared.h, shared with the unit that
// defines its function; the blank lines keep this unit's line numbers.
#include "unsorted/fn_006e0520_owner.h"











// HYPOTHESIS: the add half of the reference count; the exe inlines it.
inline tObject_006e3000_shared* tObject_006e3000_shared::fn_addref()
{
	::InterlockedIncrement(&mRefCount);
	return this;
}

// HYPOTHESIS: the release half of the reference count; the exe inlines it.
inline void tObject_006e3000_shared::fn_release()
{
	if (::InterlockedDecrement(&mRefCount) <= 0)
		delete this;
}

// HYPOTHESIS: the smart pointer that holds a tObject_006e3000_shared.
class tRef_006e3000
{
public:
	tRef_006e3000(tObject_006e3000_shared* object);
	~tRef_006e3000();
	tObject_006e3000_shared* operator->() const;

	tObject_006e3000_shared* mPtr;
};

inline tRef_006e3000::tRef_006e3000(tObject_006e3000_shared* object)
{
	mPtr = object ? object->fn_addref() : 0;
}

// MATCH-ONLY: the deleting destructor in slot 0 as a plain virtual function: for a delete VC6 tests
// the pointer first, which 0x006e3000 does not (as 0x006e7910).
class tObject_006e3000_slot0
{
public:
	virtual void fn_vfunction0(int flags);
};

inline tRef_006e3000::~tRef_006e3000()
{
	if (::InterlockedDecrement(&mPtr->mRefCount) <= 0)
		((tObject_006e3000_slot0*)mPtr)->fn_vfunction0(1);
}

inline tObject_006e3000_shared* tRef_006e3000::operator->() const
{
	return mPtr;
}

#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/tObject_005d6a66.h"
#include "unsorted/tObject_006e36a0.h"

typedef fn_0060ac82_tree tTimerMap_006e3000;

class tObject_006e3000
{
public:
	void FUN_006e3000();
	unsigned long FUN_006e31b0();

	char m00[0x18];
	CRITICAL_SECTION mSection;
	tObject_006e36a0 m30;
	char m58[0x4];
	tObject_006e36a0 m5c;
	char m84[0x4];
	unsigned long mLastTick;
};

// HYPOTHESIS: an object holding a tree of the same layout as the timer table
// and a flag at +0x28; FUN_006e3830 copies another one into it entry by entry,
// FUN_006e38a0 taking each key by reference and its value.
class tObject_006e3830
{
public:
	void FUN_006e3830(tObject_006e3830& param_1);
	bool FUN_006e38a0(const unsigned long& param_1, tObject_006e3000_shared* const& param_2);

	fn_0060ac82_tree mTree;
	fn_005d9441_tree m14;
	char m28;
};

// MATCH-ONLY: the iterator's increment, by the name 0x0052e144 is claimed with.
inline void fn_006e3000_inc(fn_0060ac82_tree::iterator& it)
{
	((fn_0052e144_Iterator*)&it)->fn_0052e144();
}

inline fn_00424ea9_map::iterator fn_006e3000_next(fn_0060ac82_tree::iterator& it)
{
	fn_00424ea9_map::iterator old = *(fn_00424ea9_map::iterator*)&it;
	fn_006e3000_inc(it);
	return old;
}

// HYPOTHESIS: the maps' erase(iterator), which hands the iterator on to the tree's.
inline fn_00424ea9_map::iterator fn_006e3000_eraseTimer(fn_0060ac82_tree* tree, fn_00424ea9_map::iterator it)
{
	return ((fn_00424ea9_map*)tree)->fn_0060ac82(it);
}

inline fn_005d9441_tree::iterator fn_006e3000_eraseIndex(fn_005d9441_tree* tree, fn_005d9441_tree::iterator it)
{
	return tree->FUN_005d9441(it);
}

// HYPOTHESIS: calls the object's 0x006e08f0 with its own m28.
inline void fn_006e3000_fire(tObject_006e3000_shared* object)
{
	long value = object->m28;
	object->fn_006e08f0(value);
}

// The table's own erase (0x006e36a0 is its out-of-line copy), which 0x006e3000 expands with the
// increment and the entry's destructor (0x005d6a66) out of line.
inline fn_0060ac82_tree::iterator fn_006e3000_erase(tObject_006e36a0* table, fn_0060ac82_tree::iterator it)
{
	tObject_006dbc40* entry = (*it).second;
	fn_006e3000_eraseTimer(&table->mTimers, fn_006e3000_next(it));
	fn_006e3000_eraseIndex(&table->m14, entry->m04);
	((tObject_005d6a66*)entry)->~tObject_005d6a66();
	operator delete(entry);
	return it;
}

// HYPOTHESIS: the table's clear, with the begin() the original's trees share (0x006dc5c0).
// MATCH-ONLY: the nesting is what makes VC6 call that begin() instead of expanding it.
inline void fn_006e3000_clear3(tObject_006e36a0* table, fn_0060ac82_tree::iterator last)
{
	fn_006dc5c0_tree::iterator first = ((fn_006dc5c0_tree*)table)->begin();
	table->FUN_006e3790(*(fn_0060ac82_tree::iterator*)&first, last);
}

inline void fn_006e3000_clear2(tObject_006e36a0* table)
{
	fn_006e3000_clear3(table, table->mTimers.end());
}

inline void fn_006e3000_clear(tObject_006e36a0* table)
{
	fn_006e3000_clear2(table);
}

// HYPOTHESIS: not exact: the original keeps now in ebx and m5c's end in edi, VC6 here the reverse,
// and it loads m30's head before it stores mLastTick, VC6 here after. With begin()'s result passed
// on by value or by reference the two registers are right, but it is then read through eax, not from
// its own slot. Same bytes with the store in an inline function and with begin() in one; worse with
// the head in a local and with an iterator for each loop.
// FUNCTION: STARFLEETOP 0x006e3000
void tObject_006e3000::FUN_006e3000()
{
	tLock_006e3000 lock(&mSection);
	unsigned long now = ::GetTickCount();
	// MATCH-ONLY: one iterator serves both loops, as in the original (it lives in memory).
	tTimerMap_006e3000::iterator it;
	if (now < mLastTick) {
		for (it = m30.mTimers.begin(); it != m30.mTimers.end(); fn_006e3000_inc(it))
		{
			tObject_006dbc40* entry = (*it).second;
			fn_006e3000_fire(entry->m00);
		}
		((tObject_006e3830*)&m30)->FUN_006e3830(*(tObject_006e3830*)&m5c);
		fn_006e3000_clear(&m5c);
	}
	mLastTick = now;
	it = m30.mTimers.begin();
	while (it != m30.mTimers.end() && (*it).first <= mLastTick) {
		tObject_006dbc40* entry = (*it).second;
		tRef_006e3000 object(entry->m00);
		fn_006e3000_fire(object.mPtr);
		it = fn_006e3000_erase(&m30, it);
	}
}

// FUNCTION: STARFLEETOP 0x006e31b0
unsigned long tObject_006e3000::FUN_006e31b0()
{
	tLock_006e3000 lock(&mSection);
	unsigned long wait = 9 - mLastTick;
	if (m30.mTimers.size() != 0) {
		tTimerMap_006e3000::iterator first = m30.mTimers.begin();
		wait = (*first).first <= mLastTick ? 0 : (*first).first - mLastTick;
	}
	return wait;
}

#include "unsorted/tObject_006e3240.h"
// The declarations that stood here and above the two inline bodies below are in that header, shared
// with the units that fill such a buffer; the blank lines keep this unit's line numbers.



































// FUNCTION: STARFLEETOP 0x006e3240
void tObject_006e3240::FUN_006e3240()
{
	delete m10;
	m10 = 0;
	m0c = 0;
	m08 = 0;
	if (m04 > 0)
		FUN_006e3390(m04);
}

// FUNCTION: STARFLEETOP 0x006e3270
void tObject_006e3240::FUN_006e3270()
{
	m10 = 0;
	FUN_006e3240();
}

// HYPOTHESIS: not exact: the original stores the size in param_1's stack slot and jumps to
// 0x006e3320, VC6 here pushes it and calls. Same bytes with param_1 reused for the size, with an
// unsigned long parameter, with throw(), and with both functions returning int.
// FUNCTION: STARFLEETOP 0x006e32f0
void tObject_006e3240::FUN_006e32f0(int param_1)
{
	unsigned long needed = m0c + param_1;
	if (needed <= m08)
		return;
	int size = m08;
	if (size < 0x20)
		size = 0x20;
	while (size < (int)needed)
		size *= 2;
	FUN_006e3320(size);
}

// FUNCTION: STARFLEETOP 0x006e3320
void tObject_006e3240::FUN_006e3320(unsigned long param_1)
{
	if (m08 < param_1) {
		char* block = new char[param_1];
		memcpy(block, m10, m0c);
		delete m10;
		m10 = block;
		m08 = param_1;
	}
}

// FUNCTION: STARFLEETOP 0x006e3370
void tObject_006e3240::FUN_006e3370(unsigned long param_1)
{
	FUN_006e3320(param_1);
	m0c = param_1;
}

// FUNCTION: STARFLEETOP 0x006e3390
void tObject_006e3240::FUN_006e3390(int param_1)
{
	FUN_006e32f0(param_1);
	m0c += param_1;
}

// HYPOTHESIS: not exact: the original pushes the argument before it copies this to ebx, VC6 here
// after. Same bytes with a local for the target, char_traits::copy, an unsigned long length,
// throw() and an int return.
// FUNCTION: STARFLEETOP 0x006e33b0
void tObject_006e3240::FUN_006e33b0(const void* param_1, int param_2)
{
	FUN_006e32f0(param_2);
	memcpy(m10 + m0c, param_1, param_2);
	m0c += param_2;
}

// FUNCTION: STARFLEETOP 0x006e33f0
void tObject_006e3240::FUN_006e33f0(unsigned char param_1)
{
	FUN_006e33b0(&param_1, 1);
}

// FUNCTION: STARFLEETOP 0x006e3400
void tObject_006e3240::FUN_006e3400(bool param_1)
{
	unsigned char value = param_1 ? 1 : 0;
	FUN_006e33b0(&value, 1);
}

// FUNCTION: STARFLEETOP 0x006e3420
void tObject_006e3240::FUN_006e3420(unsigned short param_1)
{
	FUN_006e33b0(&param_1, 2);
}

// FUNCTION: STARFLEETOP 0x006e3430
void tObject_006e3240::FUN_006e3430(unsigned long param_1)
{
	FUN_006e33b0(&param_1, 4);
}

// FUNCTION: STARFLEETOP 0x006e3440
void tObject_006e3240::FUN_006e3440(unsigned long param_1, unsigned char param_2)
{
	switch (param_2) {
	case 1:
		FUN_006e33f0((unsigned char)param_1);
		break;
	case 2:
		FUN_006e3420((unsigned short)param_1);
		break;
	case 4:
		FUN_006e3430(param_1);
		break;
	}
}

// FUNCTION: STARFLEETOP 0x006e3480
void tObject_006e3240::FUN_006e3480(const std::string& param_1, unsigned char param_2)
{
	FUN_006e3440(param_1.size(), param_2);
	FUN_006e33b0(param_1.c_str(), param_1.size());
}

// FUNCTION: STARFLEETOP 0x006e34c0
void tObject_006e3240::FUN_006e34c0(const std::wstring& param_1, unsigned char param_2)
{
	FUN_006e3440(param_1.size(), param_2);
	FUN_006e33b0(param_1.c_str(), param_1.size() * 2);
}

// HYPOTHESIS: not exact: the original loads the length before it saves esi, VC6 here after. Same
// bytes with a local for the length and with the changes listed at 0x006e33b0.
// FUNCTION: STARFLEETOP 0x006e3500
void tObject_006e3240::FUN_006e3500(int param_1, const void* param_2, int param_3)
{
	memcpy(m10 + param_1, param_2, param_3);
}

// FUNCTION: STARFLEETOP 0x006e3530
void tObject_006e3240::FUN_006e3530(int param_1, unsigned char param_2)
{
	FUN_006e3500(param_1, &param_2, 1);
}

// FUNCTION: STARFLEETOP 0x006e3550
void tObject_006e3240::FUN_006e3550(int param_1, unsigned short param_2)
{
	FUN_006e3500(param_1, &param_2, 2);
}






// HYPOTHESIS: the add half of the reference count; the exe inlines it.
inline tObject_006e15b0* tObject_006e15b0::fn_addref()
{
	::InterlockedIncrement(&mRefCount);
	return this;
}












inline tRef_006e15b0::tRef_006e15b0(tObject_006e15b0* object)
{
	mPtr = object ? object->fn_addref() : 0;
}

// FUNCTION: STARFLEETOP 0x006e3570
tRef_006e15b0 tObject_006e3240::FUN_006e3570()
{
	switch (m04) {
	case 1:
		*(unsigned char*)m10 = (unsigned char)m0c;
		break;
	case 2:
		{ unsigned short v = (unsigned short)m0c; *(unsigned short*)m10 = v; }
		break;
	case 4:
		{ unsigned long v = m0c; *(unsigned long*)m10 = v; }
		break;
	}
	char* data = m10;
	unsigned long length = m0c;
	FUN_006e3270();
	return new tObject_006e15b0(data, length, true);
}

// The element type of the list FUN_006e3640 frees; empty lines keep the line numbers.
#include "unsorted/tObject_005d6a66.h"






// HYPOTHESIS: FUN_006e3640 is VC6's std::list destructor inlined into the
// destructor of a class whose first member is the list.
class tObject_006e3640
{
public:
	~tObject_006e3640();
	std::list<tObject_005d6a66>::iterator FUN_006e3750(std::list<tObject_005d6a66>::iterator param_1);

	std::list<tObject_005d6a66> mList;
};

// FUNCTION: STARFLEETOP 0x006e3640
tObject_006e3640::~tObject_006e3640()
{
}

#include "unsorted/fn_0060ac82_tree.h"
// The declarations that stood here are in fn_0060ac82_tree.h, shared with the unit that
// defines the first tree's _Insert; the blank lines keep this unit's line numbers.
// MATCH-ONLY: the library's pair, with a second constructor for the last two returns of 0x006e3f40,
// which store the bool before the iterator.
namespace std { template<> struct pair<fn_005d9441_tree::iterator, bool>
{
	pair(const fn_005d9441_tree::iterator& _V1, const bool& _V2) : first(_V1), second(_V2) {}
	pair(fn_005d9441_tree::iterator _V1, bool _V2, int)
		{second = _V2; first = _V1; }
	fn_005d9441_tree::iterator first;
	bool second;
}; }





















































































































































































































































#include "unsorted/tObject_006e36a0.h"











// HYPOTHESIS: not exact: the original saves edi before it copies this to ebx, VC6 here after. Same
// bytes with the increment's result in a local; worse with the increment as a statement of its own
// before the entry is read, and with the body in an inline function that takes this.
// FUNCTION: STARFLEETOP 0x006e36a0
fn_0060ac82_tree::iterator tObject_006e36a0::FUN_006e36a0(fn_0060ac82_tree::iterator param_1)
{
	tObject_006dbc40* entry = (*param_1).second;
	fn_006e3000_eraseTimer(&mTimers, (fn_00424ea9_map::iterator&)(param_1++));
	fn_006e3000_eraseIndex(&m14, entry->m04);
	entry->FUN_006dbc40();
	operator delete(entry);
	return param_1;
}

#include "unsorted/fn_006e3730_object.h"






// FUNCTION: STARFLEETOP 0x006e3730
void* fn_006e3730_object::fn_006e3730(unsigned int flags)
{
	fn_006dbc40();
	if (flags & 1)
		operator delete(this);
	return this;
}

// HYPOTHESIS: a member of the list's owner that erases one entry and returns
// the next, as FUN_006e36a0 does for its tree; the original reloads the next
// node inside the inlined erase, so the iterator is advanced before it.
// FUNCTION: STARFLEETOP 0x006e3750
std::list<tObject_005d6a66>::iterator tObject_006e3640::FUN_006e3750(std::list<tObject_005d6a66>::iterator param_1)
{
	mList.erase(param_1++);
	return param_1;
}

// HYPOTHESIS: erase(first, last) of the timer table, with FUN_006e36a0's body
// written out for each step.
// Not exact in the return only: the original's loop exit falls into the block the first test jumps
// to, VC6 here repeats that block. Same bytes with if and do-while, with one return inside an endless
// loop and with a new iterator returned; worse with the step or the whole loop in an inline function
// and with the iterator or &m14 declared outside the loop.
// FUNCTION: STARFLEETOP 0x006e3790
fn_0060ac82_tree::iterator tObject_006e36a0::FUN_006e3790(fn_0060ac82_tree::iterator param_1, fn_0060ac82_tree::iterator param_2)
{
	while (param_1 != param_2)
	{
		// MATCH-ONLY: the original keeps &m14 in a register across the loop.
		fn_005d9441_tree* tree = &m14;
		fn_0060ac82_tree::iterator it = param_1;
		tObject_006dbc40* entry = (*it).second;
		fn_006e3000_eraseTimer(&mTimers, (fn_00424ea9_map::iterator&)(it++));
		fn_005d9441_tree::iterator where = entry->m04;
		tree->FUN_005d9441(where);
		entry->FUN_006dbc40();
		delete entry;
		param_1 = it;
	}
	return (param_1);
}

// HYPOTHESIS: a map holding the second tree at +0; its erase(iterator) hands
// the iterator on to the tree's erase at 0x005d9441.
class tObject_006e3c80
{
public:
	fn_005d9441_tree::iterator FUN_006e3c80(fn_005d9441_tree::iterator _P);

	fn_005d9441_tree _Tr;
};

// FUNCTION: STARFLEETOP 0x006e3830
void tObject_006e3830::FUN_006e3830(tObject_006e3830& param_1)
{
	m28 = param_1.m28;
	for (fn_0060ac82_tree::iterator it = param_1.mTree.begin(); it != param_1.mTree.end(); ++it)
		FUN_006e38a0((*it).first, (*it).second->m00);
}

// HYPOTHESIS: m28 allows several entries under one key; each entry also goes
// into the second tree, keyed by its object, which points back at it.
// Not exact in the stack slots only: the original builds the timer tree's value in result's slot and
// inserted in param_2's, VC6 here gives each its own (0x20 bytes of locals, the original 0x14). Same
// bytes with result as a const reference, with the timer tree's value named in a block of its own, and
// with the maps' inserts as inline functions; worse without link or with link declared after result,
// with the value and the insert in an inline function, with result assigned after its declaration, and
// with the second tree's value named. An inline function around the first insert is not expanded, as
// it needs an exception frame.
// FUNCTION: STARFLEETOP 0x006e38a0
bool tObject_006e3830::FUN_006e38a0(const unsigned long& param_1, tObject_006e3000_shared* const& param_2)
{
	fn_0060ac82_tree::iterator where = mTree.FUN_006d3a60(param_1);
	if (!m28 && where != mTree.end())
		return false;
	fn_005d9441_tree::iterator link;
	{
		std::pair<fn_005d9441_tree::iterator, bool> result = m14.FUN_006e3f40(fn_005d9441_tree::value_type(param_2, mTree.end()));
		if (!result.second)
			return false;
		link = result.first;
	}
	fn_0060ac82_tree::iterator inserted = mTree.FUN_006e3cf0(where, fn_0060ac82_tree::node::value(param_1, new tObject_006dbc40(param_2, link)));
	(*link).second = inserted;
	return true;
}

#include "unsorted/fn_006724f0_pair.h"

// HYPOTHESIS: the library's insert(const value_type&) (<xtree>) as 0x006e39e0 expands it.
struct fn_006e39e0_tree : public fn_0060ac82_tree
{
	fn_006724f0_pair insertValue(const node::value& _V);
};

// MATCH-ONLY: the first two pairs are built inline and the last two by the shared constructor
// (0x006724f0), as in the original.
inline fn_006724f0_pair fn_006e39e0_tree::insertValue(const node::value& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X); }
	if (m0c[0])
		return (fn_006724f0_pair((const fn_006dc5c0_tree::iterator&)FUN_006e4360(_X, _Y, _V), true, 0));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (fn_006724f0_pair((const fn_006dc5c0_tree::iterator&)FUN_006e4360(_X, _Y, _V), true, 0));
	else
		_P.FUN_006d40d0();
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (fn_006724f0_pair((const fn_006dc5c0_tree::iterator&)FUN_006e4360(_X, _Y, _V), true));
	return (fn_006724f0_pair((const fn_006dc5c0_tree::iterator&)_P, false));
}

// HYPOTHESIS: the SDK STL's _Tree::insert(iterator, const value_type&), with
// FUN_006e4360 as _Insert; it passes _Head, not the hint, as _X.
// Not exact in two instructions: before the shared call of the pair's constructor the original loads
// its this and then pushes the iterator, VC6 here the reverse. Same with the
// iterator cast through a pointer and with an inline function around insertValue; the pair in a local
// keeps that order and makes the frame 0xc bytes, the original 0x18; worse with a
// conditional expression, a helper that builds the pair, an explicit constructor call, and
// std::pair's own constructor (VC6 then expands all four).
// FUNCTION: STARFLEETOP 0x006e39e0
fn_0060ac82_tree::iterator fn_0060ac82_tree::FUN_006e39e0(iterator _P, const node::value& _V)
{
	if (size() == 0)
		;
	else if (_P == begin())
		{if (key_compare(_Kfn()(_V), _Key(_P._Mynode())))
			return (FUN_006e4360(_Head, _P._Mynode(), _V)); }
	else if (_P == end())
		{if (key_compare(_Key(_Rmost()), _Kfn()(_V)))
			return (FUN_006e4360(_Nil, _Rmost(), _V)); }
	else
		{iterator _Pb = _P;
		_Pb.FUN_006d40d0();
		if (key_compare(_Key(_Pb._Mynode()), _Kfn()(_V))
			&& key_compare(_Kfn()(_V), _Key(_P._Mynode())))
			{if (_Right(_Pb._Mynode()) == _Nil)
				return (FUN_006e4360(_Nil, _Pb._Mynode(), _V));
			else
				return (FUN_006e4360(_Head, _P._Mynode(), _V)); }}
	return ((const iterator&)((fn_006e39e0_tree*)this)->insertValue(_V).first);
}

// HYPOTHESIS: the map around the second tree: its insert calls the same _Insert, FUN_006e45b0,
// whose _Construct (0x006e4860) is that tree's. The insert is expanded here.
struct fn_006e45b0_tree : public fn_005d9441_tree
{
	_Pairib insert(const node::value& _V);
	// HYPOTHESIS: the insert(const value_type&) of the map around this tree.
	_Pairib FUN_006e3bc0(const node::value& _V);
};

inline fn_006e45b0_tree::_Pairib fn_006e45b0_tree::insert(const node::value& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		// MATCH-ONLY: volatile, so that VC6 reads the key in each step, as the original does; with a
		// plain read and the goto below it keeps the key in the register the original gives to _V.
		_Ans = *(volatile unsigned long*)&_V < (unsigned long)_Key(_X);
		_X = _Ans ? _Left(_X) : _Right(_X); }
	// MATCH-ONLY: the library returns _Insert's result here when _Multi is set; the original has one
	// block for that return and the last one, which VC6 gives with this goto.
	iterator _P;
	if (m0c[0])
		goto _Last;
	_P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(FUN_006e45b0(_X, _Y, _V), true));
	else
		_P._Dec();
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		{
_Last:
		return (_Pairib(FUN_006e45b0(_X, _Y, _V), true)); }
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the map's insert(const value_type&) (<map>), with the tree's expanded.
// Not exact in the order of two instructions: in the search loop the original reads the key and then
// copies _X to _Y, VC6 here the reverse, as it moves nothing across the volatile read. With the key
// read into a local first, the comparison comes before the copy and the _Insert at begin() takes its
// result's address in eax, not ecx.
// FUNCTION: STARFLEETOP 0x006e3bc0
fn_006e45b0_tree::_Pairib fn_006e45b0_tree::FUN_006e3bc0(const node::value& _V)
{
	_Pairib _Ans = insert(_V);
	return (_Pairib(_Ans.first, _Ans.second));
}

// FUNCTION: STARFLEETOP 0x006e3c80
fn_005d9441_tree::iterator tObject_006e3c80::FUN_006e3c80(fn_005d9441_tree::iterator _P)
{
	return (_Tr.FUN_005d9441(_P));
}

// HYPOTHESIS: a counted fn_006e0520_owner and a value, built the way a pair is; the class is
// not known.
class fn_006e3ca0_pair
{
public:
	fn_006e3ca0_pair(const fn_006e0700_ref& first, const unsigned long& second);

	fn_006e0520_owner* m00;
	unsigned long m04;
};

// HYPOTHESIS: takes the reference; inline.
inline fn_006e0520_owner* fn_006e3ca0_addref(fn_006e0520_owner* owner)
{
	::InterlockedIncrement(&owner->mRefCount);
	return owner;
}

// FUNCTION: STARFLEETOP 0x006e3ca0
fn_006e3ca0_pair::fn_006e3ca0_pair(const fn_006e0700_ref& first, const unsigned long& second)
{
	m00 = first.mPtr ? fn_006e3ca0_addref(first.mPtr) : 0;
	m04 = second;
}

// HYPOTHESIS: insert(iterator, const value_type&) of the timer table, built
// where the compiler inlined the first _Insert and kept the rest out of line.
// FUNCTION: STARFLEETOP 0x006e3cf0
fn_0060ac82_tree::iterator fn_0060ac82_tree::FUN_006e3cf0(iterator _P, const node::value& _V)
{
	if (size() == 0)
		;
	else if (_P == begin())
		{if (key_compare(_Kfn()(_V), _Key(_P._Mynode())))
			{node *_X = _Head;
			node *_Y = _P._Mynode();
			// MATCH-ONLY: _Insert(_Head, _P._Mynode(), _V) written out; the
			// original inlined this call alone.
			node *_Z = FUN_00613bc0(_Y, _Red);
			_Left(_Z) = _Nil, _Right(_Z) = _Nil;
			FUN_00692790(&_Value(_Z), _V);
			++_Size;
			if (_Y == _Head || _X != _Nil
				|| key_compare(_Kfn()(_V), _Key(_Y)))
				{_Left(_Y) = _Z;
				if (_Y == _Head)
					{_Root() = _Z;
					_Rmost() = _Z; }
				else if (_Y == _Lmost())
					_Lmost() = _Z; }
			else
				{_Right(_Y) = _Z;
				if (_Y == _Rmost())
					_Rmost() = _Z; }
			for (_X = _Z; _X != _Root()
				&& _Color(_Parent(_X)) == _Red; )
				if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
					{_Y = _Right(_Parent(_Parent(_X)));
					if (_Color(_Y) == _Red)
						{_Color(_Parent(_X)) = _Black;
						_Color(_Y) = _Black;
						_Color(_Parent(_Parent(_X))) = _Red;
						_X = _Parent(_Parent(_X)); }
					else
						{if (_X == _Right(_Parent(_X)))
							{_X = _Parent(_X);
							FUN_00556fd0(_X); }
						_Color(_Parent(_X)) = _Black;
						_Color(_Parent(_Parent(_X))) = _Red;
						FUN_00558526(_Parent(_Parent(_X))); }}
				else
					{_Y = _Left(_Parent(_Parent(_X)));
					if (_Color(_Y) == _Red)
						{_Color(_Parent(_X)) = _Black;
						_Color(_Y) = _Black;
						_Color(_Parent(_Parent(_X))) = _Red;
						_X = _Parent(_Parent(_X)); }
					else
						{if (_X == _Left(_Parent(_X)))
							{_X = _Parent(_X);
							FUN_00558526(_X); }
						_Color(_Parent(_X)) = _Black;
						_Color(_Parent(_Parent(_X))) = _Red;
						FUN_00556fd0(_Parent(_Parent(_X))); }}
			_Color(_Root()) = _Black;
			return (iterator(_Z)); }}
	else if (_P == end())
		{if (key_compare(_Key(_Rmost()), _Kfn()(_V)))
			return (FUN_006e4360(_Nil, _Rmost(), _V)); }
	else
		{iterator _Pb = _P;
		_Pb.FUN_006d40d0();
		if (key_compare(_Key(_Pb._Mynode()), _Kfn()(_V))
			&& key_compare(_Kfn()(_V), _Key(_P._Mynode())))
			{if (_Right(_Pb._Mynode()) == _Nil)
				return (FUN_006e4360(_Nil, _Pb._Mynode(), _V));
			else
				return (FUN_006e4360(_Head, _P._Mynode(), _V)); }}
	return (FUN_006e4150(_V).first);
}

// HYPOTHESIS: the SDK STL's _Tree::insert(const value_type&) of the second
// tree, with the first _Insert inlined and the last kept out of line.
// Not exact in one register: the node the last _Insert returns goes through edx to the result, here
// through ecx. The library's pair constructor gives edx, but stores the bool last; every form tried
// that stores the bool first (the node in a local, a holder class, a shared variable) gives ecx.
// MATCH-ONLY: the original's two later returns of _Insert share one block, which VC6 gives with the
// goto. With it VC6 reads the key before the loop, unless the index _X - _Y (always 0) is there;
// and the last comparison takes its registers from _K and the volatile read.
// FUNCTION: STARFLEETOP 0x006e3f40
fn_005d9441_tree::_Pairib fn_005d9441_tree::FUN_006e3f40(const value_type& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = key_compare(_Kfn()((&_V)[_X - _Y]), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X); }
	if (m0c[0])
		{// MATCH-ONLY: _Insert(_X, _Y, _V) written out; the original inlined
		// this call alone.
		node *_Z = FUN_00613bc0(_Y, _Red);
		_Left(_Z) = _Nil, _Right(_Z) = _Nil;
		FUN_006e4860(&_Value(_Z), _V);
		++_Size;
		if (_Y == _Head || _X != _Nil
			|| key_compare(_Kfn()(_V), _Key(_Y)))
			{_Left(_Y) = _Z;
			if (_Y == _Head)
				{_Root() = _Z;
				_Rmost() = _Z; }
			else if (_Y == _Lmost())
				_Lmost() = _Z; }
		else
			{_Right(_Y) = _Z;
			if (_Y == _Rmost())
				_Rmost() = _Z; }
		for (_X = _Z; _X != _Root()
			&& _Color(_Parent(_X)) == _Red; )
			if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
				{_Y = _Right(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
					{_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X)); }
				else
					{if (_X == _Right(_Parent(_X)))
						{_X = _Parent(_X);
						FUN_00556fd0(_X); }
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					FUN_00558526(_Parent(_Parent(_X))); }}
			else
				{_Y = _Left(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
					{_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X)); }
				else
					{if (_X == _Left(_Parent(_X)))
						{_X = _Parent(_X);
						FUN_00558526(_X); }
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					FUN_00556fd0(_Parent(_Parent(_X))); }}
		_Color(_Root()) = _Black;
		return (_Pairib(iterator(_Z), true)); }
	iterator _P = iterator(_Y);
	unsigned long _K;
	if (_Ans)
		{if (_P == begin())
			goto _Last;
		_P.FUN_006d40d0(); }
	_K = (unsigned long)_Key(_P._Mynode());
	if (_K < *(volatile unsigned long*)&_V)
		{
_Last:
		return (_Pairib(FUN_006e45b0(_X, _Y, _V), true, 0)); }
	return (_Pairib(_P, false, 0));
}
