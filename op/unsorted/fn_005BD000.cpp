// Unit:      unsorted/fn_005BD000.cpp
// Functions: 0x005bd0a6 to 0x005bde4e, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tChatChannel.h"
#include "unsorted/tEmpireEconomicStatus.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). With its body in view the compiler sets no unwind state before the
// member's destructor call, as the original does (as in unsorted/fn_00544000.cpp).
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store.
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

#include "unsorted/fn_005bc5a0_tree.h"
#include "unsorted/fn_005f3dfb_tree.h"

// The copy of a node's value; declared as the free function the symbol table names.
void fn_005bd2bd(void *dest, const void *src);

// HYPOTHESIS: the tree's _Insert. Its rotations are called on fn_005f3dfb_tree, which declares
// them.
// FUNCTION: STARFLEETOP 0x005bd0a6
fn_005bc5a0_tree::iterator fn_005bc5a0_tree::FUN_005bd0a6(node *x, node *y, const nDatabase::tID &value)
{
	node *z = (node*)operator new(sizeof(node));
	z->_Color = 0;
	z->_Isnil = 0;
	z->_Parent = y;
	z->_Left = _Nil;
	z->_Right = _Nil;
	fn_005bd2bd(&z->_Value, &value);
	++_Size;
	if (y == _Head || x != _Nil || value < y->_Value)
	{
		y->_Left = z;
		if (y == _Head)
		{
			_Head->_Parent = z;
			_Head->_Right = z;
		}
		else if (y == _Head->_Left)
			_Head->_Left = z;
	}
	else
	{
		y->_Right = z;
		if (y == _Head->_Right)
			_Head->_Right = z;
	}
	for (x = z; x != _Head->_Parent && x->_Parent->_Color == 0; )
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
					((fn_005f3dfb_tree*)this)->fn_00556fd0((fn_005f3dfb_node*)x);
				}
				x->_Parent->_Color = 1;
				x->_Parent->_Parent->_Color = 0;
				((fn_005f3dfb_tree*)this)->fn_00558526((fn_005f3dfb_node*)(x->_Parent->_Parent));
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
					((fn_005f3dfb_tree*)this)->fn_00558526((fn_005f3dfb_node*)x);
				}
				x->_Parent->_Color = 1;
				x->_Parent->_Parent->_Color = 0;
				((fn_005f3dfb_tree*)this)->fn_00556fd0((fn_005f3dfb_node*)(x->_Parent->_Parent));
			}
		}
	_Head->_Parent->_Color = 1;
	return iterator(z);
}

// HYPOTHESIS: the decrement (_Dec) of the same kind of tree iterator; the colour is at +0x48.
struct fn_005bd1f0_node
{
	fn_005bd1f0_node *_Left;
	fn_005bd1f0_node *_Parent;
	fn_005bd1f0_node *_Right;
	char m0c[0x3c];
	char _Color;
	char _Isnil;
};

class fn_005bd1f0_iterator
{
public:
	void fn_005bd1f0();
	fn_005bd1f0_node *_Ptr;
};

// FUNCTION: STARFLEETOP 0x005bd1f0
void fn_005bd1f0_iterator::fn_005bd1f0()
{
	if( _Ptr->_Color == 0 && _Ptr->_Parent->_Parent == _Ptr )
		_Ptr = _Ptr->_Right;
	else if( !_Ptr->_Left->_Isnil )
	{
		fn_005bd1f0_node *p = _Ptr->_Left;
		while( !p->_Right->_Isnil )
			p = p->_Right;
		_Ptr = p;
	}
	else
	{
		fn_005bd1f0_node *p;
		while( _Ptr == ( p = _Ptr->_Parent )->_Left )
			_Ptr = p;
		_Ptr = p;
	}
}

// HYPOTHESIS: a tree iterator's increment, the library's _Inc; the nil flag is at +0x49 and the
// tree's value is not known.
struct fn_005bd22b_node
{
	fn_005bd22b_node *_Left;
	fn_005bd22b_node *_Parent;
	fn_005bd22b_node *_Right;
	char m0c[0x3d];
	char _Isnil;
};

class fn_005bd22b_iterator
{
public:
	void fn_005bd22b();
	static fn_005bd22b_node *_Min(fn_005bd22b_node *_P)
		{while (!_P->_Left->_Isnil) _P = _P->_Left; return (_P); }
	fn_005bd22b_node *_Ptr;
};

// FUNCTION: STARFLEETOP 0x005bd22b
void fn_005bd22b_iterator::fn_005bd22b()
{
	if (!_Ptr->_Right->_Isnil)
		_Ptr = _Min(_Ptr->_Right);
	else
	{
		fn_005bd22b_node *_P;
		while (_Ptr == (_P = _Ptr->_Parent)->_Right)
			_Ptr = _P;
		if (_Ptr->_Right != _P)
			_Ptr = _P;
	}
}

