// Unit:      unsorted/fn_00599000.cpp
// Functions: 0x0059918c to 0x00599fee, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>

#include "unsorted/fn_00599c87_tree.h"
// The tree is in unsorted/fn_00599c87_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_0059a137_Iterator.h"
#include "unsorted/fn_0059a172_Object.h"
#include "unsorted/fn_0059a3cf_elem.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0057a96e_info.h"
#include "unsorted/fn_0059a17e_object.h"
#include "unsorted/fn_005d8703_ptr.h"
#include "unsorted/fn_00717300_owner.h"
#include "unsorted/nStoredProcedureArguments__tDisconnectAuthenticatedClient.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_005d27f1.h"













































#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_004d2143_tree.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/tObject_004cf9b3.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tCharacterCtlrS.h"
#include "unsorted/tCharacterRelayS.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tServCharacter.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x0059918c
fn_0059918c_entry::fn_0059918c_entry() :
	m04(),
	m44()
{
}

// FUNCTION: STARFLEETOP 0x005991db ??1fn_0059918c_entry@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00599224
fn_0059918c_entry& fn_0059918c_entry::fn_00599224( const fn_0059918c_entry& other )
{
	m00 = other.m00;
	m04 = other.m04;
	((fn_00715500_Object*)&m14)->fn_00715500( (int32u)&other.m14 );
	m44 = other.m44;
	m54 = other.m54;
	return *this;
}

// tClientCharacter.h declares the character it copies from as tObject_00543551, hence the cast.
// FUNCTION: STARFLEETOP 0x00599271
void tCharacterCtlrS::fn_00599271( const std::vector<tServCharacter>& characters, int32 result )
{
	tOptex::tGuard guard( &field_08 );

	for( std::vector<tServCharacter>::const_iterator i = characters.begin(); i != characters.end(); ++i )
	{
		tClientCharacter character( (const tObject_00543551*)i );
		fn_005992f5( character, result );
	}
	guard.Leave();
}

// fn_0042a480_object is the placeholder class unsorted/fn_0042A000.cpp gives tClientCharacter,
// hence the casts.
// FUNCTION: STARFLEETOP 0x005992f5
void tCharacterCtlrS::fn_005992f5( const tClientCharacter& character, int32 result )
{
	fn_0059918c_entry entry;
	if( fn_0059987a( ( (fn_0042a480_object&)character ).FUN_0042a99a(), entry ) && !entry.m54 )
	{
		if( result == 0 )
		{
			entry.m54 = true;
			fn_00599938( ( (fn_0042a480_object&)character ).FUN_0042a99a(), entry );

			tNotifierAgent agent;
			agent.fn_005cbabd( ( (fn_0042a480_object&)character ).FUN_0042a9ba() );
			agent.fn_005cbfb0();
		}
		field_198->fn_0059b49e( entry.m14, character, result );
		if( result == 0 )
		{
			fn_005999ee( "Logged On", character );
			++field_324;
		}
	}
}

// The name's getter is claimed on fn_005430ad_owner, and tClientCharacter.h declares the character
// it copies from as tObject_00543551, hence the casts.
// FUNCTION: STARFLEETOP 0x0059942a
void tCharacterCtlrS::fn_0059942a( std::vector<tServCharacter>& characters )
{
	tOptex::tGuard guard( &field_08 );

	for( std::vector<tServCharacter>::iterator i = characters.begin(); i != characters.end(); ++i )
	{
		fn_0059918c_entry entry;
		if( fn_0059987a( ( (const fn_005430ad_owner*)i )->fn_005433a7(), entry ) && entry.m54 )
		{
			entry.m54 = false;
			fn_00599938( ( (const fn_005430ad_owner*)i )->fn_005433a7(), entry );

			tNotifierAgent agent;
			agent.fn_005cbb0c( i->GetID() );
			agent.fn_005cbfb0();
			fn_005999ee( "Logged Off", (const tObject_00543551*)i );
			field_324--;
		}
	}
	guard.Leave();
}

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8, claimed in tClientCharacter.cpp); with throw() no unwind state is set before the call.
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

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release in the last two functions, so the compiler knew Leave cannot throw; here that takes
// the throw().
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

typedef tSingleAccessWrapper< std::vector< int > > tVectorWrapper;

