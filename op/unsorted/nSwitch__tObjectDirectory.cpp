// Unit:      unsorted/nSwitch__tObjectDirectory.cpp
// Functions: 0x00727a90 to 0x00727d20, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define INTERLOCKED_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: 0x005d8ee4, claimed in unsorted/fn_005D8000.cpp
#define INTERLOCKED_OUT_OF_LINE_TYPE_CONSTRUCTOR	// MATCH-ONLY: the constructor below calls the <bool> one (0x005d8ef2)
#include "Switch/ObjectDirectory.h"

// MATCH-ONLY: Thread.h's constructor, which the original expands for a long.
template<> inline tInterlockedType<long>::tInterlockedType( const long& value )
{
	fValue = value;
}

// MATCH-ONLY: the SDK's wrapper and smart pointer constructors, defined here because their
// headers only declare them; the original inlines them.
template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::tSingleAccessWrapper() :
	fpPointer( NULL ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

template< typename tPtrType >
inline tSingleAccessWrapper<tPtrType>::tSingleAccessWrapper( tPtrType* pointer ) :
	fpPointer( pointer ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// MATCH-ONLY: these two leave no code. Their calls take shares of VC6's inline budget, so that the
// constructor expands the destructor of the first address slot 14 returns and calls that of the
// second (0x00579eca), as in the original; what used that budget is not recovered.
inline int fn_00727a90_budget( const int* p )
{
	return p[0];
}

inline int fn_00727a90_large_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4] + p[5] * p[6] + p[7] + p[8] * p[9] + p[10] * p[11];
}

namespace nSwitch
{

// HYPOTHESIS: the element types of the containers. The map's follow from its 0x44-byte nodes;
// the vectors hold 4-byte words.
// FUNCTION: STARFLEETOP 0x00727a90
tObjectDirectory::tObjectDirectory( tDataHandler *owner )
	: f_c0( -1 ),
	f_e4( new std::map< tUniqueName, fn_00727a40_owner* > ),
	f_fc( new std::vector< int32u > ),
	f_114( new std::vector< int32u > ),
	f_144( false ),
	f_164( new std::vector< int32u > )
{
	fn_00727a90_budget( (const int*)this );
	fn_slot14( owner );
	fn_00727a90_large_budget( (const int*)this );
	// MATCH-ONLY: f_bc = fn_slot14( this ); the cast is Get(), whose expansion would use budget too.
	f_bc = *(tAddress* const*)&(const tSmartPtr<tAddress>&)fn_slot14( this );
}

// FUNCTION: STARFLEETOP 0x00727d00
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tObjectDirectory* tObjectDirectory::scalar_deleting_destructor( unsigned char flags )
{
	this->tObjectDirectory::~tObjectDirectory();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
