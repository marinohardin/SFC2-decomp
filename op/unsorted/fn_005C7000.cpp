// Unit:      unsorted/fn_005C7000.cpp
// Functions: 0x005c7088 to 0x005c75f8, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the tree's key type; 0x00715c00 is its ordering, its members are not recovered.
struct fn_00715c00_key
{
	bool fn_00715c00(const fn_00715c00_key &_X) const;
};

// HYPOTHESIS: the tree insert(_V) of unsorted/fn_005BC000.cpp's fn_005bc5a0_tree, for another
// instance; fn_005c73b9 is its _Insert(_X, _Y, _V).
struct fn_005c7369_node;

struct fn_005c72c4_tree
{
	struct node
	{
		node *_Left;
		node *_Parent;
		node *_Right;
		fn_00715c00_key _Value;
	};
	class iterator
	{
	public:
		iterator() {}
		iterator(node *_P) : _Ptr(_P) {}
		// HYPOTHESIS: the iterator's decrement.
		void fn_005c7503();
		iterator &operator--() { fn_005c7503(); return (*this); }
		bool operator==(const iterator &_X) const { return (_Ptr == _X._Ptr); }
		node *_Ptr;
	};
	struct _Pairib
	{
		_Pairib(const iterator &_V1, const bool &_V2) : first(_V1), second(_V2) {}
		iterator first;
		bool second;
	};

	char m00[0x4];
	node *_Head;
	node *_Nil;
	bool _Multi;
	unsigned int _Size;

	iterator begin() { return (iterator(_Head->_Left)); }
	iterator fn_005c73b9(node *_X, node *_Y, const fn_00715c00_key &_V);
	_Pairib fn_005c72c4(const fn_00715c00_key &_V);
	// HYPOTHESIS: _Init(), with a nil node per tree.
	void fn_005c7369();
	// HYPOTHESIS: 0x00556fd0 and 0x00558526 are the tree's left and right rotations.
	void fn_00556fd0(fn_005c7369_node *_X);
	void fn_00558526(fn_005c7369_node *_X);
};

#include "unsorted/fn_005c5e5a_owner.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest.h"
#include "unsorted/fn_00727690_objm30.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_005C68CE.cpp; the header cannot define them while
// unsorted/tClientCharacter.cpp claims their out-of-line copies (0x00429a18, 0x004297fa).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The original sets no unwind state before the guard's release, so the compiler knew Leave cannot
// throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// HYPOTHESIS: stores what the turn request is answered to (the address at +0x164, assigned by
// 0x00716ff0) and the word after it; the argument types are not recovered.
// FUNCTION: STARFLEETOP 0x005c7088
void fn_005c5e5a_target::fn_005c7088( int param_1, int param_2 )
{
	tOptex::tGuard guard( &m_b8 );
	m_160 = true;
	m_161 = false;
	m_15c = 0;
	// MATCH-ONLY: 0x00716ff0, the address's assignment as far as known, under the one declaration
	// it has.
	reinterpret_cast<fn_00727690_objm30*>( &m_164 )->fn_00716ff0( param_1 );
	m_1ac = param_2;
}

// FUNCTION: STARFLEETOP 0x005c70f2
void fn_005c5e5a_target::fn_005c70f2( int param_1, int param_2 )
{
	fn_005c6ffb( true );
	fn_005c7088( param_1, param_2 );
	nStoredProcedureArguments::tTurnRequest request( m_ac, 1 );
	m_cc->fn_00714020( m_d0.Get(), 3, &request );
}

#include "unsorted/nSwitch__tUniqueName.h"

#include <new>
#include <utility>
#include "unsorted/fn_005c6e0f_entry.h"
#include "unsorted/fn_005c764f_Tree.h"

// HYPOTHESIS: the library map's operator[], from a relay's name to its entry.
// MATCH-ONLY: the casts name the tree's insert (0x005c72c4) by the one symbol it has.
// FUNCTION: STARFLEETOP 0x005c7187
fn_005c6e0f_entry& fn_005c764f_Tree::fn_005c7187(const nSwitch::tUniqueName& key)
{
	typedef std::pair<const nSwitch::tUniqueName, fn_005c6e0f_entry> value_type;
	fn_005c72c4_tree::_Pairib result = ((fn_005c72c4_tree*)this)->fn_005c72c4(
		*(const fn_00715c00_key*)&value_type(key, fn_005c6e0f_entry()));
	return ((value_type*)&result.first._Ptr->_Value)->second;
}

// HYPOTHESIS: the member at +0x30, by its destructor's address only.
class fn_005c6e0f_object
{
public:
	~fn_005c6e0f_object();
};

// HYPOTHESIS: a tUniqueName that adds one member with a destructor.
class fn_005c7214_object : public nSwitch::tUniqueName
{
public:
	fn_005c6e0f_object field_30;
};

// The implicit destructor: the original's stores no vtable.
// FUNCTION: STARFLEETOP 0x005c7214 ??1fn_005c7214_object@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_005c7214(fn_005c7214_object* p)
{
	p->fn_005c7214_object::~fn_005c7214_object();
}