// HYPOTHESIS: the wrapped type is std::vector< tChatChannel >; the pointee's destructor
// 0x005bd3db steps by 0x2c.
template<> void tSingleAccessWrapper<std::vector<tChatChannel> >::Delete();

// The game's out-of-line copy of the SDK's inline destructor.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005bd25d
template<> inline tSingleAccessWrapper<std::vector<tChatChannel> >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
#pragma inline_depth( 0 )
void fn_005bd25d_use( tSingleAccessWrapper<std::vector<tChatChannel> >* wrapper )
{
	wrapper->~tSingleAccessWrapper();
}
#pragma inline_depth()

// MATCH-ONLY: the SDK's Delete, written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005bd28c
template<> void tSingleAccessWrapper<std::vector<tChatChannel> >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete fpPointer;
		fpPointer = 0;
	}
	fPointerOptex.Leave();
}

#include <new>
#include "unsorted/fn_005bc50f_record.h"

// HYPOTHESIS: a (tID, fn_005bc50f_record) pair, as fn_0055a5dd_Pair: its 0x3c bytes would fill
// the node of 0x005bd1f0's tree from +0x0c to the colour at +0x48. The symbol table names its
// copy constructor nDatabase::tID::tID.
struct fn_005bd366_Pair
{
	fn_005bd366_Pair(const fn_005bd366_Pair& other);
	nDatabase::tID first;
	fn_005bc50f_record second;
};

// HYPOTHESIS: the library's construct helper for the pair, the node's value in FUN_005bd0a6.
// FUNCTION: STARFLEETOP 0x005bd2bd
void fn_005bd2bd(void* dest, const void* src)
{
	new (dest) fn_005bd366_Pair(*(const fn_005bd366_Pair*)src);
}

// HYPOTHESIS: the library's construct helper for tEmpireEconomicStatus.
// FUNCTION: STARFLEETOP 0x005bd2ea
void fn_005bd2ea(void* dest, const void* src)
{
	new (dest) tEmpireEconomicStatus(*(const tEmpireEconomicStatus*)src);
}

// HYPOTHESIS: the library's _Construct for an 8-byte element copied as two dwords; the element type
// and its caller are not identified.
// FUNCTION: STARFLEETOP 0x005bd317
void fn_005bd317(void* dest, const void* src)
{
	struct tValue { int m00; int m04; };
	new (dest) tValue(*(const tValue*)src);
}

#include <new>
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: a 4-byte key and a tHexPoint, as a tree's value.
struct fn_005bd32e_value
{
	int m_00;
	tHexPoint m_04;
};

// HYPOTHESIS: the library's construct helper held out of line for this value, as 0x005a2162.
// FUNCTION: STARFLEETOP 0x005bd32e
void fn_005bd32e(fn_005bd32e_value* dest, const fn_005bd32e_value& src)
{
	new ((void*)dest) fn_005bd32e_value(src);
}

// HYPOTHESIS: the implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x005bd366
fn_005bd366_Pair::fn_005bd366_Pair(const fn_005bd366_Pair& other)
	: first(other.first), second(other.second)
{
}

#include "unsorted/fn_004067db_String.h"

// The out-of-line copy of the string's compare( const char* ).
// FUNCTION: STARFLEETOP 0x005bd3b9
int fn_004067db_String::fn_005bd3b9(const char* _S) const
{
	// MATCH-ONLY: the scorer knows 0x004067db as std::string::compare here, so the call is made
	// through the library's type.
	return ((const std::string*)this)->compare( 0, _Len, _S, std::char_traits<char>::length( _S ) );
}

// The library's vector destructor for chat channels.
// FUNCTION: STARFLEETOP 0x005bd3db
template<> std::vector< tChatChannel >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

#include <algorithm>
#include "unsorted/fn_005b6902_owner.h"

// HYPOTHESIS: the ordering the library's sort uses; 0x005b6902 compares the floats at +0x14.
inline bool operator<( const tEmpireEconomicStatus& a, const tEmpireEconomicStatus& b )
{
	return ( (const fn_005b6902_owner&)a ).fn_005b6902( (const fn_005b6902_owner&)b );
}

