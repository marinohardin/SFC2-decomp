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

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x006d4560 calls it (0x0055d00d)
#include <map>
#include <set>
#include <new>
#include <time.h>
#include <windows.h>
#define WONAPI_COMPLETIONBASE_EXPANDED
#define WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: see tWONMemberCallback.h
#define WONAPI_PARAMCOMPLETION_POINTER
#define TREF_006E15B0_EXPANDED	// MATCH-ONLY: 0x006d4560 expands the release
#define fn_006e19b0_object_ALL_MEMBERS	// MATCH-ONLY: see the header
#define WONAPI_SOCKETOP_DTOR_EXPANDED	// MATCH-ONLY: 0x006d4ad0 and 0x006d4cd0 expand the release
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

// The tree is in unsorted/fn_006d4160_tree.h; empty lines keep the line numbers.
#include "unsorted/fn_006d4160_tree.h"
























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
		AuthBase( const void* data, unsigned long size );
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );	// slot 1

		fn_006d4b60_ref< fn_0046de63_Object > field_08;
		unsigned short field_0c;
		unsigned short field_0e;
		unsigned long field_10;
		unsigned long field_14;
		bool field_18;	// whether the block could be taken apart
	};
}

#include "unsorted/tObject_006e3240.h"

// Keeps a copy of the block of bytes, when there is one.
// HYPOTHESIS: tObject_006e15b0 is the exe's WONAPI::ByteBuffer, by the RTTI of its constructor.
// FUNCTION: STARFLEETOP 0x006d41f0
WONAPI::AuthBase::AuthBase( const void* data, unsigned long size )
{
	field_18 = false;
	if( data && size )
		field_08.set( reinterpret_cast< fn_0046de63_Object* >( new tObject_006e15b0( data, size, false ) ) );
}

// The constructor above makes this unit emit the vftable, and with it the two below.
// FUNCTION: STARFLEETOP 0x006d42c0 ??_GAuthBase@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d42e0 ??1AuthBase@WONAPI@@UAE@XZ

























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

#define WONAPI_AUTH2CERTIFICATE_SECTIONS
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

#include "unsorted/WONAPI__ParamCompletion.h"
#include "unsorted/fn_005d91cc_object.h"
#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006dc090_Tree.h"
#define FN_006DD3B0_TREE_DECLARED	// MATCH-ONLY: 0x006d48e0 calls the lower_bound
#include "unsorted/fn_006dd3b0_tree.h"

namespace std
{
// MATCH-ONLY: the library's pair of two wide strings, declared only: its constructor (0x006dc3a0) and
// its destructor (0x006dbcb0) are called by the names they are claimed with.
template<> struct pair< const wstring, wstring >
{
	pair( const wstring& _V1, const wstring& _V2 );
	~pair() { reinterpret_cast< fn_006dbcb0_Value* >( this )->fn_006dbcb0(); }

	char first[ sizeof( wstring ) ];
	char second[ sizeof( wstring ) ];
};
}

// MATCH-ONLY: the insert (0x006dc200) is called by the name the symbol table gives it, the one of
// the map of narrow strings; a specialization that only declares it, so that it is not expanded.
namespace std
{
template<> class map< string, string, less< string >, allocator< string > >
{
public:
	typedef pair< const string, string > value_type;
	// On two lines: tools/manifest.py takes the library's nested _Kfn of two maps for one class.
	struct
	_Kfn : public unary_function< value_type, string >
	{
		const string& operator()( const value_type& _X ) const { return ( _X.first ); }
	};
	typedef _Tree< string, value_type, _Kfn, less< string >, allocator< string > > _Imp;
	typedef _Imp::iterator iterator;
	typedef pair< iterator, bool > _Pairib;

	_Pairib insert( const value_type& _X );
};
}
typedef std::map< std::string, std::string > fn_006dc200_map;