#include "unsorted/fn_005c764f_Tree.h"

// HYPOTHESIS: the tree's _Min, the leftmost node under _P; the nil flag is at +0x75.
inline fn_005c764f_Node *fn_005c7249_Min(fn_005c764f_Node *_P)
{
	while (!*((char *)_P->left + 0x75))
		_P = _P->left;
	return (_P);
}

// HYPOTHESIS: the increment of the iterator of the tree of 0x005c764f.
// FUNCTION: STARFLEETOP 0x005c7249
void fn_005c764f_Tree::iterator::fn_005c7249()
{
	if (!*((char *)ptr->right + 0x75))
		ptr = fn_005c7249_Min(ptr->right);
	else
	{
		fn_005c764f_Node *_P;
		while (ptr == (_P = ptr->parent)->right)
			ptr = _P;
		if (ptr->right != _P)
			ptr = _P;
	}
}

template <class tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// MATCH-ONLY: the cast picks the constructor from a pointer, which the original inlines; the
// smart pointer's copy constructor is claimed out of line (0x0054ad3e).
// FUNCTION: STARFLEETOP 0x005c727b
fn_005c6e0f_entry::fn_005c6e0f_entry( const fn_005c6e0f_entry& other )
	: name( other.name ),
	  address( static_cast<nSwitch::tAddress*>( other.address ) ),
	  field_34( other.field_34 )
{
}