// Defined in unsorted/fn_0042C000.cpp, unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp and
// unsorted/fn_005D8000.cpp.
template<> tVectorWrapper::iPtr tVectorWrapper::Lock();
template<> int& tAccessPointer< int, int >::operator*();
template<> tRefCount* tSmartPtr< tRefCount >::operator=( tRefCount* pPtr );

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/tCharacterCtlrS.cpp does.
template<> inline tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// MATCH-ONLY: the original's smart pointer constructors are inline (SmartPtr.h only declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// MATCH-ONLY: the original calls ~tGuard (0x00429a18) out of line in 0x005995c8 and expands it in
// the functions above, which need its body in view. Each level here adds one to the depth of the
// expansion, so that ~tGuard lies past the compiler's limit of eight.
template< int tnDepth >
class fn_005995c8_level : public fn_005995c8_level< tnDepth - 1 >
{
};

template<>
class fn_005995c8_level< 0 > : public tOptex::tGuard
{
};

// MATCH-ONLY: tOptex::tGuard, whose constructor 0x005995c8 calls out of line (0x0042a0e4); Optex.h
// defines it inline and VC6 would expand it here.
class fn_005995c8_guard : public fn_005995c8_level< 5 >
{
public:
	fn_005995c8_guard( tOptex* optex );
};

// MATCH-ONLY: the SDK's tAccessPointer::operator->, which 0x005995c8 expands. VC6 expands a
// function that holds a guard only for __forceinline, as in unsorted/tServCharacter.cpp.
class fn_005995c8_pointer : public tVectorWrapper::iPtr
{
public:
	__forceinline fn_00599c87_tree* operator->()
	{
		fn_005995c8_guard lock( &fAccess );
		return (fn_00599c87_tree*)fPointer;
	}
};

// HYPOTHESIS: the status's values: 0 connects the character's address, 1 loses it.
// MATCH-ONLY: the casts name the folded or separately claimed callees by their one symbol.
// HYPOTHESIS: every byte agrees; what the harness counts as different is two callees' names:
// ~tGuard (0x00429a18), which a fuzzy library match in its evidence gives to another class, and the
// destructor of the smart pointer fn_00714190 returns (0x005d8703), whose class is not recovered.
// FUNCTION: STARFLEETOP 0x005995c8
void tCharacterCtlrS::fn_005995c8( fn_0057a96e_info info )
{
	if( field_320 > 0 )
		field_320--;

	nSwitch::tAddress* address = (nSwitch::tAddress*)info.field_0.Get();
	if( address != NULL && address->fn_00717a90() )
	{
		switch( info.field_4 )
		{
		case 0:
			{
				tVectorWrapper::iPtr addresses = ( (tVectorWrapper&)field_304 ).Lock();
				fn_00599c87_tree::iterator it;
				( (tObject_004cf9b3*)( (fn_005995c8_pointer&)addresses ).operator->() )->fn_00599af1(
					(tListIterator_004cf9b3*)&it, (char* const&)tConstSmartPtr< nSwitch::tAddress >( address ) );
				if( it != ( (fn_005995c8_pointer&)addresses )->end() )
				{
					if( ( (fn_00717300_owner*)address )->fn_00717300() != 0 )
					{
						fn_005d8703_ptr connection;
						(tSmartPtr< tRefCount >&)connection = nSwitch::tSwitch::fn_00713b20()->fn_00714190( ( (fn_00717300_owner*)address )->fn_00717300() ).Get();
						it._Ptr->_Value.m04.m44 = ( (fn_0059a17e_object*)connection.Get() )->fn_0059a17e();
					}
					field_198->fn_0059b2a7( it._Ptr->_Value.m04.m04, it._Ptr->_Value.m04.m44 );
				}
				( (tAccessPointer_0060422e&)addresses ).Done();
			}
			break;
		case 1:
			{
				tVectorWrapper::iPtr addresses = ( (tVectorWrapper&)field_304 ).Lock();
				fn_00599c87_tree::iterator it;
				( (tObject_004cf9b3*)( (fn_005995c8_pointer&)addresses ).operator->() )->fn_00599af1(
					(tListIterator_004cf9b3*)&it, (char* const&)tConstSmartPtr< nSwitch::tAddress >( address ) );
				if( it != ( (fn_005995c8_pointer&)addresses )->end() )
				{
					field_198->fn_0059b389( it._Ptr->_Value.m04.m04 );
					if( !it._Ptr->_Value.m04.m44.empty() )
					{
						nStoredProcedureArguments::tDisconnectAuthenticatedClient request( it._Ptr->_Value.m04.m44 );
						nSwitch::tSwitch::fn_00713b20()->fn_00714020( fn_005d27f1()->fn_005d34d7().Get(), 4, &request );
					}
				}
				( (tAccessPointer_0060422e&)addresses ).Done();
			}
			break;
		}
	}
}

