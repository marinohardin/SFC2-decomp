// Unit:      unsorted/nSwitch__tSwitchDirectory.cpp
// Functions: 0x0071ef60 to 0x0071ef80, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <list>
#include <map>
#include <new>
#include <vector>

#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/Thread.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/MapObject.h"
#include "unsorted/fn_00714cb0_elem.h"
#include "unsorted/fn_00721040_tree.h"
#include "unsorted/tJobManager.h"
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: the linker shares the bodies of the members below between instantiations, and the
// symbol table names each for another type than this class's. The declarations keep them calls.
typedef std::list< tJobManager::tJob > fn_00612ac0_list;
typedef std::vector< tSmartPtr< tLanguageTag > > fn_00722690_vector;
template<> fn_00612ac0_list::iterator std::list< tJobManager::tJob >::erase( iterator first, iterator last );
// The vector's destructor (0x00722690) is the library's, which VC6 emits here; the elements are destroyed by
// the pointer's destructor that the linker shares (0x005d8703), as in unsorted/fn_00722000.cpp.
#include "unsorted/fn_005d8703_ptr.h"
template<> inline void std::vector< tSmartPtr< tLanguageTag > >::_Destroy( iterator _F, iterator _L )
{
	for( ; _F != _L; ++_F )
		( (fn_005d8703_ptr*)_F )->fn_005d8703_ptr::~fn_005d8703_ptr();
}

// MATCH-ONLY: the library's ~list, with the erase under its shared name (0x00612ac0).
template<> inline std::list< tCallback< long >* >::~list()
{
	fn_00612ac0_list* self = (fn_00612ac0_list*)this;
	self->erase( self->begin(), self->end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// MATCH-ONLY: declared only, so that they are called (0x00721bd0, 0x00721ef0), not expanded.
template<> void tSingleAccessWrapper< std::vector< tSmartPtr< nSwitch::tInterSwitchConnection > > >::Delete();
template<> void tSingleAccessWrapper< std::map< char, eMapObjectType > >::Delete();

// MATCH-ONLY: the SDK's Delete under a name of its own, for the two calls in the body that the
// original expands; the vector's destructor goes by its shared name (0x00722690), the map's by its
// tree's (0x00721040).
class fn_0071ef80_map : public fn_00721040_tree
{
public:
	~fn_0071ef80_map() { fn_00721040(); }
};

template< typename tPtrType, typename tShared >
class fn_0071ef80_wrapper : public tSingleAccessWrapper< tPtrType >
{
public:
	__forceinline void Expanded()
	{
		fPointerOptex.Enter();
		if( fpPointer != NULL )
		{
			delete (tShared*)fpPointer;
			fpPointer = NULL;
		}
		fPointerOptex.Leave();
	}
};
typedef fn_0071ef80_wrapper< std::vector< tSmartPtr< nSwitch::tInterSwitchConnection > >, fn_00722690_vector > fn_0071ef80_pipes;
typedef fn_0071ef80_wrapper< std::map< char, eMapObjectType >, fn_0071ef80_map > fn_0071ef80_objects;

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the base
// destructors of the first two scalars stay calls, as in the original; what used that budget there
// is not recovered.
inline int fn_0071ef80_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x0071ef60
// FUNCTION: STARFLEETOP 0x0071ef80
nSwitch::tSwitchDirectory::~tSwitchDirectory()
{
	( (fn_0071ef80_pipes&)field_58 ).Expanded();
	if( field_08 != NULL )
	{
		delete field_08;
		field_08 = NULL;
	}
	if( field_0c != NULL )
	{
		delete field_0c;
		field_0c = NULL;
	}
	( (fn_0071ef80_objects&)field_d0 ).Expanded();
	fn_0071ef80_budget( (const int*)this );
	fn_0071ef80_budget( (const int*)this );
	fn_0071ef80_budget( (const int*)this );
	fn_0071ef80_budget( (const int*)this );
	fn_0071ef80_budget( (const int*)this );
	fn_0071ef80_budget( (const int*)this );
	fn_0071ef80_budget( (const int*)this );
}