// HYPOTHESIS: the three maps of a certificate, with the library's operator[] over the inserts the
// original calls: a word by number, a text by name and a block of bytes by number.
class fn_006d4560_words
{
public:
	struct value_type
	{
		value_type( const unsigned long& _V1, const unsigned short& _V2 ) : first( _V1 ), second( _V2 ) {}

		unsigned long first;
		unsigned short second;
	};
	unsigned short& operator[]( const unsigned long& key )
	{
		fn_0060ac82_tree::iterator where = reinterpret_cast< fn_006dc090_Tree* >( this )->fn_006dc090(
			reinterpret_cast< const fn_0060ac82_tree::node::value& >( value_type( key, unsigned short() ) ) ).first;
		return reinterpret_cast< value_type& >( *where ).second;
	}

	typedef fn_0060ac82_tree::iterator iterator;

	iterator begin() { return reinterpret_cast< fn_0060ac82_tree* >( this )->begin(); }
	iterator end() { return reinterpret_cast< fn_0060ac82_tree* >( this )->end(); }
	// The library's find, over the lower_bound the original shares between its trees (0x006dd3b0).
	iterator find( const unsigned long& key )
	{
		fn_006dd3b0_tree::iterator found = reinterpret_cast< fn_006dd3b0_tree* >( this )->lower_bound(
			reinterpret_cast< const unsigned int& >( key ) );
		iterator& where = reinterpret_cast< iterator& >( found );
		return ( where == end() || key < ( *where ).first ? end() : where );
	}
	static unsigned short word( const iterator& where )
	{
		return reinterpret_cast< value_type& >( *where ).second;
	}
};

class fn_006d4560_texts
{
public:
	std::wstring& operator[]( const std::wstring& key )
	{
		fn_006dc200_map::iterator where = reinterpret_cast< fn_006dc200_map* >( this )->insert(
			reinterpret_cast< const fn_006dc200_map::value_type& >( std::pair< const std::wstring, std::wstring >( key, std::wstring() ) ) ).first;
		return reinterpret_cast< std::wstring& >( ( *where ).second );
	}
};

class fn_006d4560_blocks
{
public:
	typedef WONAPI::SmartPtr< fn_006dbaf0_Value > iPointer;

	struct value_type
	{
		value_type( const unsigned long& _V1, const iPointer& _V2 ) : first( _V1 ), second( _V2 ) {}

		unsigned long first;
		iPointer second;
	};
	// The pointer's assignment, over the one the original calls (0x005d91cc).
	struct mapped_type
	{
		void operator=( const tRef_006e15b0& other )
		{
			reinterpret_cast< fn_005d91cc_object& >( *this ) = reinterpret_cast< fn_0046de63_object* >( other.get() );
		}

		void* m_00;
	};
	mapped_type& operator[]( const unsigned long& key )
	{
		fn_006d3290_tree::iterator where = reinterpret_cast< fn_006d3290_tree* >( this )->fn_006d2920(
			reinterpret_cast< const fn_006d3290_tree::value_type& >( value_type( key, iPointer() ) ) ).first;
		return reinterpret_cast< mapped_type& >( where._Mynode()->_Value.second );
	}
};

// The certificate's own numbers and key, the first kind of section.
inline bool WONAPI::Auth2Certificate::fn_readNumbers( fn_006e19b0_object& reader )
{
	field_1c = reader.fn_006e19d0();
	unsigned short length = reader.fn_006e19c0();
	if( !reinterpret_cast< fn_006eed00_Object* >( field_20 )->fn_006eefc0( (const unsigned char*)reader.fn_006e1700( length ), length ) )
		return false;
	reader.fn_006e1c40( field_1c8, 2 );
	unsigned char count = reader.fn_006e19b0();
	for( int i = 0; i < count; i++ )
	{
		unsigned long number = reader.fn_006e19d0();
		reinterpret_cast< fn_006d4560_words& >( field_1d8 )[ number ] = reader.fn_006e19c0();
	}
	return true;
}

