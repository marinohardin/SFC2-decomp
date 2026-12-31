// Unit:      unsorted/fn_006E0000.cpp
// Functions: 0x006e0150 to 0x006e0fd0, 39 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#include <windows.h>
#include <string.h>
#include <map>
#define WONAPI_ASYNCOP_MEMBERS	// MATCH-ONLY: see the header
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006e0530_lock.h"
#include <algorithm>
#include <stdlib.h>
#include "unsorted/sfcstreams.h"
#include <list>
#include "unsorted/fn_006d3b10_tree.h"
#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/tObject_006e3640.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/Database.h"























#include "unsorted/fn_006e0520_owner.h"










































// HYPOTHESIS: the add half of the reference count; the exe inlines it.
inline fn_006e0520_owner* fn_006e0520_owner::fn_addref()
{
	::InterlockedIncrement(&mRefCount);
	return this;
}

// HYPOTHESIS: the release half of the reference count; the exe inlines it.
inline void fn_006e0520_owner::fn_release()
{
	if (::InterlockedDecrement(&mRefCount) <= 0)
		delete this;
}

inline fn_006e0700_ref& fn_006e0700_ref::operator=(fn_006e0520_owner* object)
{
	if (mPtr != object) {
		if (mPtr)
			mPtr->fn_release();
		mPtr = object ? object->fn_addref() : 0;
	}
	return *this;
}

// HYPOTHESIS: the 0x40-byte object 0x006e0700 makes; 0x006e0950 is its constructor.
// MATCH-ONLY: the counted pointer at +0x3c as a second base: the original stores the vftable
// after it takes the reference.
class fn_006e0700_holder
{
public:
	fn_006e0700_holder(fn_006e0520_owner* owner) : m3c(owner ? owner->fn_addref() : 0) {}

	fn_006e0520_owner* m3c;
};

class fn_006e0700_elem : public WONAPI::AsyncOp, public fn_006e0700_holder
{
public:
	fn_006e0700_elem(fn_006e0520_owner* owner);
};

inline fn_006e0700_ref& fn_006e0700_ref::operator=(fn_006e0700_elem* object)
{
	return *this = reinterpret_cast<fn_006e0520_owner*>(object);
}

void fn_006e0f90(fn_006e0520_owner*);
void fn_006e2760(fn_006e0520_owner*, DWORD);
void fn_006e2790(fn_006e0520_owner*);

// HYPOTHESIS: the constructor of the tree of a std::map with 8-byte values; its key and value
// types are not known, so it is written on a stand-in's tree.
// HYPOTHESIS: not exact only because the original saves edi one instruction later.
// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006e0150_tree.h"






// FUNCTION: STARFLEETOP 0x006e0150
fn_006e0150_tree::fn_006e0150_tree(const std::less<unsigned long>& pred, bool multi, const std::allocator<unsigned long>& al)
	: fn_006e0150_base(pred, multi, al)
{
}

// The iterator's step back (<xtree>) of the trees with this shape, under the symbol table's name.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
typedef std::map<const type_info*, nDataStore::tStreamable::tObjectIDInfo>::_Imp fn_006fa190_tree;