// MATCH-ONLY: the casts name the folded Lock (0x0042c709), operator* (0x00604259) and Done
// (0x005f4352) each by its one symbol, here and in the next function.
// FUNCTION: STARFLEETOP 0x0059987a
bool tCharacterCtlrS::fn_0059987a( const std::string& name, fn_0059918c_entry& entry )
{
	tOptex::tGuard guard( &field_08 );
	bool found = false;
	tVectorWrapper::iPtr addresses = ( (tVectorWrapper&)field_304 ).Lock();

	for( fn_00599c87_tree::iterator it = ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).begin();
		it != ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).end(); it.fn_00599b2b() )
	{
		if( it._Ptr->_Value.m04.m04 == name )
		{
			found = true;
			entry.fn_00599224( it._Ptr->_Value.m04 );
			break;
		}
	}
	( (tAccessPointer_0060422e&)addresses ).Done();
	return found;
}

// FUNCTION: STARFLEETOP 0x00599938
void tCharacterCtlrS::fn_00599938( const std::string& name, const fn_0059918c_entry& entry )
{
	tOptex::tGuard guard( &field_08 );
	tVectorWrapper::iPtr addresses = ( (tVectorWrapper&)field_304 ).Lock();

	for( fn_00599c87_tree::iterator it = ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).begin();
		it != ( (fn_00599c87_tree&)*(tAccessPointer< int, int >&)addresses ).end(); it.fn_00599b2b() )
	{
		if( it._Ptr->_Value.m04.m04 == name )
		{
			it._Ptr->_Value.m04.fn_00599224( entry );
			break;
		}
	}
	( (tAccessPointer_0060422e&)addresses ).Done();
}

// FUNCTION: STARFLEETOP 0x005999ee
void tCharacterCtlrS::fn_005999ee( const std::string&, const tClientCharacter& )
{
	field_08.Enter();
	field_08.Leave();
}

// MATCH-ONLY: as the constructors above; the original copies the key's pointer inline.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) : tConstSmartPtr<tnPtr>( copy )
{
}

// HYPOTHESIS: the library map's operator[], from an address to its entry.
// MATCH-ONLY: the cast names the tree's insert (0x00599bec) by the one symbol it has.
// FUNCTION: STARFLEETOP 0x00599a04
fn_0059918c_entry &fn_00599c87_tree::fn_00599a04(const tSmartPtr<nSwitch::tAddress> &_K)
{
	typedef std::pair<const tSmartPtr<nSwitch::tAddress>, fn_0059918c_entry> value_type;
	std::pair<iterator, bool> result = fn_00599bec(*(const unsigned long *)&value_type(_K, fn_0059918c_entry()));
	return (result.first._Ptr->_Value.m04);
}

// FUNCTION: STARFLEETOP 0x00599aa1 ??1fn_00599aa1_entry@@QAE@XZ

// HYPOTHESIS: clear(): erases the whole range.
// FUNCTION: STARFLEETOP 0x00599add
void fn_00599c87_tree::fn_00599add()
{
	fn_00599c87( begin(), end() );
}

// The library's find on that tree; tSFCPlayer reaches the same code through a set.
// HYPOTHESIS: the original most likely returns the iterator by value: it reads the node before the
// result pointer, this form reads them the other way round. The callers' signature is kept.
// FUNCTION: STARFLEETOP 0x00599af1
void tObject_004cf9b3::fn_00599af1( tListIterator_004cf9b3 *result, char *const &key )
{
	tListIterator_004cf9b3 p;
	p.fpNode = (tListNode_004cf9b3*)((fn_004d2143_tree*)this)->fn_004d2143( *(const unsigned long*)&key );
	*result = (p.fpNode == end().fpNode || key < p.fpNode->fpValue) ? end() : p;
}

// HYPOTHESIS: the iterator's increment, the library's _Inc.
// FUNCTION: STARFLEETOP 0x00599b2b
void fn_00599c87_tree::iterator::fn_00599b2b()
{
	if (!_Ptr->_Right->_Isnil)
		_Ptr = _Min(_Ptr->_Right);
	else
	{
		node *_P;
		while (_Ptr == (_P = _Ptr->_Parent)->_Right)
			_Ptr = _P;
		if (_Ptr->_Right != _P)
			_Ptr = _P;
	}
}

