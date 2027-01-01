// unsorted/tNetControl_00434289.cpp: functions of the 4 KB page at 0x00434289.
// Evidence:  page (functions with no unit or class evidence; original file unknown)

#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' members are called, never emitted here
#define TNETCONTROL_FN_004342EB
#include "unsorted/tNetControl.h"
#include "unsorted/c_tNetControl_8CC4_entry.h"
#include <vector>
#include "unsorted/Integer.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/fn_0060ceba_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/c_004308b2.h"
#include "unsorted/fn_00430837_owner.h"
#include "unsorted/fn_00432316_owner.h"
#include "unsorted/tMetaClientMapPanel.h"
extern tEntityMgr g_008e1060;

unsigned long fn_00432316();
bool fn_00432698();
// HYPOTHESIS: C runtime functions: the first deletes the file with the name, the second renames one.
int fn_00738748( const char *name );
int fn_00738ce9( const char *from, const char *to );

// MATCH-ONLY: 0x00432316 and 0x00432698 are declared as free functions, but the original loads
// this into ecx before it calls them from 0x004343b4 and 0x00434439.
typedef unsigned long (__fastcall *fn_00432316_call)( tNetControl *self );
typedef bool (__fastcall *fn_00432698_call)( tNetControl *self );

extern char g_008f5b88;
extern int g_008f5b38;

// FUNCTION: STARFLEETOP 0x00434289
void tNetControl::fn_00434289()
{
	if( g_008f5b88 == 1 )
		field_8D00->fn_vtbl_24( g_008f5b38, &field_8CD8 );
}

// FUNCTION: STARFLEETOP 0x004342ad
void tNetControl::fn_004342ad()
{
	if( field_8CD8 )
	{
		int now;
		field_8D00->fn_vtbl_24( g_008f5b38, &now );
		field_8CDC += now - field_8CD8;
		field_8CD8 = 0;
	}
}

// HYPOTHESIS: the oldest message of the first queue whose time has come. While a recording plays
// (the object at 0x0090b670 has 2) the first message's time gives an offset that is added to all.
// FUNCTION: STARFLEETOP 0x004342eb
const unsigned char *tNetControl::fn_004342eb( unsigned long *aSize )
{
	double now = ( (fn_00432316_owner &)gNetControl ).fn_00432316();
	c_004308b2 *block = g_008f5b40[0].field_0;
	while( block )
	{
		const unsigned char *data = (const unsigned char *)&( (tMetaClientMapQueue *)block )->fn_0058c2e1();
		unsigned long size = ( (tMetaClientMapQueue *)block )->fn_005e8efe();
		// The message's time, copied byte by byte: VC6 turns the loop into two movsd.
		double time;
		for( int i = 0; i < sizeof( time ); i++ )
			( (unsigned char *)&time )[ i ] = data[ i ];
		// MATCH-ONLY: if( field_8 == 1 ) time += field_C; with its test written out on both paths.
		// VC6 merges the two again, and the extra use of this gives it ebx instead of block.
		if( g_0090b670.m00 == 2 )
		{
			if( !field_8 )
			{
				field_8 = 1;
				field_C = now - time;
			}
			if( field_8 != 1 )
				goto adjusted;
			goto adjust;
		}
		if( field_8 != 1 )
			goto adjusted;
adjust:
		time += field_C;
adjusted:
		if( time > now )
			block = block->mNext;
		else
		{
			( (fn_00430837_owner *)block )->fn_00430837( &g_008f5b40[0] );
			if( aSize )
				*aSize = size;
			return data;
		}
	}
	if( aSize )
		*aSize = 0;
	return 0;
}

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offsets are field_8's and field_C's.
// FUNCTION: STARFLEETOP 0x004343a3
float tNetControl::fn_004343a3()
{
	if( !field_8 )
		return 0.0f;
	return field_C;
}

// FUNCTION: STARFLEETOP 0x004343b4
unsigned char tNetControl::fn_004343b4( const char *a, const char *b, int c )
{
	if( gObject_0092deb4->vfunction29() && ( fn_0043268d() || ( (fn_00432698_call)fn_00432698 )( this ) ) )
	{
		fn_00738748( "Auto5.rec" );
		fn_00738ce9( "Auto4.rec", "Auto5.rec" );
		fn_00738ce9( "Auto3.rec", "Auto4.rec" );
		fn_00738ce9( "Auto2.rec", "Auto3.rec" );
		fn_00738ce9( "Auto1.rec", "Auto2.rec" );
		return g_0090b670.fn_004584d9( "Auto1.rec", a, b, c );
	}
	return 0;
}