// HYPOTHESIS: the library's _Sort and _Insertion_sort_1 (<algorithm>), instantiated for
// tEmpireEconomicStatus.
// MATCH-ONLY: written as specializations so their bodies sit in this unit. The assignments call
// 0x005b676a by the name it is claimed with, copy_backward's loop included.
namespace std
{
// 0x005bd5d7, 0x005bd6c5 and 0x005bd792.
template<> void _Insertion_sort_1( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus* );
template<> void _Sort( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus* );
template<> void _Unguarded_insert( tEmpireEconomicStatus* _L, tEmpireEconomicStatus _V );
template<> tEmpireEconomicStatus _Median( tEmpireEconomicStatus _X, tEmpireEconomicStatus _Y, tEmpireEconomicStatus _Z );
template<> tEmpireEconomicStatus* _Unguarded_partition( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus _Piv );

// FUNCTION: STARFLEETOP 0x005bd410
template<> void _Sort_0( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus* )
	{if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L);
	else
		{_Sort(_F, _L, (tEmpireEconomicStatus*)0);
		_Insertion_sort(_F, _F + _SORT_MAX);
		for (_F += _SORT_MAX; _F != _L; ++_F)
			_Unguarded_insert(_F, tEmpireEconomicStatus(*_F)); }}
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005bd4c4
void fn_005bd4c4()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005bd4d0
void fn_005bd4d0()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005bd4dc
void fn_005bd4dc()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005bd4e8
void fn_005bd4e8()
{
	atexit(fn_004bd431);
}

namespace std
{
// FUNCTION: STARFLEETOP 0x005bd4f4
template<> void _Sort( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus* )
	{for (; _SORT_MAX < _L - _F; )
		{tEmpireEconomicStatus* _M = _Unguarded_partition(_F, _L, _Median(tEmpireEconomicStatus(*_F),
			tEmpireEconomicStatus(*(_F + (_L - _F) / 2)), tEmpireEconomicStatus(*(_L - 1))));
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, (tEmpireEconomicStatus*)0), _L = _M;
		else
			_Sort(_F, _M, (tEmpireEconomicStatus*)0), _F = _M; }}

// FUNCTION: STARFLEETOP 0x005bd5d7
template<> void _Unguarded_insert( tEmpireEconomicStatus* _L, tEmpireEconomicStatus _V )
	{for (tEmpireEconomicStatus* _M = _L; _V < *--_M; _L = _M)
		_L->fn_005b676a(*_M);
	_L->fn_005b676a(_V); }

// FUNCTION: STARFLEETOP 0x005bd62e
template<> void _Insertion_sort_1( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus* )
	{if (_F != _L)
		for (tEmpireEconomicStatus* _M = _F; ++_M != _L; )
			{tEmpireEconomicStatus _V = *_M;
			if (!(_V < *_F))
				_Unguarded_insert(_M, _V);
			else
				{tEmpireEconomicStatus* _S = _M;
				tEmpireEconomicStatus* _X = _M + 1;
				while (_F != _S)
					(--_X)->fn_005b676a(*--_S);
				_F->fn_005b676a(_V); }}}

// FUNCTION: STARFLEETOP 0x005bd6c5
template<> tEmpireEconomicStatus _Median( tEmpireEconomicStatus _X, tEmpireEconomicStatus _Y, tEmpireEconomicStatus _Z )
	{if (_X < _Y)
		return (_Y < _Z ? _Y : _X < _Z ? _Z : _X);
	else
		return (_X < _Z ? _X : _Y < _Z ? _Z : _Y); }
}

// Defined below; the partition swaps through it.
int fn_005bd7f5(int a1, int a2);

namespace std
{
// FUNCTION: STARFLEETOP 0x005bd792
template<> tEmpireEconomicStatus* _Unguarded_partition( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus _Piv )
	{for (; ; ++_F)
		{for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		fn_005bd7f5((int)_F, (int)_L); }}
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
int fn_005bd808(int, int, int);

// FUNCTION: STARFLEETOP 0x005bd7f5
int fn_005bd7f5(int a1, int a2)
{
	return fn_005bd808(a1, a2, 0);
}

// HYPOTHESIS: the library's _Iter_swap for tEmpireEconomicStatus, called by 0x005bd7f5.
// MATCH-ONLY: it keeps the int signature its caller declares, so the two pointers are cast and
// nothing is returned.
#pragma warning( disable : 4716 )
// FUNCTION: STARFLEETOP 0x005bd808
int fn_005bd808(int a1, int a2, int)
{
	tEmpireEconomicStatus tmp = *(tEmpireEconomicStatus*)a1;
	((tEmpireEconomicStatus*)a1)->fn_005b676a(*(tEmpireEconomicStatus*)a2);
	((tEmpireEconomicStatus*)a2)->fn_005b676a(tmp);
}
#pragma warning( default : 4716 )

#include "unsorted/fn_00402fe2_sstream.h"
#include "unsorted/tMapRelayS.h"
#include "unsorted/fn_00460e13_class.h"
#include "unsorted/tIdiom.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// HYPOTHESIS: returns a news text in English (index 0) and German (index 1) that lists the
// empires another one is allied with. Nothing in the body reads ecx, but 0x005ba77c loads it with
// the object 0x005c19a3 returns, as for those of unsorted/fn_005BE000.cpp.
// FUNCTION: STARFLEETOP 0x005bd853
tIdiom fn_005c19a3_Object::fn_005bd853( std::string empire, std::vector< std::string > allies )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "The ", empire ) << " is in ALLIANCE with the ";
	for( std::vector< std::string >::iterator i = allies.begin(); i != allies.end(); ++i )
	{
		if( i != allies.begin() )
		{
			if( i + 1 == allies.end() )
				stream << ", and the ";
			else
				stream << ", the ";
		}
		fn_00404e8a( stream, *i );
	}
	stream << ".";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Die ", empire ) << " sind Verb\xfcndetet der ";
	for( std::vector< std::string >::iterator j = allies.begin(); j != allies.end(); ++j )
	{
		if( j != allies.begin() )
		{
			if( j + 1 == allies.end() )
				stream << ", und der ";
			else
				stream << ", der ";
		}
		fn_00404e8a( stream, *j );
	}
	stream << ".";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// HYPOTHESIS: as 0x005bd853, for the empires another one is at war with.
