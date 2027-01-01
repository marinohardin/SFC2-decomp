// Unit:      unsorted/tTaskDetermineMissionList_005816BC.cpp
// Functions: 0x005816bc to 0x00581a0f, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' members are called, never emitted here
#include <string>
#include <vector>
#include "Common/Thread/AccessPointer.h"
#include "Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00585fe1_owner.h"
#include "unsorted/fn_00585ffc_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"

// Counts the kinds of terrain that both the hex and the location's object flags name; the pairs of
// bits are those tTaskPrepareMatchedMission::fn_005822ae translates.
// FUNCTION: STARFLEETOP 0x005816bc
int tTaskDetermineMissionList::fn_005816bc( int32 terrain, int32 flags )
{
	int matches = 0;
	if( ( terrain & 0x00000fc0 ) && ( flags & 0x01 ) )
		++matches;
	if( ( terrain & 0x01000000 ) && ( flags & 0x10 ) )
		++matches;
	if( ( terrain & 0x02000000 ) && ( flags & 0x08 ) )
		++matches;
	if( ( terrain & 0x0000003f ) && ( flags & 0x20 ) )
		++matches;
	if( ( terrain & 0x0003f000 ) && ( flags & 0x02 ) )
		++matches;
	if( ( terrain & 0x00fc0000 ) && ( flags & 0x04 ) )
		++matches;
	if( ( terrain & 0x03ffffff ) && ( flags & 0x3f ) )
		++matches;
	if( ( terrain == 0 || ( terrain & 0x04000000 ) ) && ( ( flags & 0x3f ) || flags == 0 ) )
		++matches;
	return matches;
}

// HYPOTHESIS: the name and use are not known; bits 0x800 to 0x4000 of the mask each name a group
// of three flags.
// FUNCTION: STARFLEETOP 0x0058173f
int tTaskDetermineMissionList::fn_0058173f( int32 flags, int32 mask )
{
	int count = 0;
	bool tested = false;
	if( mask & 0x0800 )
	{
		tested = true;
		if( flags & 0x007 )
			++count;
	}
	if( mask & 0x1000 )
	{
		tested = true;
		if( flags & 0x038 )
			++count;
	}
	if( mask & 0x4000 )
	{
		tested = true;
		if( flags & 0x1c0 )
			++count;
	}
	if( mask & 0x2000 )
	{
		tested = true;
		if( flags & 0xe00 )
			++count;
	}
	if( count > 1 )
		count = 1;
	if( tested && count < 1 )
		count = -1;
	return count;
}

// HYPOTHESIS: as above, with one flag for each bit of the mask.
// FUNCTION: STARFLEETOP 0x005817a8
int tTaskDetermineMissionList::fn_005817a8( int8u flags, int32 mask )
{
	int count = 0;
	bool tested = false;
	if( mask & 0x100 )
	{
		tested = true;
		if( flags & 0x01 )
			++count;
	}
	if( mask & 0x080 )
	{
		tested = true;
		if( flags & 0x02 )
			++count;
	}
	if( mask & 0x040 )
	{
		tested = true;
		if( flags & 0x04 )
			++count;
	}
	if( mask & 0x200 )
	{
		tested = true;
		if( flags & 0x08 )
			++count;
	}
	if( mask & 0x400 )
	{
		tested = true;
		if( flags & 0x10 )
			++count;
	}
	if( count > 1 )
		count = 1;
	if( tested && count < 1 )
		count = -1;
	return count;
}

