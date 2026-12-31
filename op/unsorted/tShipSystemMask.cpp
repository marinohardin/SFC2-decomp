#include "Common/Object.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/c_00447bbb.h"
#include "unsorted/tShip.h"
#include "unsorted/tStoresState.h"

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x004455d7
tShipSystemMask::tShipSystemMask(long arg1, long arg2, long arg3, long arg4)
	: field_0xe4((c_00450e41 *) new tDamageState),
	  field_0xe8((tObject_00447415_limits *) new tStoresState),
	  field_0xec((tObject_0044715d_table *) new tOfficerList)
{
	field_0x4 = 0;
	field_0x5[0] = 0;
	field_0x88 = arg4;
	// HYPOTHESIS: 0x00447bbb is a member of this class; fn_00447000.cpp writes it on a view.
	((c_00447bbb *) this)->fn_00447bbb((c_00447bbb_arg *) arg1, (c_00447bbb_arg *) arg2,
		(c_00447bbb_arg *) arg3);
}

// FUNCTION: STARFLEETOP 0x004456a1
tShipSystemMask::tShipSystemMask(const tShipSystemMask &other)
	: field_0xe4((c_00450e41 *) new tDamageState),
	  field_0xe8((tObject_00447415_limits *) new tStoresState),
	  field_0xec((tObject_0044715d_table *) new tOfficerList)
{
	// HYPOTHESIS: the three getters are declared non-const, so the source's constness is cast away.
	tShipSystemMask &source = (tShipSystemMask &) other;
	tDamageState *damage = (tDamageState *) source.fn_00447cf2();
	tStoresState *stores = (tStoresState *) source.fn_00447ce4();
	tOfficerList *officers = (tOfficerList *) source.fn_00447ceb();
	((tDamageState *) field_0xe4)->fn_00450e41(*damage);
	((tStoresState *) field_0xe8)->fn_004457b7(*stores);
	*(tOfficerList *) field_0xec = *officers;
	field_0x4 = other.field_0x4;
	strcpy(field_0x5, other.field_0x5);
	field_0x88 = other.field_0x88;
}

// HYPOTHESIS: tStoresState's implicit assignment operator (it returns the object), written out
// memberwise under the name its callers use.
// FUNCTION: STARFLEETOP 0x004457b7
tStoresState& tStoresState::fn_004457b7( const tStoresState& source )
{
	unsigned int i;

	*(nDataStore::tStreamable *) this = source;
	m0c.fn_0045154e( (tMissileInfo *) &source.m0c );
	mf0 = source.mf0;
	mf1 = source.mf1;
	mf2 = source.mf2;
	mf3 = source.mf3;
	mf4 = source.mf4;
	mf5 = source.mf5;
	mf6 = source.mf6;
	mf7 = source.mf7;
	mf8 = source.mf8;
	mf9 = source.mf9;
	mfa = source.mfa;
	mfb = source.mfb;
	mfc = source.mfc;
	for( i = 0; i < 3; i++ )
		m10c[i] = source.m10c[i];
	for( i = 0; i < 3; i++ )
		m10f[i] = source.m10f[i];
	for( i = 0; i < 3; i++ )
		m112[i] = source.m112[i];
	for( i = 0; i < 25; i++ )
		m116[i] = source.m116[i];
	for( i = 0; i < 25; i++ )
		m148[i] = source.m148[i];
	for( i = 0; i < 4; i++ )
		m17a[i] = source.m17a[i];
	for( i = 0; i < 4; i++ )
		m17e[i] = source.m17e[i];
	for( i = 0; i < 4; i++ )
		m182[i] = source.m182[i];
	for( i = 0; i < 4; i++ )
		m186[i] = source.m186[i];
	for( unsigned int j = 0; j < 4; j++ )
		m18c[j] = source.m18c[j];
	for( unsigned int k = 0; k < 4; k++ )
		m1cc[k] = source.m1cc[k];
	return *this;
}

// FUNCTION: STARFLEETOP 0x004455bb
// FUNCTION: STARFLEETOP 0x004459be
tShipSystemMask::~tShipSystemMask()
{
	// HYPOTHESIS: the three parts have virtual destructors; their classes are declared only in
	// fn_00447000.cpp, so they are deleted here through tObject.
	if (field_0xe4)
	{
		delete (tObject *) field_0xe4;
		field_0xe4 = 0;
	}
	if (field_0xe8)
	{
		delete (tObject *) field_0xe8;
		field_0xe8 = 0;
	}
	if (field_0xec)
	{
		delete (tObject *) field_0xec;
		field_0xec = 0;
	}
}