// FUNCTION: STARFLEETOP 0x005bda5c
tIdiom fn_005c19a3_Object::fn_005bda5c( std::string empire, std::vector< std::string > enemies )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "The ", empire ) << " is at WAR with the ";
	for( std::vector< std::string >::iterator i = enemies.begin(); i != enemies.end(); ++i )
	{
		if( i != enemies.begin() )
		{
			if( i + 1 == enemies.end() )
				stream << ", and the ";
			else
				stream << ", the ";
		}
		fn_00404e8a( stream, *i );
	}
	stream << ".";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Die ", empire ) << " befinden sich im Krieg mit den ";
	for( std::vector< std::string >::iterator j = enemies.begin(); j != enemies.end(); ++j )
	{
		if( j != enemies.begin() )
		{
			if( j + 1 == enemies.end() )
				stream << ", und den ";
			else
				stream << ", den ";
		}
		fn_00404e8a( stream, *j );
	}
	stream << ".";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the same kind of text for a map hex an empire has taken.
// FUNCTION: STARFLEETOP 0x005bdc65
tIdiom fn_005c19a3_Object::fn_005bdc65( std::string empire, tMetaMapHex hex )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "Sector (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") has been taken by the ", empire ) << ".";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Sektor (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") wurde von den ", empire ) << " erobert.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

#include "unsorted/tMapRelayS.h"

// HYPOTHESIS: the same kind of text for a map hex the first empire has lost to the second. It adds
// a sentence for a lost capital (the value 7 of 0x0053a33c), for any other lost planet and for a
// lost starbase. The class is the one the caller (0x005b1ce0) uses; nothing in the body reads ecx.
// FUNCTION: STARFLEETOP 0x005bde4e
tIdiom fn_005c19a3_Object::fn_005bde4e( std::string param_1, tMetaMapHex hex, std::string param_3 )
{
	tIdiom idiom;
	std::stringstream stream;

	bool planet = hex.fn_0053a33c() > 0;
	bool capital = hex.fn_0053a33c() == 7;
	bool starbase = hex.fn_0053a35c() > 0;

	fn_00404e8a( fn_00404e8a( stream << "The ", param_1 ) << " has lost control of sector (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") due to the successful attack by the ", param_3 ) << ".";
	if( capital )
		fn_00404e8a( fn_00404e8a( stream << "  As a result, the ", param_1 ) << " has lost their capital to the ", param_3 ) << "!";
	else if( planet )
		fn_00404e8a( fn_00404e8a( stream << "  The ", param_3 ) << " have successfully taken the planet from the ", param_1 ) << ".";
	if( starbase )
		fn_00404e8a( fn_00404e8a( stream << "  In addition, the ", param_1 ) << " has lost their starbase at sector (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") to the ", param_3 ) << ".";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( fn_00404e8a( stream << "Die ", param_1 ) << " hat die Kontrolle \xfc" "ber Sektor (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") durch den erfolgreichen Angriff der ", param_3 ) << " verloren.";
	if( capital )
		fn_00404e8a( fn_00404e8a( stream << "  Dadurch haben die ", param_1 ) << " ihre Hauptstadt an die ", param_3 ) << " verloren!";
	else if( planet )
		fn_00404e8a( fn_00404e8a( stream << "  Die ", param_3 ) << " haben den Planeten der ", param_1 ) << " erobert.";
	if( starbase )
		fn_00404e8a( fn_00404e8a( stream << "  Des weiteren haben die ", param_1 ) << " ihre Raumbasis im Sektor (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") an die ", param_3 ) << " verloren.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}