// Scores each mission by how recently the character played it: the names in the character's list
// lower the score, the first ones most.
// HYPOTHESIS: the list's elements are strings, by the 0x10 step and the compare.
// MATCH-ONLY: the casts name the classes the settings' and the character's functions are claimed on,
// and the folded operator* (0x00604259) and Done (0x005f4352) by their one symbol.
// FUNCTION: STARFLEETOP 0x00581813
void tTaskDetermineMissionList::fn_00581813( const tServCharacter& character, std::vector<int>& scores )
{
	int tracked = ( (fn_00585ffc_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585ffc();
	int index = 0;
	for( std::vector<tMissionProfile::tMissionInfo>::iterator it = field_10.begin(); it != field_10.end(); ++it )
	{
		int score = ( (fn_00585fe1_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585fe1();
		int played = 0;
		fn_0042c709_ptr names = ( (const fn_005430ad_owner&)character ).fn_005434dd();
		// The original calls 0x00585ffc on every pass and drops the result.
		for( std::vector<std::string>::const_iterator name = ( (const std::vector<std::string>&)*(tAccessPointer<int, int>&)names ).begin();
			played < ( (fn_00585ffc_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585ffc(),
			name != ( (const std::vector<std::string>&)*(tAccessPointer<int, int>&)names ).end();
			++played, ++name )
		{
			if( it->field_0c->field_14.compare( *name ) == 0 )
			{
				if( it->field_0c->field_7c > played )
					score = 0;
				else
					score -= ( (fn_00585fe1_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585fe1() * ( tracked - played ) / tracked;
			}
		}
		( (tAccessPointer_0060422e&)names ).Done();
		scores[index] = score;
		++index;
	}
}

// HYPOTHESIS: the element type is not known; the placeholder takes this function's address.
class fn_0058195b_elem;

// MATCH-ONLY: the library's vector assign for a pointer vector, written out so that it has source
// lines in this unit.
// FUNCTION: STARFLEETOP 0x0058195b
template<> void std::vector<fn_0058195b_elem *>::assign( size_type _N, const value_type &_X ) { if ( size() < _N ) insert( end(), _N - size(), _X ); else if ( _N < size() ) erase( begin() + _N, end() ); }

// The variable that makes VC6 emit the function above is at the end of the file.


#include "unsorted/fn_0053f491_elem.h"

// HYPOTHESIS: 0x005400e7 is the element's assignment.
class fn_005400e7_owner
{
public:
	// MATCH-ONLY: forwards to the element's assignment, claimed as 0x005400e7.
	void fn_005400e7( const fn_005400e7_owner* other )
		{ *(fn_0053f491_elem*)this = *(const fn_0053f491_elem*)other; }
};

// The library's vector::erase( iterator ) for the element of 0x0053fe75.
// HYPOTHESIS: the element, by the stride of 0x74 and the assignment.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005819ba
template<>
std::vector< fn_0053f491_elem >::iterator std::vector< fn_0053f491_elem >::erase( iterator _P )
{
	fn_0053f491_elem *last = _Last;
	fn_0053f491_elem *dest = _P;
	for ( fn_0053f491_elem *src = _P + 1; src != last; ++dest, ++src )
		((fn_005400e7_owner*)dest)->fn_005400e7( (const fn_005400e7_owner*)src );
	fn_0053f491_elem *e = _Last;
	for ( fn_0053f491_elem *p = e - 1; p != e; ++p )
		p->~fn_0053f491_elem();
	--_Last;
	return _P;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005819ba_use( std::vector< fn_0053f491_elem >& v )
{
	v.erase( v.begin() );
}

// HYPOTHESIS: the element type is not known; a stand-in of 0x34 bytes with a virtual destructor.
class fn_00581a0f_elem
{
public:
	virtual ~fn_00581a0f_elem();
	bool operator<( const fn_00581a0f_elem & other ) const;
	bool operator==( const fn_00581a0f_elem & other ) const;

	char	pad04[0x34 - 0x4];
};

// The library's vector destructor for those elements.
// FUNCTION: STARFLEETOP 0x00581a0f
template<> std::vector<fn_00581a0f_elem>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

template class std::vector<fn_00581a0f_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line

// MATCH-ONLY: never read; taking the address makes VC6 emit 0x0058195b. It is down here because
// after this initializer VC6's listing names the wrong file for the functions that follow it.
void (std::vector<fn_0058195b_elem *>::*fn_0058195b_use)( std::vector<fn_0058195b_elem *>::size_type, fn_0058195b_elem * const & ) = &std::vector<fn_0058195b_elem *>::assign;