// FUNCTION: STARFLEETOP 0x005c72c4
fn_005c72c4_tree::_Pairib fn_005c72c4_tree::fn_005c72c4(const fn_00715c00_key &_V)
{
	node *_X = _Head->_Parent;
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
		{_Y = _X;
		_Ans = _V.fn_00715c00(_X->_Value);
		_X = _Ans ? _X->_Left : _X->_Right; }
	if (_Multi)
		return (_Pairib(fn_005c73b9(_X, _Y, _V), true));
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(fn_005c73b9(_X, _Y, _V), true));
	else
		--_P;
	if (_P._Ptr->_Value.fn_00715c00(_V))
		return (_Pairib(fn_005c73b9(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the whole node of that tree: 0x78 bytes, the colour at +0x74, the nil flag at +0x75.
struct fn_005c7369_node
{
	fn_005c7369_node *_Left;
	fn_005c7369_node *_Parent;
	fn_005c7369_node *_Right;
	char m0c[0x68];
	char _Color;
	char _Isnil;
};

// HYPOTHESIS: the library's _Buynode(parent, colour) of that tree.
inline fn_005c7369_node *fn_005c7369_Buynode(fn_005c7369_node *_Parg, char _Carg)
{
	fn_005c7369_node *_S = (fn_005c7369_node *)operator new(sizeof (fn_005c7369_node));
	_S->_Parent = _Parg;
	_S->_Color = _Carg;
	_S->_Isnil = 0;
	return (_S);
}

// FUNCTION: STARFLEETOP 0x005c7369
void fn_005c72c4_tree::fn_005c7369()
{
#define FN_NIL ((fn_005c7369_node *&)_Nil)
#define FN_HEAD ((fn_005c7369_node *&)_Head)
	FN_NIL = fn_005c7369_Buynode(0, 1);
	FN_NIL->_Isnil = 1;
	FN_NIL->_Left = 0, FN_NIL->_Right = 0;
	FN_HEAD = fn_005c7369_Buynode(FN_NIL, 0);
	FN_HEAD->_Left = FN_HEAD, FN_HEAD->_Right = FN_HEAD;
	_Size = 0;
#undef FN_NIL
#undef FN_HEAD
}

// HYPOTHESIS: constructs a node's value; its type is not recovered.
void fn_005c7598(fn_00715c00_key *_P, const fn_00715c00_key &_V);

// HYPOTHESIS: the tree's _Insert.
// FUNCTION: STARFLEETOP 0x005c73b9
fn_005c72c4_tree::iterator fn_005c72c4_tree::fn_005c73b9(node *_X, node *_Y, const fn_00715c00_key &_V)
{
	fn_005c7369_node *&x = (fn_005c7369_node *&)_X;
	fn_005c7369_node *&y = (fn_005c7369_node *&)_Y;
#define FN_NIL ((fn_005c7369_node *)_Nil)
#define FN_HEAD ((fn_005c7369_node *)_Head)
	fn_005c7369_node *z = (fn_005c7369_node *)operator new(sizeof (fn_005c7369_node));
	z->_Color = 0;
	z->_Isnil = 0;
	z->_Parent = y;
	z->_Left = FN_NIL;
	z->_Right = FN_NIL;
	fn_005c7598((fn_00715c00_key *)z->m0c, _V);
	++_Size;
	if (y == FN_HEAD || x != FN_NIL || _V.fn_00715c00(*(const fn_00715c00_key *)y->m0c))
	{
		y->_Left = z;
		if (y == FN_HEAD)
		{
			FN_HEAD->_Parent = z;
			FN_HEAD->_Right = z;
		}
		else if (y == FN_HEAD->_Left)
			FN_HEAD->_Left = z;
	}
	else
	{
		y->_Right = z;
		if (y == FN_HEAD->_Right)
			FN_HEAD->_Right = z;
	}
	for (x = z; x != FN_HEAD->_Parent && x->_Parent->_Color == 0; )
		if (x->_Parent == x->_Parent->_Parent->_Left)
		{
			y = x->_Parent->_Parent->_Right;
			if (y->_Color == 0)
			{
				x->_Parent->_Color = 1;
				y->_Color = 1;
				x->_Parent->_Parent->_Color = 0;
				x = x->_Parent->_Parent;
			}
			else
			{
				if (x == x->_Parent->_Right)
				{
					x = x->_Parent;
					fn_00556fd0(x);
				}
				x->_Parent->_Color = 1;
				x->_Parent->_Parent->_Color = 0;
				fn_00558526(x->_Parent->_Parent);
			}
		}
		else
		{
			y = x->_Parent->_Parent->_Left;
			if (y->_Color == 0)
			{
				x->_Parent->_Color = 1;
				y->_Color = 1;
				x->_Parent->_Parent->_Color = 0;
				x = x->_Parent->_Parent;
			}
			else
			{
				if (x == x->_Parent->_Left)
				{
					x = x->_Parent;
					fn_00558526(x);
				}
				x->_Parent->_Color = 1;
				x->_Parent->_Parent->_Color = 0;
				fn_00556fd0(x->_Parent->_Parent);
			}
		}
	FN_HEAD->_Parent->_Color = 1;
	return iterator((node *)z);
#undef FN_NIL
#undef FN_HEAD
}

// HYPOTHESIS: the tree's _Max, the rightmost node under _P.
inline fn_005c7369_node *fn_005c7503_Max(fn_005c7369_node *_P)
{
	while (!_P->_Right->_Isnil)
		_P = _P->_Right;
	return (_P);
}

// FUNCTION: STARFLEETOP 0x005c7503
void fn_005c72c4_tree::iterator::fn_005c7503()
{
#define FN_PTR ((fn_005c7369_node *&)_Ptr)
	if (FN_PTR->_Color == 0 && FN_PTR->_Parent->_Parent == FN_PTR)
		FN_PTR = FN_PTR->_Right;
	else if (!FN_PTR->_Left->_Isnil)
		FN_PTR = fn_005c7503_Max(FN_PTR->_Left);
	else
	{
		fn_005c7369_node *_P;
		while (FN_PTR == (_P = FN_PTR->_Parent)->_Left)
			FN_PTR = _P;
		FN_PTR = _P;
	}
#undef FN_PTR
}

#include "Common/Thread/Optex.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005C8700.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

#include "unsorted/fn_005c75f8_Object.h"

// MATCH-ONLY: exists only to make this unit emit the header's inline destructor (0x005c753e);
// not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_005c753e(fn_005c75f8_Object* p)
{
	p->~fn_005c75f8_Object();
}
#pragma inline_depth()

// MATCH-ONLY: the cast below names the folded Done (0x005f4352) by its one symbol, declared in
// unsorted/tAccessPointer_0060422e.h; empty lines keep the line numbers.
#include "unsorted/tAccessPointer_0060422e.h"





// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_005c756d
{
public:
	tOptex	field_00;
	~tAccessPointer_005c756d();
};

// FUNCTION: STARFLEETOP 0x005c756d
tAccessPointer_005c756d::~tAccessPointer_005c756d()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the library's _Construct for the map's value, under the placeholder the tree's
// _Insert calls it by.
// FUNCTION: STARFLEETOP 0x005c7598
void fn_005c7598(fn_00715c00_key *_P, const fn_00715c00_key &_V)
{
	typedef std::pair<const nSwitch::tUniqueName, fn_005c6e0f_entry> value_type;
	new ((void*)_P) value_type(*(const value_type*)&_V);
}

#include "Common/MemberCallback.h"
#include "unsorted/tMetaClientChatCtlrC.h"

// FUNCTION: STARFLEETOP 0x005c75dc
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member. It calls tCallback's destructor, the body the original keeps
// for this class's own.
template<> tMemberCallback<tMetaClientChatCtlrC, unsigned long>* tMemberCallback<tMetaClientChatCtlrC, unsigned long>::scalar_deleting_destructor( unsigned char flags )
{
	this->tCallback<unsigned long>::~tCallback<unsigned long>();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// HYPOTHESIS: the pointee, by its destructor's address only.
class fn_005c764a_object
{
public:
	~fn_005c764a_object();
};

// FUNCTION: STARFLEETOP 0x005c75f8
void fn_005c75f8_Object::fn_005c75f8()
{
	field_04.Enter();
	if( field_00 )
	{
		delete (fn_005c764a_object*)field_00;
		field_00 = 0;
	}
	field_04.Leave();
}