// FUNCTION: STARFLEETOP 0x006e01c0
template<> void fn_006fa190_tree::iterator::_Dec()
{
	if ( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if ( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

// HYPOTHESIS: the 20-byte element of the two library functions below; the symbol table names them
// for tStreamDatabaseStorage::tBlock, which is 0x28 bytes.
struct fn_006e0220_elem
{
	long m_00[5];
};

typedef nDatabase::tStreamDatabaseStorage::tBlock fn_006e0250_block;

// The library's vector::_Ufill (<vector>) and _Construct (<memory>), under the symbol table's names.
// MATCH-ONLY: written as specializations that work on the 20-byte element.
namespace std
{
// FUNCTION: STARFLEETOP 0x006e0220
template<> void vector<fn_006e0250_block>::_Ufill( iterator _F, size_type _N, const fn_006e0250_block& _X )
{
	for (; 0 < _N; --_N, _F = (iterator)((fn_006e0220_elem*)_F + 1))
		_Construct((fn_006e0220_elem*)_F, *(const fn_006e0220_elem*)&_X);
}

// FUNCTION: STARFLEETOP 0x006e0250
template<> void _Construct( fn_006e0250_block* _P, const fn_006e0250_block& _V )
{
	new ((void*)_P) fn_006e0220_elem(*(const fn_006e0220_elem*)&_V);
}
};

// MATCH-ONLY: never called; makes VC6 emit the _Ufill above.
#pragma inline_depth(0)
struct fn_006e0220_open : public std::vector<fn_006e0250_block>
{
	void fn_emit_006e0220(const fn_006e0250_block& value) { _Ufill(begin(), 1, value); }
};

void fn_emit_006e0220_use(fn_006e0220_open& blocks, const fn_006e0250_block& value)
{
	blocks.fn_emit_006e0220(value);
}
#pragma inline_depth()

// HYPOTHESIS: a container's construct step for a 24-byte element (a copy guarded by
// a null test); the element type is unknown.
// FUNCTION: STARFLEETOP 0x006e0270
void fn_006e0270(void* dest, const void* src)
{
	if (dest)
		memcpy(dest, src, 24);
}

// The library's random_shuffle helper (<algorithm>) over 0x14-byte elements.
// HYPOTHESIS: the element is fn_006cf290_object, chosen by its size.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006e0290
template<> void _Random_shuffle( fn_006cf290_object* _F, fn_006cf290_object* _L, int* )
{
	const int _RBITS = 15;
	const int _RMAX = (1U << _RBITS) - 1;
	fn_006cf290_object* _Next = _F;
	for (unsigned long _X = 2; ++_Next != _L; ++_X)
	{
		unsigned long _Rm = _RMAX;
		unsigned long _Rn = rand() & _RMAX;
		for (; _Rm < _X && _Rm != ~0UL; _Rm = _Rm << _RBITS | _RMAX)
			_Rn = _Rn << _RBITS | _RMAX;
		iter_swap(_Next, _F + int(_Rn % _X));
	}
}
};

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global that is not identified; its destructor is the empty
// one at 0x004bd431. Defining such a global puts an empty initializer piece, which has no address
// here, before the registration in the stack, so the registration is written out.
// FUNCTION: STARFLEETOP 0x006e0340
void fn_006e0340()
{
	atexit( fn_004bd431 );
}

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

// HYPOTHESIS: a global of an unnamed class at 0x00c7ef55; its name is not known.
// FUNCTION: STARFLEETOP 0x006e0380
// FUNCTION: STARFLEETOP 0x006e0370
// FUNCTION: STARFLEETOP 0x006e0360
fn_0074d41f_Object g_00c7ef55;

// HYPOTHESIS: a global of an unnamed class at 0x00c7ef54; its name is not known.
// FUNCTION: STARFLEETOP 0x006e03c0
// FUNCTION: STARFLEETOP 0x006e03b0
// FUNCTION: STARFLEETOP 0x006e03a0
fn_0074d8ad_Object g_00c7ef54;

// MATCH-ONLY: auto_inline off: 0x006e0950 calls the constructor.
#pragma auto_inline(off)
// FUNCTION: STARFLEETOP 0x006e03d0
WONAPI::AsyncOp::AsyncOp()
{
	field_24 = 0;
	field_28 = 0xffffffff;
	field_2c = 1;
	field_30 = 0x186a4;
	field_34 = false;
}
#pragma auto_inline()

// The members end themselves: the section and the two counted pointers.
// MATCH-ONLY: the body is empty and compiles to the original's bytes, which store the class's
// vftable first; a destructor left to the compiler does not.
#pragma auto_inline(off)
// FUNCTION: STARFLEETOP 0x006e0420
// FUNCTION: STARFLEETOP 0x006e0440
WONAPI::AsyncOp::~AsyncOp()
{
}
#pragma auto_inline()

// HYPOTHESIS: the counted pointer to an operation, with the constructor and destructor that
// fn_006e0700_ref does not declare.
class fn_006e0cd0_ref : public fn_006e0700_ref
{
public:
	fn_006e0cd0_ref(fn_006e0520_owner* object = 0) { mPtr = object ? object->fn_addref() : 0; }
	fn_006e0cd0_ref(const fn_006e0cd0_ref& other) { mPtr = other.mPtr ? other.mPtr->fn_addref() : 0; }
	~fn_006e0cd0_ref()
	{
		if (mPtr)
			mPtr->fn_release();
	}
	fn_006e0520_owner* get() const { return mPtr; }
};

// Name from the exe's RTTI. HYPOTHESIS: the 0x40-byte object fn_006e0700_elem stands for above.
namespace WONAPI { class TimeoutOp : public WONAPI::AsyncOp
	{
	public:
		TimeoutOp() {}
		virtual void fn_006e0a20();
		virtual void fn_006e0a60();

	private:
		fn_006e0cd0_ref field_3c;	// HYPOTHESIS: the owner that fn_006e0700_elem's constructor keeps here
	};
}

// MATCH-ONLY: never called; the construction makes VC6 emit the vftable and the deleting destructor.
void fn_emit_006e0990()
{
	new WONAPI::TimeoutOp;
}


// FUNCTION: STARFLEETOP 0x006e04e0
void fn_006e0520_owner::fn_006e04e0(int a1)
{
	if (m30 != 0x186a0)
		m2c = a1;
}

// FUNCTION: STARFLEETOP 0x006e0500
void fn_006e0520_owner::fn_006e0500(DWORD a1)
{
	if (m30 != 0x186a0)
		m28 = a1;
}

// FUNCTION: STARFLEETOP 0x006e0520
void fn_006e0520_owner::fn_006e0520()
{
	fn_006e0530(0x186a2);
}

// FUNCTION: STARFLEETOP 0x006e0530
void fn_006e0520_owner::fn_006e0530(int a1)
{
	fn_006e0530_lock lock(&mSection);
	if (m34)
		return;
	m30 = a1;
	m34 = true;
	lock.fn_unlock();
	switch (m2c) {
	case 1:
		fn_006e0f90(this);
		break;
	}
}

// HYPOTHESIS: the counted pointer to the operation that the call below passes by value.
// MATCH-ONLY: not WONAPI::SmartPtr, whose constructor tests the pointer; the original does not.
class fn_006e05d0_arg
{
public:
	fn_006e05d0_arg(fn_006e0520_owner* object) : mPtr(object->fn_addref()) {}
	~fn_006e05d0_arg()
	{
		if (mPtr)
			reinterpret_cast<fn_0046de63_Object*>(mPtr)->fn_0046de63();
	}

	fn_006e0520_owner* mPtr;
};

// HYPOTHESIS: the object at +0x20 of the operation, told when the operation has ended; only the
// slot is known. Its count is the dword at +4.
class fn_006e05d0_target
{
public:
	virtual ~fn_006e05d0_target();
	virtual void vfunction1(fn_006e05d0_arg op);
	fn_006e05d0_target* fn_addref()
	{
		::InterlockedIncrement(&mRefCount);
		return this;
	}
	void fn_release()
	{
		if (::InterlockedDecrement(&mRefCount) <= 0)
			delete this;
	}

	LONG mRefCount;
};

// HYPOTHESIS: the counted pointer to it, whose release the exe expands.
class fn_006e05d0_ref
{
public:
	fn_006e05d0_ref(const fn_006e05d0_ref& other)
		: mPtr(other.mPtr ? other.mPtr->fn_addref() : 0) {}
	~fn_006e05d0_ref()
	{
		if (mPtr)
			mPtr->fn_release();
	}

	fn_006e05d0_target* mPtr;
};

// Ends the operation: drops the object at +0x38 and tells the one at +0x20.
// MATCH-ONLY: the smart pointer's access is folded with tSFCStream::mGetVersionNumber
// (0x006d2800), the name the linked program's call has.
// HYPOTHESIS: not exact in the registers of three temporaries only: from the call of slot 2 the
// original takes eax, ecx, edx in turn, VC6 here edx, eax, ecx. The same with the pointer at +0x38
// cleared by an assignment and with the count of the lock lowered by one.
// FUNCTION: STARFLEETOP 0x006e05d0
void fn_006e0520_owner::fn_006e05d0()
{
	fn_006e0530_lock lock(&mSection);
	if (!m34)
		return;
	m34 = false;
	if (m38.mPtr) {
		lock.fn_unlock();
		fn_006e2790(m38.mPtr);
		if (m38.mPtr) {
			reinterpret_cast<fn_0046de63_Object*>(m38.mPtr)->fn_0046de63();
			m38.mPtr = 0;
		}
	} else
		lock.fn_unlock();
	fn_vfunction2();
	fn_006e05d0_ref target(reinterpret_cast<fn_006e05d0_ref&>(m20));
	if (target.mPtr)
		((fn_006e05d0_target*)((tSFCStream*)&target)->mGetVersionNumber())->vfunction1(this);
}

// FUNCTION: STARFLEETOP 0x006e0700
void fn_006e0520_owner::fn_006e0700()
{
	fn_vfunction1();
	if (m30 == 0x186a0) {
		if (m28 > 0) {
			if (m28 != 0xffffffff) {
				m38 = new fn_006e0700_elem(this);
				fn_006e2760(m38.mPtr, m28);
			}
		} else {
			fn_006e0530(0x186a1);
		}
	}
}

// FUNCTION: STARFLEETOP 0x006e07f0
int fn_006e0520_owner::fn_006e07f0(int a1, int a2)
{
	fn_006e0530_lock lock(&mSection);
	if (m30 == 0x186a0)
		return 0x186a0;
	if (m34)
		return 0x186a5;
	m30 = 0x186a0;
	lock.fn_unlock();
	m24 = ::GetTickCount();
	m28 = a2;
	m2c = a1;
	if (a1 == 1) {
		fn_006e0f90(this);
	} else {
		fn_vfunction1();
		fn_006e05d0();
	}
	return m30;
}

inline int fn_006e0520_owner::body_006e08f0(int a1)
{
	return fn_006e07f0(1, a1);
}

#include "unsorted/tObject_006e3000_shared.h"

// FUNCTION: STARFLEETOP 0x006e08f0
void tObject_006e3000_shared::fn_006e08f0(long value)
{
	((fn_006e0520_owner *)this)->body_006e08f0(value);
}

// FUNCTION: STARFLEETOP 0x006e0900
int fn_006e0520_owner::fn_006e0900(int a1)
{
	return fn_006e07f0(2, a1) == 0;
}

// FUNCTION: STARFLEETOP 0x006e0920
DWORD fn_006e0520_owner::fn_006e0920()
{
	if (m2c == 1)
		return 0;
	DWORD elapsed = ::GetTickCount() - m24;
	if (elapsed >= m28)
		return 0;
	return m28 - elapsed;
}

// FUNCTION: STARFLEETOP 0x006e0950
fn_006e0700_elem::fn_006e0700_elem(fn_006e0520_owner* owner) : fn_006e0700_holder(owner)
{
	reinterpret_cast<fn_006e0520_owner*>(this)->fn_006e04e0(2);
}

// FUNCTION: STARFLEETOP 0x006e0990 ??_GTimeoutOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006e09b0 ??1TimeoutOp@WONAPI@@UAE@XZ

// Ends the operation held with the result 0x186a1 and drops it.
// FUNCTION: STARFLEETOP 0x006e0a20
void WONAPI::TimeoutOp::fn_006e0a20()
{
	field_3c.mPtr->fn_006e0530(0x186a1);
	field_3c.fn_006e0700_ref::operator=((fn_006e0520_owner*)0);
}

// FUNCTION: STARFLEETOP 0x006e0a60
void WONAPI::TimeoutOp::fn_006e0a60()
{
	if (field_3c.mPtr) {
		field_3c.mPtr->fn_006e0520();
		field_3c.fn_006e0700_ref::operator=((fn_006e0520_owner*)0);
	}
}

// HYPOTHESIS: the original's scoped lock, as fn_006e0530_lock but with an unsigned count that
// fn_unlock tests.
class fn_006e0de0_lock
{
public:
	fn_006e0de0_lock(CRITICAL_SECTION* section) : mSection(section), mCount(0) { fn_lock(); }
	~fn_006e0de0_lock()
	{
		while (mCount > 0) {
			::LeaveCriticalSection(mSection);
			mCount--;
		}
	}
	void fn_lock()
	{
		::EnterCriticalSection(mSection);
		mCount++;
	}
	void fn_unlock()
	{
		if (mCount > 0) {
			::LeaveCriticalSection(mSection);
			mCount--;
		}
	}

	CRITICAL_SECTION* mSection;
	unsigned int mCount;
};

// fn_006e0aa0_section is in unsorted/fn_006e0aa0_section.h.

#define WONAPI_THREAD_DESTRUCTOR_BODIES	// MATCH-ONLY: this unit emits ~Event (0x006e0b50)
#include "unsorted/WONAPI__Thread.h"

typedef std::list<fn_006e0cd0_ref> fn_006e0cd0_list;

// MATCH-ONLY: the list iterator's step the original shares (0x006e3ce0), by list<tThread*>'s name;
// declared as a specialization, so that VC6 calls it.
class tThread;
typedef std::list<tThread*> fn_006e3ce0_list;
template<> fn_006e3ce0_list::iterator fn_006e3ce0_list::iterator::operator++(int);

// MATCH-ONLY: the library's destructor of the list, with the step and the erase (0x006e3750) by the
// names their addresses have.
typedef std::list<tObject_005d6a66>::iterator fn_006e3750_iterator;
template<> inline fn_006e0cd0_list::~list()
{
	// MATCH-ONLY: the step through a pointer, because VC6 expands a plain call; its hidden argument is
	// written out.
	typedef fn_006e3750_iterator* (fn_006e3ce0_list::iterator::*tStep)(fn_006e3750_iterator* result, int);
	tStep step = (tStep)(fn_006e3ce0_list::iterator (fn_006e3ce0_list::iterator::*)(int))&fn_006e3ce0_list::iterator::operator++;
	iterator _F = begin(), _L = end();
	while (_F != _L) {
		fn_006e3750_iterator before;
		((tObject_006e3640*)this)->FUN_006e3750(*(((fn_006e3ce0_list::iterator&)_F).*step)(&before, 0));
	}
	_Freenode(_Head);
	_Head = 0, _Size = 0;
}

// MATCH-ONLY: the list's node maker (0x006d2bc0) and element copy (0x006d4130) are folded with
// those of other lists. 0x006e0cd0 adds its element through the list whose name the symbol table
// has for the first. That list is a specialization that only declares _Buynode, so that the unit
// has no body to expand; insert and push_back are the library's.
template<class T> class tCallback;
namespace std
{
template<> inline void _Construct(tCallback<long>** _P, tCallback<long>* const& _V)
{
	fn_006d4130((fn_006d3b10_tree::value_type*)_P, *(const fn_006d3b10_tree::value_type*)&_V);
}

template<> class list<tCallback<long>*, allocator<tCallback<long>*> >
{
protected:
	struct _Node;
	typedef _Node* _Nodeptr;
	struct _Node
	{
		_Nodeptr _Next, _Prev;
		tCallback<long>* _Value;
	};
	struct _Acc
	{
		static _Nodeptr& _Next(_Nodeptr _P) { return (_P->_Next); }
		static _Nodeptr& _Prev(_Nodeptr _P) { return (_P->_Prev); }
		static tCallback<long>*& _Value(_Nodeptr _P) { return (_P->_Value); }
	};

public:
	class iterator
	{
	public:
		iterator(_Nodeptr _P) : _Ptr(_P) {}
		_Nodeptr _Mynode() const { return (_Ptr); }

	protected:
		_Nodeptr _Ptr;
	};
	iterator end() { return (iterator(_Head)); }
	iterator insert(iterator _P, tCallback<long>* const& _X)
	{
		_Nodeptr _S = _P._Mynode();
		_Acc::_Prev(_S) = _Buynode(_S, _Acc::_Prev(_S));
		_S = _Acc::_Prev(_S);
		_Acc::_Next(_Acc::_Prev(_S)) = _S;
		allocator.construct(&_Acc::_Value(_S), _X);
		++_Size;
		return (iterator(_S));
	}
	void push_back(tCallback<long>* const& _X) { insert(end(), _X); }

protected:
	_Nodeptr _Buynode(_Nodeptr _Narg, _Nodeptr _Parg);	// 0x006d2bc0

	std::allocator<tCallback<long>*> allocator;
	_Nodeptr _Head;
	size_t _Size;
};
}

// Name from the exe's RTTI. The operations that wait to be run: 0x006e0cd0 adds one, 0x006e0de0
// waits for them and runs them.
// HYPOTHESIS: the members' types, from their use here.
namespace WONAPI { class AsyncOpContainer
	{
	public:
		AsyncOpContainer();	// 0x006e0aa0
		virtual ~AsyncOpContainer();	// 0x006e0b90
		void fn_006e0cd0(fn_006e0520_owner* object);
		void fn_006e0de0(DWORD timeout);
		// MATCH-ONLY: 0x006e0fb0 is claimed with a pointer parameter; it passes the timeout on.
		void fn_006e0de0(fn_006e0520_owner* timeout) { fn_006e0de0(reinterpret_cast<DWORD>(timeout)); }

	private:
		fn_006e0aa0_section mSection;
		Event mEvent;
		fn_006e0cd0_list mOps;
		fn_006e0cd0_ref mCurrent;	// the operation being run
	};
}

typedef WONAPI::AsyncOpContainer fn_006e0cd0_owner;	// the name the functions below use

extern fn_006e0cd0_owner* g_00c7ef58;

// FUNCTION: STARFLEETOP 0x006e0aa0
WONAPI::AsyncOpContainer::AsyncOpContainer()
{
	mCurrent.fn_006e0700_ref::operator=((fn_006e0520_owner*)0);
}

// Ends the operations that still wait: one that is still running is ended with 0x186a2 first.
// FUNCTION: STARFLEETOP 0x006e0b70
// FUNCTION: STARFLEETOP 0x006e0b90
WONAPI::AsyncOpContainer::~AsyncOpContainer()
{
	while (mOps.size() != 0) {
		((fn_006e7f40_ref&)mCurrent).set(mOps.front().mPtr);
		// MATCH-ONLY: the library's pop_front, with the erase by the name its address has.
		tObject_006e3640* ops = (tObject_006e3640*)&mOps;
		ops->FUN_006e3750(ops->mList.begin());
		if (mCurrent.mPtr->m30 == 0x186a0)
			mCurrent.mPtr->fn_006e0520();
		mCurrent.mPtr->fn_006e05d0();
	}
}

// FUNCTION: STARFLEETOP 0x006e0cd0
void WONAPI::AsyncOpContainer::fn_006e0cd0(fn_006e0520_owner* object)
{
	fn_006e0de0_lock lock(&mSection.mSection);
	if (object == mCurrent.get())
		return;
	((std::list<tCallback<long>*>&)mOps).push_back((tCallback<long>* const&)fn_006e0cd0_ref(object));
	if (mOps.size() == 1)
		::SetEvent(mEvent.m_handle);
}

// FUNCTION: STARFLEETOP 0x006e0de0
void WONAPI::AsyncOpContainer::fn_006e0de0(DWORD timeout)
{
	fn_006e0de0_lock lock(&mSection.mSection);
	if (mOps.size() == 0) {
		lock.fn_unlock();
		::WaitForSingleObject(mEvent.m_handle, timeout);
		lock.fn_lock();
	}
	while (mOps.size() != 0) {
		// MATCH-ONLY: the assignment and the list's erase by the names their addresses have.
		((fn_006e7f40_ref&)mCurrent).fn_006e7f40(mOps.front().mPtr);
		fn_006e0cd0_list::iterator first = mOps.begin();
		((tObject_006e3640*)&mOps)->FUN_006e3750((std::list<tObject_005d6a66>::iterator&)first);
		lock.fn_unlock();
		if (mCurrent.mPtr->m30 == 0x186a0)
			mCurrent.mPtr->fn_006e0700();
		if (mCurrent.mPtr->m34)
			mCurrent.mPtr->fn_006e05d0();
		lock.fn_lock();
	}
	mCurrent.fn_006e0700_ref::operator=((fn_006e0520_owner*)0);
}

// FUNCTION: STARFLEETOP 0x006e0f00
void fn_006e0f00()
{
	g_00c7ef58 = new fn_006e0cd0_owner;
}

// FUNCTION: STARFLEETOP 0x006e0f70
void fn_006e0f70()
{
	delete g_00c7ef58;
	g_00c7ef58 = 0;
}

// FUNCTION: STARFLEETOP 0x006e0f90
void fn_006e0f90(fn_006e0520_owner* object)
{
	g_00c7ef58->fn_006e0cd0(object);
}

// HYPOTHESIS: the argument has the same type as in 0x006e0f90
// FUNCTION: STARFLEETOP 0x006e0fb0
void fn_006e0fb0(fn_006e0520_owner* object)
{
	g_00c7ef58->fn_006e0de0(object);
}

#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_006e1280_table.h"
#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_005d6a66_value.h"
#define FN_006E3CA0_PAIR_DESTRUCTOR	// MATCH-ONLY: 0x006e2bd0 builds one as a temporary
#include "unsorted/fn_006e3ca0_pair.h"

// The counted pointer whose copy constructor (0x006dbaf0) is defined in unsorted/fn_006DB000.cpp.
// MATCH-ONLY: a specialization that only declares, so that this unit emits no copy of it.
#include "unsorted/fn_006dbaf0_Value.h"












// HYPOTHESIS: the value of the table's second tree, fn_005d9441_tree::value_type, with the copy of
// its key and its destructor (0x005d6a66) out of line.
class fn_006e0fd0_value
{
public:
	fn_006e0fd0_value(const fn_006e0cd0_ref& object, const fn_0060ac82_tree::iterator& where)
		: first((const WONAPI::SmartPtr< fn_006dbaf0_Value >&)object), second(where) {}
	~fn_006e0fd0_value() { ((fn_005d6a66_value*)this)->fn_005d6a66(); }

	WONAPI::SmartPtr< fn_006dbaf0_Value > first;
	fn_0060ac82_tree::iterator second;
};

// The library's map::insert around the second tree's.
inline fn_006724f0_pair fn_006e0fd0_insert(fn_005d9441_tree& tree, const fn_006e0fd0_value& value)
{
	fn_005d9441_tree::_Pairib _Ans = tree.FUN_006e3f40((const fn_005d9441_tree::value_type&)value);
	return (fn_006724f0_pair((const fn_006dc5c0_tree::iterator&)_Ans.first, _Ans.second));
}

// Notes in an object's node where its timer is.
// MATCH-ONLY: a function with the place by value: VC6 then reads the node after the timer's insert,
// as the original does, and still keeps the constant 1 of 0x006e0fd0 in a register.
inline void fn_006e0fd0_link(const fn_005d9441_tree::iterator& object, fn_0060ac82_tree::iterator timer)
{
	object._Ptr->_Value.second = timer;
}

// Puts an operation into the table under its time, as 0x006e38a0 does.
// MATCH-ONLY: the first tree's find by the name it is claimed with.
inline void fn_006e1280_table::fn_insert(const unsigned long& time, const fn_006e0cd0_ref& object)
{
	fn_006d3290_tree& timers = (fn_006d3290_tree&)mTimers;
	fn_006d3290_tree::iterator where = timers.fn_006d3a60(time);
	if (m28 || where == timers.end()) {
		fn_006724f0_pair result = fn_006e0fd0_insert(m14, fn_006e0fd0_value(object, mTimers.end()));
		if (result.second) {
			fn_005d9441_tree::iterator& link = (fn_005d9441_tree::iterator&)result.first;
			fn_006e3ca0_pair* entry = new fn_006e3ca0_pair(object, (const unsigned long&)link);
			fn_006e0fd0_link(link, mTimers.FUN_006e39e0((fn_0060ac82_tree::iterator&)where, fn_0060ac82_tree::node::value(time, (tObject_006dbc40*)entry)));
		}
	}
}

// FUNCTION: STARFLEETOP 0x006e0fd0
fn_006e0520_owner* fn_006e1280_owner::fn_006e0fd0(fn_006e0520_owner* object, unsigned long time)
{
	fn_006e0530_lock lock(&mSection);
	((fn_006e1280_table&)m18).fn_insert(time, fn_006e0cd0_ref(object));
	return object;
}

// 0x006e2bd0 stands in this unit, not in fn_006E2000.cpp: the original keeps a value in edx across
// its call of 0x006e04e0, which VC6 does only when it has compiled that function's body before.
#define FN_006CDDE0_NOTHROW	// MATCH-ONLY: the original keeps no unwind state for the lock's last call
#include "unsorted/fn_006cdde0_owner.h"
#include "unsorted/fn_006e45b0_tree.h"
#include "unsorted/WONAPI__TimerThread.h"

// HYPOTHESIS: the lock of the functions above, with its destructor (0x006cdde0) out of line.
class fn_006e2bd0_lock
{
public:
	fn_006e2bd0_lock(CRITICAL_SECTION* section)
	{
		mSection = section;
		::EnterCriticalSection(mSection);
		mCount = 1;
	}
	~fn_006e2bd0_lock() { ((fn_006cdde0_owner*)this)->fn_006cdde0(); }

	CRITICAL_SECTION* mSection;
	unsigned int mCount;
};

// HYPOTHESIS: the counted pointer to an operation, with its release (0x0046de63) out of line.
class fn_006e2bd0_ref : public fn_006e0700_ref
{
public:
	fn_006e2bd0_ref(fn_006e0520_owner* object) { mPtr = object ? object->fn_addref() : 0; }
	~fn_006e2bd0_ref()
	{
		if (mPtr)
			((fn_0046de63_Object*)mPtr)->fn_0046de63();
	}
};

// HYPOTHESIS: the value of the first tree, fn_0060ac82_tree::node::value, whose constructor
// (0x006e3ba0) is called out of line here.
struct fn_006e3ba0_value
{
	fn_006e3ba0_value(const unsigned long& _V1, tObject_006dbc40* const& _V2);

	unsigned long first;
	tObject_006dbc40* second;
};

// The library's map::insert around the second tree's, for a value with the constructor out of line.
inline fn_006724f0_pair fn_006e2bd0_insert(fn_005d9441_tree& tree, const fn_006e3ca0_pair& value)
{
	fn_005d9441_tree::_Pairib _Ans = tree.FUN_006e3f40((const fn_005d9441_tree::value_type&)value);
	return (fn_006724f0_pair((const fn_006dc5c0_tree::iterator&)_Ans.first, _Ans.second));
}

// The timer thread's tables have the insert of fn_006e1280_table::fn_insert.
// MATCH-ONLY: written twice: 0x006e2bd0 expands the map's insert the first time and calls it
// (0x006e3bc0) the second, and takes the second time by value.
inline void fn_006e28e0_object::fn_insert( const unsigned long& time, const fn_006e0700_ref& object )
{
	fn_006d3290_tree& timers = (fn_006d3290_tree&)m00;
	fn_006d3290_tree::iterator where = timers.fn_006d3a60(time);
	if (m28 || where == timers.end()) {
		fn_006724f0_pair result = fn_006e2bd0_insert((fn_005d9441_tree&)m14, fn_006e3ca0_pair(object, (const unsigned long&)m00.end()));
		if (result.second) {
			fn_005d9441_tree::iterator& link = (fn_005d9441_tree::iterator&)result.first;
			fn_006e3ca0_pair* entry = new fn_006e3ca0_pair(object, (const unsigned long&)link);
			fn_006e0fd0_link(link, ((fn_0060ac82_tree&)m00).FUN_006e39e0((fn_0060ac82_tree::iterator&)where, (const fn_0060ac82_tree::node::value&)fn_006e3ba0_value(time, (tObject_006dbc40*)entry)));
		}
	}
}

inline void fn_006e28e0_object::fn_insert_value( unsigned long time, const fn_006e0700_ref& object )
{
	fn_006d3290_tree& timers = (fn_006d3290_tree&)m00;
	fn_006d3290_tree::iterator where = timers.fn_006d3a60(time);
	if (m28 || where == timers.end()) {
		fn_005d9441_tree::_Pairib result = ((fn_006e45b0_tree&)m14).FUN_006e3bc0((const fn_005d9441_tree::value_type&)fn_006e3ca0_pair(object, (const unsigned long&)m00.end()));
		if (result.second) {
			fn_005d9441_tree::iterator& link = result.first;
			fn_006e3ca0_pair* entry = new fn_006e3ca0_pair(object, (const unsigned long&)link);
			fn_006e0fd0_link(link, ((fn_0060ac82_tree&)m00).FUN_006e39e0((fn_0060ac82_tree::iterator&)where, (const fn_0060ac82_tree::node::value&)fn_006e3ba0_value(time, (tObject_006dbc40*)entry)));
		}
	}
}

// Adds an operation's timer: to m5c when the tick count wraps before its time, to m30 otherwise.
// HYPOTHESIS: not exact in the stack slots only: the instructions and registers are the original's,
// but VC6 here gives a temporary pair and the tree's value a slot each, where the original has them
// share one (0x30 bytes of locals, the original 0x2c). Same slots with early returns, with the
// inserts as members of the trees, with the callees declared throw(), and with the times and the
// references named; other forms of the last insert move the slots but read its result differently.
// FUNCTION: STARFLEETOP 0x006e2bd0
void WONAPI::TimerThread::fn_006e2bd0( fn_006e0520_owner* owner, DWORD time )
{
	fn_006e2bd0_lock lock(&m18.m00);
	DWORD now = ::GetTickCount();
	DWORD left = 0xffffffff - now;
	owner->fn_006e04e0(1);
	if (time > left) {
		DWORD rest = time - left;
		m5c.fn_insert(rest, fn_006e2bd0_ref(owner));
	} else
		m30.fn_insert_value(now + time, fn_006e2bd0_ref(owner));
	fn_vfunction2();
}
