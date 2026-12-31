// Unit:      unsorted/fn_006D4000.cpp
// Functions: 0x006d4050 to 0x006d4ee0, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

// MATCH-ONLY: give the inline copy in wchar.h a separate name so this unit can
// emit wmemcpy as the same inline COMDAT as the other network units.
#define wmemcpy wmemcpy_expanded
#include <wchar.h>
#undef wmemcpy
extern "C" inline wchar_t * __cdecl wmemcpy( wchar_t *, const wchar_t *, size_t );

#include <map>
#include <set>
#include <new>
#include <time.h>
#include <windows.h>
#define WONAPI_COMPLETIONBASE_EXPANDED
#define WONAPI_PARAMCOMPLETION_POINTER
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/fn_006d2e00_tree.h"

// HYPOTHESIS: the _Min of a tree, as 0x00672510: a node starts with its left pointer and has its
// nil flag at +0x15; the node's value type is not known.
// FUNCTION: STARFLEETOP 0x006d4050
char **fn_006d4050(char **node)
{
	while (!(*node)[0x15])
		node = (char **)*node;
	return node;
}

// The library's iterator decrement (<xtree>) for the set of language tags.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006d4070
template<> void std::_Tree< tSmartPtr<tLanguageTag>, tSmartPtr<tLanguageTag>, std::set< tSmartPtr<tLanguageTag> >::_Kfn, std::less< tSmartPtr<tLanguageTag> >, std::allocator< tSmartPtr<tLanguageTag> > >::iterator::_Dec()
{
	if( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

// The library's iterator decrement (<xtree>) for std::map<char, long>.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006d40d0
template<> void std::_Tree< char, std::pair<const char, long>, std::map< char, long >::_Kfn, std::less<char>, std::allocator<long> >::iterator::_Dec()
{
	if( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

// HYPOTHESIS: the value 0x006d4130 copies is a counted pointer, its count at +4 of the object.
class fn_006d4130_ref
{
public:
	fn_006d4130_ref( long* value ) :
		m_00( value ? ( ::InterlockedIncrement( value + 1 ), value ) : 0 )
	{
	}

	long* m_00;
};

// The library's _Construct for that value.
// FUNCTION: STARFLEETOP 0x006d4130
void fn_006d4130(unsigned long *_P, const unsigned long& _V)
{
	new ( (void*)_P ) fn_006d4130_ref( *(long* const*)&_V );
}

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x4 bytes) stands for it.
class fn_006d4160_elem
{
public:
	int	m_0;
	bool operator<( const fn_006d4160_elem & other ) const { return m_0 < other.m_0; }
};

typedef std::set<fn_006d4160_elem>::_Imp fn_006d4160_tree;

// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, so that the copy below
// expands it; the header's own is defined out of the class and stays a call.
template<> inline void fn_006d4160_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: the library's std::_Distance over the iterators of a tree of 0x4-byte values.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006d4160
template<> void _Distance( set<fn_006d4160_elem>::iterator _F, set<fn_006d4160_elem>::iterator _L, unsigned int& _N )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

#include "unsorted/fn_006d43f0_object.h"

#include "unsorted/fn_006d4b60_owner.h"
// Name from the exe's RTTI; its destructor is the compiler's own.
// HYPOTHESIS: the block of bytes at +8 is held by a counted pointer; the members' types.
namespace WONAPI { class AuthBase : public WONAPI::RefCount
	{
	public:
		AuthBase() {}
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );	// slot 1

		long field_04;	// the count of RefCount
		fn_006d4b60_ref< fn_0046de63_Object > field_08;
		unsigned short field_0c;
		unsigned short field_0e;
		unsigned long field_10;
		unsigned long field_14;
	};
}

// MATCH-ONLY: emits the vftable of AuthBase, and with it the deleting destructor.
// FUNCTION: STARFLEETOP 0x006d42c0 ??_GAuthBase@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d42e0 ??1AuthBase@WONAPI@@UAE@XZ
WONAPI::RefCount* fn_emit_006d42c0()
{
	return new WONAPI::AuthBase;
}

























// Takes the block apart; it is valid when that worked and left bytes behind the position reached.
// HYPOTHESIS: not exact: the 0x88 bytes to the end of the catch block agree; the analysis lists
// the code after it (0x006d43c8) as a function of its own, so the rest is not compared.
// FUNCTION: STARFLEETOP 0x006d4340
bool fn_006d43f0_object::fn_006d4340()
{
	bool valid = false;
	if( field_08 )
	{
		try
		{
			WONAPI::fn_006e16c0_object buffer( field_08->data(), field_08->size() );
			valid = fn_vfunction1( buffer );
			if( valid )
			{
				field_0c = (unsigned short)reinterpret_cast< fn_006e19b0_object& >( buffer ).m00;
				if( reinterpret_cast< fn_006e19b0_object& >( buffer ).m08 <= field_0c )
					valid = false;
			}
		}
		catch( ... )
		{
		}
	}
	field_18 = valid;
	return field_18;
}

// Passes the block, split at the position, to the target.
// HYPOTHESIS: not exact: for the third argument the original loads the block's data before the position,
// here it is the other way round. With used() in current() the order is right and the registers are not.
// FUNCTION: STARFLEETOP 0x006d43f0
bool fn_006d43f0_object::fn_006d43f0( fn_006efb00_object* target )
{
	return target->fn_006efb00( data(), used(), current(), left() );
}

#include "unsorted/fn_006d4450_object.h"










// True when there is no expiry or it falls within the margin from now.
// FUNCTION: STARFLEETOP 0x006d4450
bool fn_006d4450_object::fn_006d4450( int margin )
{
	if( !field_18 )
		return true;
	return field_14 <= time( 0 ) + margin;
}

#include "unsorted/WONAPI__AuthCertificate.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/fn_006eed00_Object.h"

// Reads the word and the two dwords every certificate and key block starts with.
// FUNCTION: STARFLEETOP 0x006d4480
bool WONAPI::AuthBase::fn_vfunction1( WONAPI::fn_006e16c0_object& buffer )
{
	fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
	field_0e = reader.fn_006e19c0();
	field_10 = reader.fn_006e19d0();
	field_14 = reader.fn_006e19d0();
	return true;
}

// Goes on with two numbers and the key, whose length is in front of it.
// HYPOTHESIS: AuthCertificateBase derives from AuthBase, by this call; the header does not say so,
// and the cast stands for it.
// FUNCTION: STARFLEETOP 0x006d44b0
bool WONAPI::AuthCertificate::fn_vfunction1( WONAPI::fn_006e16c0_object& buffer )
{
	if( !reinterpret_cast< WONAPI::AuthBase* >( this )->AuthBase::fn_vfunction1( buffer ) )
		return false;
	fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
	field_1c = reader.fn_006e19d0();
	field_1c8 = reader.fn_006e19d0();
	field_1cc = reader.fn_006e19c0();
	unsigned short length = reader.fn_006e19c0();
	if( !reinterpret_cast< fn_006eed00_Object* >( field_20 )->fn_006eefc0( (const unsigned char*)reader.fn_006e1700( length ), length ) )
		return false;
	return true;
}

// Whether the two numbers are the ones asked for, where one is asked for, and the word is at least
// the one given.
// FUNCTION: STARFLEETOP 0x006d4520
bool WONAPI::AuthCertificate::fn_006d4520( unsigned long first, unsigned long second, unsigned short value )
{
	if( first && field_1c != first )
		return false;
	if( second && field_1c8 != second )
		return false;
	return field_1cc >= value;
}

// FUNCTION: STARFLEETOP 0x006d49d0
extern "C" inline wchar_t * __cdecl wmemcpy( wchar_t *dest, const wchar_t *src, size_t count )
{
	wchar_t *out = dest;
	for( ; count > 0; --count )
		*out++ = *src++;
	return dest;
}

// MATCH-ONLY: taking the address emits the inline copy for the annotation.
wchar_t * (__cdecl *g_fn_006d49d0)( wchar_t *, const wchar_t *, size_t ) = &wmemcpy;

#include "unsorted/fn_006dd420_tree.h"
extern template class std::_Tree< fn_006dbcb0_Value, fn_006dbcb0_Value, std::set< fn_006dbcb0_Value >::_Kfn, std::less< fn_006dbcb0_Value >, std::allocator< fn_006dbcb0_Value > >;	// MATCH-ONLY: emitted by unsorted/fn_006DD000.cpp
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006dd800_Tree.h"

// HYPOTHESIS: the value the call at 0x006de330 destroys; its class is not known.
#include "unsorted/fn_006de330_type.h"




// HYPOTHESIS: a library tree with the erase 0x006dd420; its _Erase is 0x006dd800.
class fn_006d4a00_tree : public fn_006dd420_tree
{
public:
	void	fn_006d4a00();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006dd800_Tree *)this)->fn_006dd800( (fn_006dd800_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006de330_type *)&_Value( root ))->fn_006de330( 0 );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006d4a00
void fn_006d4a00_tree::fn_006d4a00()
{
	destroy();
}


// Ends the first operation: hands its object and result to every waiting one.
// FUNCTION: STARFLEETOP 0x006d4b60
void fn_006d4b60_owner::fn_006d4b60( fn_006e0520_owner* ended )
{
	fn_006e0530_lock lock( &field_08 );
	if( ended != field_34.get() )
		return;
	fn_006d4b60_operation* op = static_cast< fn_006d4b60_operation* >( ended );
	fn_006d4b60_ref< fn_0046de63_Object > object = op->object();
	for( fn_006dc5d0_Tree::iterator i = field_20.begin(); i != field_20.end(); ++i )
	{
		fn_006d4b60_waiter* waiter = *(fn_006d4b60_waiter* const*)&*i;
		waiter->field_3c.assign( object.m_00 );
		waiter->fn_006e0530( op->result() );
	}
	field_20.clear();
	field_34.clear();
	field_3c = op->result();
	fn_006d4ee0();
}

// Forgets the second operation when it ends, and goes on unless it was stopped.
// FUNCTION: STARFLEETOP 0x006d4d60
void fn_006d4b60_owner::fn_006d4d60( fn_006e0520_owner* op )
{
	fn_006e0530_lock lock( &field_08 );
	if( op != field_38.m_00 )
		return;
	field_38.clear();
	if( op->m30 == 0x186a2 )
		return;
	fn_006d5090( 0, -1 );
}

// Stops the second operation.
// FUNCTION: STARFLEETOP 0x006d4e50
void fn_006d4b60_owner::fn_006d4e50()
{
	fn_006e0530_lock lock( &field_08 );
	if( field_38.m_00 )
	{
		field_38.m_00->fn_006e0520();
		field_38.clear();
	}
}

#include "unsorted/WONAPI__ParamCompletion.h"
#include "unsorted/fn_006d7360_owner.h"
#include "unsorted/tObject_006e3000_shared.h"

typedef WONAPI::ParamCompletion< WONAPI::SmartPtr< WONAPI::AsyncOp >, WONAPI::SmartPtr< WONAPI::RefCount > > fn_006d4ee0_completion;

// HYPOTHESIS: called when the second operation ends; the arguments follow from the completion.
void fn_006d4cd0( WONAPI::SmartPtr< WONAPI::AsyncOp > op, WONAPI::SmartPtr< WONAPI::RefCount > owner );

// Starts the second operation, which ends two minutes before the certificates expire, but not
// sooner than in two minutes.
// HYPOTHESIS: not exact: before the lock's last release the original loads its count (ebx) and then
// its section (esi), here they are loaded in the other order; everything else agrees.
// FUNCTION: STARFLEETOP 0x006d4ee0
void fn_006d4b60_owner::fn_006d4ee0()
{
	fn_006e0530_lock lock( &field_08 );
	fn_006d4e50();
	if( field_40 && field_5c->fn_006d7380() )
	{
		int left = field_5c->fn_006d73b0() - 120;
		if( left < 120 )
			left = 120;
		field_38.assign( reinterpret_cast< fn_006e0520_owner* >( new WONAPI::AsyncOp ) );
		reinterpret_cast< fn_006d4b60_ref< fn_0046de63_Object >& >( field_38.m_00->m20 ).set(
			reinterpret_cast< fn_0046de63_Object* >( new fn_006d4ee0_completion( fn_006d4cd0, reinterpret_cast< WONAPI::RefCount* >( this ) ) ) );
		reinterpret_cast< tObject_006e3000_shared* >( field_38.m_00 )->fn_006e08f0( left * 1000 );
	}
}