// MATCH-ONLY: nothing, as in 0x006dc3a0. VC6 shares its limit on inlining among the calls still to
// come; with this one it calls the release of the second text below, as the original does.
inline void fn_006d4560_nothing()
{
}

// Goes on with the sections of the block, each behind its kind and its length: the certificate's own
// numbers and key, a block of bytes, or a text and its name. What a section has left is passed over.
// HYPOTHESIS: not exact: the original has this in ebx and the section's size in ebp, here they are the
// other way round, and the frame is 4 bytes larger. With the body of fn_readNumbers written in the
// switch the frame and every instruction agree, but for those two registers.
// FUNCTION: STARFLEETOP 0x006d4560
bool WONAPI::Auth2Certificate::fn_vfunction1( WONAPI::fn_006e16c0_object& buffer )
{
	if( !reinterpret_cast< WONAPI::AuthBase* >( this )->AuthBase::fn_vfunction1( buffer ) )
		return false;
	fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
	int sections = (unsigned short)reader.fn_006e19c0();
	for( int i = 0; i < sections; i++ )
	{
		unsigned short kind = reader.fn_006e19c0();
		unsigned short size = reader.fn_006e19c0();
		unsigned long start = reader.m00;
		switch( kind )
		{
		case 0:
			if( !fn_readNumbers( reader ) )
				return false;
			break;
		case 1:
			{
				unsigned long number = reader.fn_006e19d0();
				reinterpret_cast< fn_006d4560_blocks& >( field_200 )[ number ] = reader.fn_006e1c60( 2 );
				break;
			}
		case 2:
			{
				std::wstring name;
				std::wstring text;
				reader.fn_006e1c40( name, 2 );
				reader.fn_006e1c40( text, 2 );
				reinterpret_cast< fn_006d4560_texts& >( field_1ec )[ name ] = text;
				break;
			}
		}
		reader.fn_006e1700( size - ( reader.m00 - start ) );
	}
	fn_006d4560_nothing();
	return true;
}

// Whether the number is the one asked for, where one is asked for, and the word held under the second
// number is at least the one given. With no second number the test is the other way round: whether any
// word is less than the one given.
// FUNCTION: STARFLEETOP 0x006d48e0
bool WONAPI::Auth2Certificate::fn_006d48e0( unsigned long first, unsigned long second, unsigned short value )
{
	if( first && field_1c != first )
		return false;
	if( second )
	{
		fn_006d4560_words::iterator where = reinterpret_cast< fn_006d4560_words& >( field_1d8 ).find( second );
		if( where == reinterpret_cast< fn_006d4560_words& >( field_1d8 ).end() )
			return false;
		return fn_006d4560_words::word( where ) >= value;
	}
	for( fn_006d4560_words::iterator i = reinterpret_cast< fn_006d4560_words& >( field_1d8 ).begin();
		i != reinterpret_cast< fn_006d4560_words& >( field_1d8 ).end(); ++i )
	{
		if( value > fn_006d4560_words::word( i ) )
			return true;
	}
	return false;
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

// Called when the first operation ends: tells its owner.
// FUNCTION: STARFLEETOP 0x006d4ad0
void fn_006d4ad0( WONAPI::SmartPtr< WONAPI::AsyncOp > op, WONAPI::SmartPtr< WONAPI::RefCount > owner )
{
	reinterpret_cast< fn_006d4b60_owner* >( owner.get() )->fn_006d4b60( reinterpret_cast< fn_006e0520_owner* >( op.get() ) );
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

// Called when the second operation ends: tells its owner.
// FUNCTION: STARFLEETOP 0x006d4cd0
void fn_006d4cd0( WONAPI::SmartPtr< WONAPI::AsyncOp > op, WONAPI::SmartPtr< WONAPI::RefCount > owner )
{
	reinterpret_cast< fn_006d4b60_owner* >( owner.get() )->fn_006d4d60( reinterpret_cast< fn_006e0520_owner* >( op.get() ) );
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