// MATCH-ONLY: 0x0060cf1a is declared to take an int and return nothing; here it is given a string
// and its result is kept.
typedef int (fn_0060ceba_Object::*fn_0060cf1a_call)( tString *aText );

// FUNCTION: STARFLEETOP 0x00434439
unsigned char tNetControl::fn_00434439( const char *name )
{
	g_008e1060.fn_00423831();
	reinterpret_cast< fn_00426e9b_Class * >( gObject_0090be60 )->fn_00426ee2();
	reinterpret_cast< fn_00426e9b_Class * >( gObject_0090be60 )->fn_00426ed2();
	g_0090bf18.fn_0045a51a();
	unsigned char opened = g_0090b670.fn_00458562( name );
	if( opened )
	{
		gObject_0090b730.fn_0060ca20();
		gObject_0090b730.m_00 = reinterpret_cast< C_0060cf03 * >( new fn_0060ceba_Object );
		if( gObject_0090b730.m_00 )
		{
			tString text;
			reinterpret_cast< fn_0060ceba_Object * >( gObject_0090b730.m_00 )->fn_0060cef7();
			gObject_0090b730.m_04 = ( reinterpret_cast< fn_0060ceba_Object * >( gObject_0090b730.m_00 )->*reinterpret_cast< fn_0060cf1a_call >( &fn_0060ceba_Object::fn_0060cf1a ) )( &text );
		}
		field_8 = 0;
	}
	field_8CE8 = field_8CE4 = field_8CE0 = ( (fn_00432316_call)fn_00432316 )( this );
	field_8CEC = 1.0f;
	return opened;
}

// FUNCTION: STARFLEETOP 0x0043452d
void tNetControl::fn_0043452d()
{
	field_8D05 = true;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x0043453c
void tNetControl::fn_0043453c()
{
	field_8D06 = true;
	field_8D04 = true;
}

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offsets are field_8D04's and field_8D08's.
// FUNCTION: STARFLEETOP 0x0043454b
void tNetControl::fn_0043454b( const tString &s )
{
	field_8D08 = s;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x00434568
bool tNetControl::fn_00434568()
{
	return field_8D04;
}

// FUNCTION: STARFLEETOP 0x0043456f
bool tNetControl::fn_0043456f()
{
	return field_8D05;
}

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offset is field_8D06's.
// FUNCTION: STARFLEETOP 0x00434576
bool tNetControl::fn_00434576()
{
	return field_8D06;
}

// FUNCTION: STARFLEETOP 0x0043457d
tString &tNetControl::fn_0043457d()
{
	return field_8D08;
}

extern bool g_008f5b91;

// FUNCTION: STARFLEETOP 0x00434584
bool fn_00434584()
{
	return g_008f5b91;
}

// The library's vector destructor for field_8CC4.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0043458a
template<> std::vector< c_tNetControl_8CC4_entry >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0043458a_use()
{
	std::vector< c_tNetControl_8CC4_entry > v;
}

// HYPOTHESIS: the element class of this entry pointer vector is declared in unsorted/fn_0053434B.cpp.
class fn_00534461_entry;

// The class is in unsorted/fn_004345bf_elem.h; empty lines keep the line numbers.
#include "unsorted/fn_004345bf_elem.h"













// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x004345bf
template<>
std::vector< fn_004345bf_elem >::iterator std::vector< fn_004345bf_elem >::erase( iterator first, iterator last )
{
	fn_004345bf_elem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_004345bf_use( std::vector< fn_004345bf_elem >& v )
{
	fn_004345bf_elem* (std::vector< fn_004345bf_elem >::*range_erase)( fn_004345bf_elem*, fn_004345bf_elem* ) = &std::vector< fn_004345bf_elem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// The insert of a count of copies is defined below; the one-element insert calls it.
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X );

// MATCH-ONLY: the library's single-element insert for the entry pointer vectors; the original is
// the template in the library header. It is written out here so that it has source lines in this
// unit: it passes a count of one to the out-of-line insert at 0x0043463f.
// FUNCTION: STARFLEETOP 0x00434616
template<>
std::vector< fn_00534461_entry* >::iterator std::vector< fn_00534461_entry* >::insert( iterator _P, fn_00534461_entry* const& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return begin() + _O;
}

// The library's vector::insert( iterator, size_type, const T& ), which the insert above calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0043463f
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: nothing in this unit calls the one-element insert above, and it is only emitted with the class.
template class std::vector< fn_00534461_entry* >;
