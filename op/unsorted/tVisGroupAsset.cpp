// tVisGroupAsset.cpp: the class declaration only; the functions are written one at a time.

#include "unsorted/tVisGroupAsset_dtor.h"
#include "unsorted/c_00678500_assign.h"
#include "Tiger/tStream.h"
#include "unsorted/fn_006795f0_write.h"
#include "unsorted/tVisObject.h"

// FUNCTION: STARFLEETOP 0x0067b2b0
tStream& tVisGroupAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	tStream& t = fn_006795f0_write( s, field_BC );
	t << (unsigned long)field_5C.size();
	for ( std::vector<c_0067b2b0>::iterator it = field_5C.begin(); it != field_5C.end(); ++it )
		it->fn_slot0( t );
	field_6C.fn_0067f5d0( s );
	return s;
}

// FUNCTION: STARFLEETOP 0x0067b390
void tVisGroupAsset::vfunction3( const c_00678500& x )
{
	(c_00678500_members&)field_6C = (const c_00678500_members&)x;
}

// FUNCTION: STARFLEETOP 0x0067b580
c_00678500* tVisGroupAsset::vfunction4()
{
	return &field_6C;
}

// HYPOTHESIS: 0x0067ea20 finds a visual object for an id; its class is not known
// (a tVisObject, whose field_48 holds an id, is assumed).
tVisObject* fn_0067ea20( int id );

// MATCH-ONLY: the call below needs slot 36 (+0x90), the first slot past tObjBase's 36
// (tVisObject.h), so it is declared here on a class of its own.
class tVisObjectSlots : public tVisObject
{
public:
	// The slots up to 35 come from tObjBase.
//
//
//
	virtual void vfunction37( tVisGroupAsset *asset );
};

// FUNCTION: STARFLEETOP 0x0067b590
void *tVisGroupAsset::vfunction2( int id )
{
	tVisObjectSlots *obj = (tVisObjectSlots *)fn_0067ea20( id );
	if ( obj )
	{
		obj->field_48 = id;
		obj->vfunction37( this );
	}
	return obj;
}

// MATCH-ONLY: never called; it makes VC6 emit the vftable and with it the deleting destructor
// 0x0067b5c0, claimed on the inline destructor in the header.
void fn_0067b5c0_emit( tVisGroupAsset* p )
{
	p->tVisGroupAsset::tVisGroupAsset();
}