// FUNCTION: STARFLEETOP 0x00599b5d
fn_0059918c_entry::fn_0059918c_entry( const fn_0059918c_entry& other ) :
	m00( other.m00 ),
	m04( other.m04 ),
	m14( other.m14 ),
	m44( other.m44 ),
	m54( other.m54 )
{
}

// HYPOTHESIS: the library's tree insert, as 0x005ca812; the key is compared unsigned.
// FUNCTION: STARFLEETOP 0x00599bec
std::pair<fn_00599c87_tree::iterator, bool> fn_00599c87_tree::fn_00599bec(const unsigned long &_V)
{
	node *x = _Head->_Parent;
	node *y = _Head;
	bool less = true;
	while (x != _Nil)
	{
		y = x;
		less = _V < *(const unsigned long *)&x->_Value;
		x = less ? x->_Left : x->_Right;
	}
	if (m0c[0])
		return (std::pair<iterator, bool>(iterator(fn_00599fee(x, y, _V)._Ptr), true));
	iterator p = iterator(y);
	if (!less)
		;
	else if (p._Ptr == _Head->_Left)
		return (std::pair<iterator, bool>(iterator(fn_00599fee(x, y, _V)._Ptr), true));
	else
		((fn_0059a137_Iterator *)&p)->fn_0059a137();
	if (*(const unsigned long *)&p._Ptr->_Value < _V)
		return (std::pair<iterator, bool>(iterator(fn_00599fee(x, y, _V)._Ptr), true));
	return (std::pair<iterator, bool>(iterator(p._Ptr), false));
}

// FUNCTION: STARFLEETOP 0x00599c87
fn_00599c87_tree::iterator fn_00599c87_tree::fn_00599c87(iterator _F, iterator _L)
{
	if (size() == 0 || _F != begin() || _L != end())
		{while (_F != _L)
			fn_00599d4b(_F++);
		return (_F); }
	else
		{fn_00599fb6(_Head->_Parent);
		_Head->_Parent = _Nil, _Size = 0;
		_Head->_Left = _Head, _Head->_Right = _Head;
		return (begin()); }
}

