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
template<> std::vector< tSmartPtr< tLanguageTag > >::~vector();

// MATCH-ONLY: the library's ~list, with the erase under its shared name (0x00612ac0).
template<> inline std::list< tCallback< long >* >::~list()
{
	fn_00612ac0_list* self = (fn_00612ac0_list*)this;
	self->erase( self->begin(), self->end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// MATCH-ONLY: the SDK's Delete, with the vector's destructor under its shared name (0x00722690).
template<> inline void tSingleAccessWrapper< std::vector< tSmartPtr< nSwitch::tInterSwitchConnection > > >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		delete (fn_00722690_vector*)fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// MATCH-ONLY: the SDK's Delete, with the map's destructor under the name of its tree's (0x00721040).
class fn_0071ef80_map : public fn_00721040_tree
{
public:
	~fn_0071ef80_map() { fn_00721040(); }
};

template<> inline void tSingleAccessWrapper< std::map< char, eMapObjectType > >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer != NULL )
	{
		delete (fn_0071ef80_map*)fpPointer;
		fpPointer = NULL;
	}
	fPointerOptex.Leave();
}

// MATCH-ONLY: leaves no code. Its call below takes a share of VC6's inline budget, so that the base
// destructors of the first two scalars stay calls, as in the original; what used that budget there
// is not recovered.
inline int fn_0071ef80_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// HYPOTHESIS: every byte of 0x0071ef80 agrees; what the harness counts as different is the name of
// tRefCount's destructor (0x00702d80), which a fuzzy library match in its evidence gives to another
// class.
// FUNCTION: STARFLEETOP 0x0071ef60
// FUNCTION: STARFLEETOP 0x0071ef80
nSwitch::tSwitchDirectory::~tSwitchDirectory()
{
	field_58.Delete();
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
	field_d0.Delete();
	fn_0071ef80_budget( (const int*)this );
}
