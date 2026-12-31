// Unit:      unsorted/fn_00488C53.cpp
// Functions: 0x00488c53 to 0x00488ecf, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00403d05_String.h"
#include "unsorted/fn_00488e86_owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tState_TutorialSelector.h"

namespace tState_Namespace_TutorialSelector
{

// FUNCTION: STARFLEETOP 0x00488c53
void tState_TutorialSelector::fn_00488c53()
{
	tString text;
	if ( field_94->vfunction70() >= 0 && (unsigned int)field_94->vfunction70() < (unsigned int)field_94->vfunction44() )
	{
		fn_0048870a_mission *mission = ( *(std::vector< fn_0048870a_mission * > *)&field_a0 )[ field_94->vfunction70() ];
		text = tString( "~F:Arial12~" ) + tString( mission->m_14.c_str() );
		fn_004d3179( "TutorialDetailsTitle", text );

		// HYPOTHESIS: std::string::find( '<' ), whose body is claimed on the stand-in class.
		char mark = '<';
		unsigned int pos = ( (const fn_00403d05_String *)&mission->m_24 )->fn_00403d05( &mark, 0, 1 );
		if ( pos != std::string::npos && pos + 1 < mission->m_24.size() )
		{
			tString details( mission->m_24.substr( pos + 1 ).c_str() );
			text = tString( "~F:Arial10~" ) + tString( details );
		}
		else
			text = "";
		fn_004d3179( "TutorialDetails", text );
	}
	else
	{
		fn_004d3179( "TutorialDetailsTitle", text );
		fn_004d3179( "TutorialDetails", text );
	}
}

}

// HYPOTHESIS: the tutorial list's state is a global object; its name is not known.
// FUNCTION: STARFLEETOP 0x00488e7c
// FUNCTION: STARFLEETOP 0x00488e70
// FUNCTION: STARFLEETOP 0x00488e66
tState_Namespace_TutorialSelector::tState_TutorialSelector g_00915830;

// MATCH-ONLY: the stand-in owner is the library's vector of entries; this names the vector's insert
// (0x00488ecf) for the call below. The insert returns nothing; the stand-in passes eax on.
inline int fn_00488e86_owner::fn_00488ecf( const int &a1, int a2, int a3 )
{
	union { void (std::vector< fn_0048870a_entry >::*library)( fn_0048870a_entry *, unsigned int, const fn_0048870a_entry & ); int (fn_00488e86_owner::*member)( int, int, int ); } insert;
	insert.library = &std::vector< fn_0048870a_entry >::insert;
	return (this->*insert.member)( a1, a2, a3 );
}

// FUNCTION: STARFLEETOP 0x00488e86
int fn_00488e86_owner::fn_00488e86(int a1)
{
	return fn_00488ecf(m_8, 1, a1);
}

// The library's vector::insert( iterator, size_type, const T& ), which the call above names.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00488ecf
template<> void std::vector< fn_0048870a_entry >::insert( iterator _P, size_type _M, const fn_0048870a_entry& _X )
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