// FUNCTION: STARFLEETOP 0x00599cfb
void fn_00599c87_tree::fn_00599cfb()
{
	_Nil = _Buynode(0, 1);
	_Nil->_Isnil = 1;
	_Nil->_Left = 0, _Nil->_Right = 0;
	_Head = _Buynode(_Nil, 0);
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// FUNCTION: STARFLEETOP 0x00599d4b
fn_00599c87_tree::iterator fn_00599c87_tree::fn_00599d4b(iterator _P)
{
	node *_X;
	node *_Y = (_P++)._Ptr;
	node *_Z = _Y;
	if (_Y->_Left == _Nil)
		_X = _Y->_Right;
	else if (_Y->_Right == _Nil)
		_X = _Y->_Left;
	else
		_Y = _Min(_Y->_Right), _X = _Y->_Right;
	if (_Y != _Z)
		{_Z->_Left->_Parent = _Y;
		_Y->_Left = _Z->_Left;
		if (_Y == _Z->_Right)
			_X->_Parent = _Y;
		else
			{_X->_Parent = _Y->_Parent;
			_Y->_Parent->_Left = _X;
			_Y->_Right = _Z->_Right;
			_Z->_Right->_Parent = _Y; }
		if (_Root() == _Z)
			_Root() = _Y;
		else if (_Z->_Parent->_Left == _Z)
			_Z->_Parent->_Left = _Y;
		else
			_Z->_Parent->_Right = _Y;
		_Y->_Parent = _Z->_Parent;
		std::swap(_Y->_Color, _Z->_Color);
		_Y = _Z; }
	else
		{_X->_Parent = _Y->_Parent;
		if (_Root() == _Z)
			_Root() = _X;
		else if (_Z->_Parent->_Left == _Z)
			_Z->_Parent->_Left = _X;
		else
			_Z->_Parent->_Right = _X;
		if (_Lmost() != _Z)
			;
		else if (_Z->_Right == _Nil)
			_Lmost() = _Z->_Parent;
		else
			_Lmost() = _Min(_X);
		if (_Rmost() != _Z)
			;
		else if (_Z->_Left == _Nil)
			_Rmost() = _Z->_Parent;
		else
			_Rmost() = _Max(_X); }
	if (_Y->_Color == 1)
		{while (_X != _Root() && _X->_Color == 1)
			if (_X == _X->_Parent->_Left)
				{node *_W = _X->_Parent->_Right;
				if (_W->_Color == 0)
					{_W->_Color = 1;
					_X->_Parent->_Color = 0;
					fn_00556fd0(_X->_Parent);
					_W = _X->_Parent->_Right; }
				if (_W->_Left->_Color == 1
					&& _W->_Right->_Color == 1)
					{_W->_Color = 0;
					_X = _X->_Parent; }
				else
					{if (_W->_Right->_Color == 1)
						{_W->_Left->_Color = 1;
						_W->_Color = 0;
						fn_00558526(_W);
						_W = _X->_Parent->_Right; }
					_W->_Color = _X->_Parent->_Color;
					_X->_Parent->_Color = 1;
					_W->_Right->_Color = 1;
					fn_00556fd0(_X->_Parent);
					break; }}
			else
				{node *_W = _X->_Parent->_Left;
				if (_W->_Color == 0)
					{_W->_Color = 1;
					_X->_Parent->_Color = 0;
					fn_00558526(_X->_Parent);
					_W = _X->_Parent->_Left; }
				if (_W->_Right->_Color == 1
					&& _W->_Left->_Color == 1)
					{_W->_Color = 0;
					_X = _X->_Parent; }
				else
					{if (_W->_Left->_Color == 1)
						{_W->_Right->_Color = 1;
						_W->_Color = 0;
						fn_00556fd0(_W);
						_W = _X->_Parent->_Left; }
					_W->_Color = _X->_Parent->_Color;
					_X->_Parent->_Color = 1;
					_W->_Left->_Color = 1;
					fn_00558526(_X->_Parent);
					break; }}
		_X->_Color = 1; }
	(&_Y->_Value)->~fn_00599aa1_entry();
	operator delete(_Y);
	--_Size;
	return (_P);
}

// HYPOTHESIS: the library's subtree erase of that tree.
// FUNCTION: STARFLEETOP 0x00599fb6
void fn_00599c87_tree::fn_00599fb6(node *_X)
{
	for (node *_Y = _X; _Y != _Nil; _X = _Y)
	{
		fn_00599fb6(_Y->_Right);
		_Y = _Y->_Left;
		(&_X->_Value)->~fn_00599aa1_entry();
		operator delete(_X);
	}
}

// HYPOTHESIS: the library's _Insert of that tree. The value's construction and the key's comparison
// are claimed on fn_0059a3cf_elem and fn_0059a172_Object, hence the casts.
// FUNCTION: STARFLEETOP 0x00599fee
fn_00599c87_tree::iterator fn_00599c87_tree::fn_00599fee(node *_X, node *_Y, const unsigned long &_V)
{
	node *_Z = (node *)operator new(sizeof(node));
	_Z->_Color = 0;
	_Z->_Isnil = 0;
	_Z->_Parent = _Y;
	_Z->_Left = _Nil;
	_Z->_Right = _Nil;
	fn_0059a3a2((fn_0059a3cf_elem *)&_Z->_Value, (const fn_0059a3cf_elem &)_V);
	++_Size;
	if (_Y == _Head || _X != _Nil
		|| ((const fn_0059a172_Object &)_V).fn_0059a172(*(const unsigned long *)&_Y->_Value))
	{
		_Y->_Left = _Z;
		if (_Y == _Head)
		{
			_Head->_Parent = _Z;
			_Head->_Right = _Z;
		}
		else if (_Y == _Head->_Left)
			_Head->_Left = _Z;
	}
	else
	{
		_Y->_Right = _Z;
		if (_Y == _Head->_Right)
			_Head->_Right = _Z;
	}
	for (_X = _Z; _X != _Head->_Parent && _X->_Parent->_Color == 0; )
		if (_X->_Parent == _X->_Parent->_Parent->_Left)
		{
			_Y = _X->_Parent->_Parent->_Right;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Right)
				{
					_X = _X->_Parent;
					fn_00556fd0(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00558526(_X->_Parent->_Parent);
			}
		}
		else
		{
			_Y = _X->_Parent->_Parent->_Left;
			if (_Y->_Color == 0)
			{
				_X->_Parent->_Color = 1;
				_Y->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				_X = _X->_Parent->_Parent;
			}
			else
			{
				if (_X == _X->_Parent->_Left)
				{
					_X = _X->_Parent;
					fn_00558526(_X);
				}
				_X->_Parent->_Color = 1;
				_X->_Parent->_Parent->_Color = 0;
				fn_00556fd0(_X->_Parent->_Parent);
			}
		}
	_Head->_Parent->_Color = 1;
	return (iterator(_Z));
}
