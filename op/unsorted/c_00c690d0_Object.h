//	c_00c690d0_Object.h: the object that finds a tObjBase by its id.
//	Moved from unsorted/fn_004BD43E.cpp so unsorted/fn_004BE000.cpp can read it.

#ifndef c_00c690d0_Object_h
#define c_00c690d0_Object_h 1

#include "unsorted/tObjBase.h"

class tVisGroup;

// HYPOTHESIS: the object at 0x00c690d0; 0x00674750 returns the object of an id.
class c_00c690d0_Object
{
public:
	tObjBase *fn_00674750( int id );
	void fn_00674250( int id );	// HYPOTHESIS: makes the object of an id
	tVisGroup *fn_00674780( int id );	// HYPOTHESIS: the same search among the groups
	// HYPOTHESIS: 0x00674840 makes the object of an id under a parent; the last three arguments are not known.
#ifdef C_00C690D0_OBJECT_FN_00674800
	// MATCH-ONLY: hands on to tMainStage's member, the name 0x00674840 is claimed under.
	inline tVisObject *fn_00674840( int id, c_00c690d0_Object *parent, int a, int b, int c );
#else
	tVisObject *fn_00674840( int id, c_00c690d0_Object *parent, int a, int b, int c );
#endif
	void fn_006746d0( int a, int b );
#ifdef C_00C690D0_OBJECT_FN_00674800	// MATCH-ONLY: only the defining unit sees it
	// HYPOTHESIS: the object of an id, made under the parent when there is none.
	tVisObject *fn_00674800( int id, c_00c690d0_Object *parent );
#endif
#ifdef C_00C690D0_OBJECT_FN_00680710	// MATCH-ONLY: declared only in the unit that calls them, tNotifiee.cpp
	tVisObject *fn_00674800( int id, c_00c690d0_Object *parent );
#endif
#if defined( C_00C690D0_OBJECT_FN_00674270 ) || defined( C_00C690D0_OBJECT_FN_00680710 )	// MATCH-ONLY: only the units that include <vector> and use it see it
	// HYPOTHESIS: takes some objects out and shows others, by a dissolve to the new picture; 1 when
	// there is nothing to do, 2 when a dissolve is running already, or else 0. The callback is called
	// once, with the value, when the dissolve is over (0x006746d0).
	int fn_00674270( const std::vector< tVisObject * > &out, const std::vector< int > &in, int mode, unsigned int count, int c, int d, void (*callback)( int, int ), int e, int value );
#endif

	// HYPOTHESIS: the object starts as a tObjBase does (+0x24 is its first child, 0x00674750).
	char pad_000[ 0x47c ];
	char field_47C;
	tObjBase *field_480;	// HYPOTHESIS: a child that 0x006746d0 takes out and deletes
	tObjBase *field_484;
	char pad_488[ 0x52c - 0x488 ];
	void (*field_52C)( int, int );	// HYPOTHESIS: a callback 0x006746d0 calls once
	int field_530;	// HYPOTHESIS: the value handed to it
};

#endif	// c_00c690d0_Object_h
