#include "Common/Thread/Optex.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tMetaMapControl.h"
#include "unsorted/tHexPoint.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"
#include <algorithm>
#include "Common/SmartPtr.h"
#include "unsorted/fn_005ea9ce_pred.h"
// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}
void fn_004d353e( long arg1, long arg2 ); // HYPOTHESIS: the claim at 0x004d353e is declared void, but this caller casts its result; it returns what 0x004d4728 finds for a group and a control name.
extern const char* g_0087632c; // HYPOTHESIS: the name of the map panel's control group, a global at 0x0087632c.
#include "unsorted/tMetaClientMapPanel.h"
// The class is declared in unsorted/tMetaClientMapPanel.h; these comment lines keep the line numbers.
// The SDK's inline tOptex destructor, as in every unit; defined before its first use here so the
// compiler knows it cannot throw and sets no unwind state before the call, as in the original.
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
#include "unsorted/fn_005e92ef_erase.h"
#include "unsorted/fn_005e9002_owner.h"
#include "unsorted/tDynamicMemoryFreeListViaHandles.h"
#include "unsorted/tObject_005ea7f8.h"
#include "unsorted/tObject_005ea858.h"
#include "unsorted/tMetaClientMapPanel_Delete.h"
#include "unsorted/tAccessPointer_0060422e.h"
// MATCH-ONLY: the wrappers' Delete is in the first header; the cast below names the folded Done (0x005f4352) by its one symbol, as unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< std::vector< fn_005ea9ce_elem >, tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); } template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }
void fn_004d3306( long arg1 );
extern const char* g_00876330;
// MATCH-ONLY: 0x005e6091 below calls the base's slots 16 and 17 by these names.
#define vfunction16() fn_slot16()
#define vfunction17() fn_slot17()
// HYPOTHESIS: this destructor is of this file: its guard's release sets an unwind state first, which the callbacks in unsorted/tMetaClientMapPanel.cpp do not.
// FUNCTION: STARFLEETOP 0x005e5041
// FUNCTION: STARFLEETOP 0x005e506f
tMetaClientMapPanel::~tMetaClientMapPanel()
{
	tOptex::tGuard guard( &field_dc );
	fn_004d3306( (long) g_0087632c );
	fn_004d3306( (long) g_00876330 );
	field_d8->fn_00717d90( field_f4 );
	delete field_f0;
	field_f0 = 0;
	field_174.Delete();
	field_15c.Delete();
	field_144.Delete();
}
// FUNCTION: STARFLEETOP 0x005e5800
void tMetaClientMapPanel::vfunction19()
{
	tOptex::tGuard guard( &field_dc );

	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	fpMetaMapControl = dynamic_cast<tMetaMapControl*>( ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_0087632c, (long) "FakeMap" ) );
	if( fpMetaMapControl == NULL )
	{
		fn_005e6091();
		fpMetaMapControl = dynamic_cast<tMetaMapControl*>( ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_0087632c, (long) "FakeMap" ) );
#line 316
		validate( fpMetaMapControl );
#line 82
	}
	fpMetaMapControl->fn_005e3148( field_1a0 );
	fpMetaMapControl->fn_005e3ad8();
	fn_004d3331( g_0087632c );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005e58f6
void tMetaClientMapPanel::vfunction20()
{
	tOptex::tGuard guard( &field_dc );

	fpMetaMapControl->fn_005e3b6e();
	fpMetaMapControl->fn_005e31be();
	fn_004d3340( g_0087632c );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005e5957
int tMetaClientMapPanel::fn_005e5957( unsigned long flag )
{
	field_dc.Enter();

	int result;
	switch( flag )
	{
		case 0x2:		result = 1;		break;
		case 0x4:		result = 2;		break;
		case 0x8:		result = 3;		break;
		case 0x10:		result = 4;		break;
		case 0x20:		result = 5;		break;
		case 0x40:		result = 6;		break;
		case 0x80:		result = 7;		break;
		case 0x100:		result = 8;		break;
		case 0x200:		result = 6;		break;
		case 0x400:		result = 6;		break;
		case 0x800:		result = 6;		break;
		case 0x1000:	result = 12;	break;
		case 0x2000:	result = 13;	break;
		case 0x4000:	result = 14;	break;
		case 0x8000:	result = 15;	break;
		case 0x10000:	result = 16;	break;
		case 0x20000:	result = 17;	break;
		case 0x40000:	result = 18;	break;
		case 0x80000:	result = 19;	break;
		case 0x100000:	result = 20;	break;
		case 0x200000:	result = 21;	break;
		case 0x400000:	result = 22;	break;
		case 0x800000:	result = 23;	break;
		default:		result = 0;		break;
	}
	field_dc.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005e5a8f
bool tMetaClientMapPanel::fn_005e5a8f()
{
	field_dc.Enter();

	bool flagged = false;
	if( field_18c )
	{
		field_18c = false;
		flagged = true;
	}
	field_dc.Leave();
	return flagged;
}

// FUNCTION: STARFLEETOP 0x005e5abe
void tMetaClientMapPanel::fn_005e5abe()
{
	field_dc.Enter();
	field_18c = true;
	field_dc.Leave();
}

// FUNCTION: STARFLEETOP 0x005e5ae0
void tMetaClientMapPanel::fn_005e5ae0( long arg )
{
	tOptex::tGuard guard( &field_dc );

	field_1b8.fn_005e94ef( arg );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005e5b2d
bool tMetaClientMapPanel::fn_005e5b2d( tMetaClientMapReceiver* receiver )
{
	tOptex::tGuard guard( &field_dc );

	bool found = false;
	if( field_1b8.field_10 != 0 )
	{
		tMetaClientMapCursor cursor;
		cursor.fNode = field_1b8.field_c;
		cursor.fList = &field_1b8;
		receiver->fn_005e5ba6( cursor.fn_005e9cb0() );
		field_1b8.fn_005e9499();
		found = true;
	}
	guard.Leave();
	return found;
}

// FUNCTION: STARFLEETOP 0x005e5ba6
tMetaClientMapReceiver* tMetaClientMapReceiver::fn_005e5ba6( long arg )
{
	long* record = (long*) arg;
	field_0 = record[ 0 ];
	field_4.fn_005b69b0( record + 1 );
	field_18.fn_005b69b0( record + 6 );
	field_2c = record[ 11 ];
	return this;
}

// FUNCTION: STARFLEETOP 0x005e5bd7
void tMetaClientMapPanel::fn_005e5bd7( long arg )
{
	field_dc.Enter();
	field_190 = arg;
	field_dc.Leave();
}

// FUNCTION: STARFLEETOP 0x005e5bfe
void tMetaClientMapPanel::fn_005e5bfe( long arg )
{
	field_dc.Enter();
	field_194 = arg;
	field_dc.Leave();
}

// FUNCTION: STARFLEETOP 0x005e5c25
void tMetaClientMapPanel::fn_005e5c25( long arg )
{
	tOptex::tGuard guard( &field_dc );

	field_fc.fn_0054b6cf( arg );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005e5c72
void tMetaClientMapPanel::fn_005e5c72( const tHexPoint& position )
{
	fn_005e5c25( (long) &tHexPoint( position.fn_0055f269() - field_fc.fn_00423402() / 2, position.fn_005e8f21() - field_fc.fn_005e8efa() / 2 ) );
}

// FUNCTION: STARFLEETOP 0x005e5ced
tHexPoint tMetaClientMapPanel::fn_005e5ced()
{
	tHexPoint corner( field_fc.fn_0058c2e1() );
	return tHexPoint( corner.fn_0055f269() + field_fc.fn_00423402() / 2, corner.fn_005e8f21() + field_fc.fn_005e8efa() / 2 );
}

// The SDK's inline tOptex destructor is defined above, before its first use.
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// FUNCTION: STARFLEETOP 0x005e5d7a
tHexPoint tMetaClientMapPanel::fn_005e5d7a()
{
	return ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042abe4();
}

// FUNCTION: STARFLEETOP 0x005e5dde
long tMetaClientMapPanel::fn_005e5dde()
{
	field_dc.Enter();
	long result = field_190;
	field_dc.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005e5e01
long tMetaClientMapPanel::fn_005e5e01()
{
	field_dc.Enter();
	long result = field_194;
	field_dc.Leave();
	return result;
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in tClientCharacter.cpp. With the body in view the compiler knows Leave cannot throw (it
// calls only C functions), so the guard's release below sets no unwind state first. In the
// original file the body was in view from the top; here that would change the functions above.
inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else if (--fpSharedInfo->fRecurseCount > 0) {
			::InterlockedDecrement(&fpSharedInfo->fLockCount);
		} else {
			fpSharedInfo->fThreadId = 0;
			if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
				::SetEvent(fEvent);
		}
	}
}

// FUNCTION: STARFLEETOP 0x005e5e24
void tMetaClientMapPanel::fn_005e5e24( int arg )
{
	tOptex::tGuard guard( &field_dc );

	field_1a0 = arg;
	tHexPoint center = fn_005e5ced();
	field_fc.field_24.fn_005e8e55( arg );
	fn_005e8c29( tRect( 0, 0, 522, 342 ) );
	if( field_1d0.fn_005b6a5c( 0, 0 ) )
		fn_005e5c72( field_1d0 );
	else
		fn_005e5c72( center );
	fn_005e5edc();
}

// FUNCTION: STARFLEETOP 0x005e5edc
void tMetaClientMapPanel::fn_005e5edc()
{
	fpMetaMapControl->fn_005e4468();
}

// FUNCTION: STARFLEETOP 0x005e5ee7
void tMetaClientMapPanel::fn_005e5ee7( char arg )
{
	field_1cc = arg;
}

// FUNCTION: STARFLEETOP 0x005e5ef4
void tMetaClientMapPanel::fn_005e5ef4()
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< std::vector< tMetaMapNormalHex > >::iPtr hexes = field_fc.field_48.Lock();

	for( int y = 0; y < field_194; y++ )
	{
		for( int x = 0; x < field_190; x++ )
		{
			// MATCH-ONLY: the library's map index operator, inlined here around the out-of-line
			// insert 0x005e9402 (another copy than the one fn_0053a6cc_map's index operator calls).
			fn_0053a6cc_map values( std::allocator< int32 >(), std::less< int32 >(), false );
			( *values.insert( fn_0053a6cc_map::value_type( 0, 0 ) ).first ).second = 23;
			( *values.insert( fn_0053a6cc_map::value_type( 1, 0 ) ).first ).second = 23;
			tMetaMapNormalHex hex( nDatabase::tID( -1 ), 0x18, tHexPoint( -1, -1 ), tPoint( -1, -1 ), values, tPoint( -1, -1 ) );
			( (fn_005e9002_owner*) &*hexes )->fn_005e9002( hex );
		}
	}
	hexes.Done();
}

// HYPOTHESIS: the name of the panel's icon bag control, a global at 0x00876330.
extern const char* g_00876330;
// HYPOTHESIS: 0x004d406d returns the id of the control named; 0x00674750 on the object at
// 0x00c690d0 returns the control of an id. That object's class is declared only inside other
// units (fn_004D3143.cpp, tSession.cpp, fn_004BD43E.cpp), each under its own name.
long fn_004d406d( const char* name );
class fn_00674750_panelOwner { public: tVisObject* fn_00674750( long id ); };
extern fn_00674750_panelOwner* g_00c690d0;
// HYPOTHESIS: the free cdecl function of seven arguments claimed in unsorted/fn_004D3143.cpp.
class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );

// FUNCTION: STARFLEETOP 0x005e6091
void tMetaClientMapPanel::fn_005e6091()
{
	long id = fn_004d406d( g_0087632c );
	if( ( g_00c690d0 ? g_00c690d0->fn_00674750( id ) : 0 ) == 0 )
		fn_004d31ed( g_0087632c, 1, 0, vfunction17(), vfunction16() );
	id = fn_004d406d( g_00876330 );
	if( ( g_00c690d0 ? g_00c690d0->fn_00674750( id ) : 0 ) == 0 )
		fn_004d3278( (long) g_00876330, 0, 0, 0, 0, vfunction17(), vfunction16() );
	fn_004d3340( g_00876330 );
}

#include "unsorted/fn_005e48be_owner.h"
#include "unsorted/fn_005e8fd2_vector.h"
// MATCH-ONLY: the wrapper's Lock (0x0042c709) and the pointer's operator* (0x00604259) are folded; the types below name them by the symbols they are claimed with.
template<> tSingleAccessWrapper< std::vector< int > >::iPtr tSingleAccessWrapper< std::vector< int > >::Lock();
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// HYPOTHESIS: fills in the hex at a position: its values under the keys 0 and 1, its position, its
// type and the four words at +0x30, which hold floats here.
#line 388
// FUNCTION: STARFLEETOP 0x005e6131
void tMetaClientMapPanel::fn_005e6131( int param_1, int param_2, long x, long y, long param_5, float param_6, float param_7, float param_8, float param_9 )
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< std::vector< int > >::iPtr hexes = ( (tSingleAccessWrapper< std::vector< int > >&) field_144 ).Lock();

	tMetaMapNormalHex* hex = (tMetaMapNormalHex*) ( (fn_005e8fd2_vector&) *(tAccessPointer< int, int >&) hexes ).fn_005e8fd2( field_190 * y + x );
	( (fn_005e48be_owner*) hex )->fn_005e48be( 0, param_1 );
	( (fn_005e48be_owner*) hex )->fn_005e48be( 1, param_2 );
	hex->field_18.fn_005b6b62( x, y );
	hex->field_14 = fn_005e5957( param_5 );
	*(float*) &hex->field_30 = param_6;
	*(float*) &hex->field_34 = param_7;
	*(float*) &hex->field_38 = param_8;
	*(float*) &hex->field_3c = param_9;
	( (tAccessPointer_0060422e&) hexes ).Done();
}

// FUNCTION: STARFLEETOP 0x005e620c
void tMetaClientMapPanel::fn_005e620c( long x, long y, bool* changed )
{
	tOptex::tGuard guard( &field_dc );

	tHexPoint old( field_1d0 );
	// HYPOTHESIS: x and y are two pointers (a point and an area) passed as longs.
	if( !fn_005e65e5( (const tPoint*) x, (const tRect*) y ) )
		field_1d0.fn_005b6b62( -1, -1 );
	else
		field_1d0 = fn_005e7925( x, y, 0 );
	*changed = old != field_1d0;
}

// HYPOTHESIS: adds an entry to the vector at +0x15c unless the predicate finds a match. The
// vector's begin and end are called out of line; the linker folded them with other one-load
// getters (0x00407d08, 0x004088d6).
// MATCH-ONLY: the casts reach begin, end and push_back (0x005e907e) under the one symbol the
// table claims for each body.
// MATCH-ONLY: begin and end are folded with tDynamicMemoryFreeListViaHandles::
// mGetFirstListMemberHandle and mGetLastListMemberHandle, the names the SDK evidence gives
// those addresses.
// FUNCTION: STARFLEETOP 0x005e62c4
void tMetaClientMapPanel::fn_005e62c4( const fn_005ea9ce_elem& entry )
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >::iPtr list = field_fc.field_60.Lock();
	fn_005ea9ce_pred match( entry );

	if( std::find_if( (fn_005ea9ce_elem*) ( (tDynamicMemoryFreeListViaHandles*) &*list )->tDynamicMemoryFreeListViaHandles::mGetFirstListMemberHandle(),
		(fn_005ea9ce_elem*) ( (tDynamicMemoryFreeListViaHandles*) &*list )->tDynamicMemoryFreeListViaHandles::mGetLastListMemberHandle(), match ) == ( *list ).end() )
		( (fn_005e907e_object*) &*list )->fn_005e907e( (long) &entry );
	list.Done();
}

#line 442
// HYPOTHESIS: removes the entries of the vector at +0x15c that have the position, the word at +0x4c
// and the type (+0x14) of the one given.
// FUNCTION: STARFLEETOP 0x005e63bd
void tMetaClientMapPanel::fn_005e63bd( const fn_005ea9ce_elem& entry )
{
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >::iPtr list = field_fc.field_60.Lock();

	std::vector< fn_005ea9ce_elem >::iterator it = ( *list ).begin();
	while( it != ( *list ).end() )
	{
		if( ( (const tHexPoint*) ( entry.m_14 + 0x18 - 0x14 ) )->fn_005b69e9( *(const tHexPoint*) ( it->m_14 + 0x18 - 0x14 ) )
			&& entry.m_4c == it->m_4c && *(const int*) entry.m_14 == *(const int*) it->m_14 )
			it = ( *list ).erase( it );
		else
			++it;
	}
}

// FUNCTION: STARFLEETOP 0x005e6469
void tMetaClientMapPanel::fn_005e6469( long arg )
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< fn_005e907e_object >::iPtr object = field_fc.field_78.Lock();

	( *object ).fn_005e907e( arg );
	object.Done();
}

// FUNCTION: STARFLEETOP 0x005e64ea
bool tMetaClientMapPanel::fn_005e64ea()
{
	tOptex::tGuard guard( &field_dc );

	bool result = false;
	if( !field_d8->fn_00717950() )
		result = true;
	guard.Leave();
	return result;
}

// HYPOTHESIS: true when the position lies outside the viewport kept in the queue at +0xfc; the
// result of 0x0058c2e1 is not used, and the queue's own getters give its corner and size.
// FUNCTION: STARFLEETOP 0x005e653d
bool tMetaClientMapPanel::fn_005e653d( const tHexPoint& position )
{
	tOptex::tGuard guard( &field_dc );

	field_fc.fn_0058c2e1();
	int left = field_fc.fn_005e8efe();
	int top = field_fc.fn_0055f269();
	int right = left + field_fc.fn_00423402() - 1;
	int bottom = top + field_fc.fn_005e8efa() - 1;
	long x = position.fn_0055f269();
	long y = position.fn_005e8f21();

	bool outside;
	if( x < left || y < top || x > right || y > bottom )
		outside = true;
	else
		outside = false;
	guard.Leave();
	return outside;
}

// FUNCTION: STARFLEETOP 0x005e65e5
bool tMetaClientMapPanel::fn_005e65e5( const tPoint* point, const tRect* area )
{
	tOptex::tGuard guard( &field_dc );

	bool insideX;
	if( point->x > area->left && point->x < area->right )
		insideX = true;
	else
		insideX = false;
	bool insideY;
	if( point->y > area->top && point->y < area->bottom )
		insideY = true;
	else
		insideY = false;
	bool result;
	if( insideX && insideY )
		result = true;
	else
		result = false;
	guard.Leave();
	return result;
}

// HYPOTHESIS: the argument is a record with a position at +0x18 (type not recovered, perhaps the 0x64-byte element of the vector at +0x15c); the result of 0x0042a421 on the character is returned.
class fn_005e6642_record { public: unsigned char field_0[ 0x18 ]; tHexPoint field_18; };
// FUNCTION: STARFLEETOP 0x005e6642
bool tMetaClientMapPanel::fn_005e6642( const fn_005e6642_record& record )
{
	return ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a421( record.field_18.fn_0055f269(), record.field_18.fn_005e8f21() );
}

// FUNCTION: STARFLEETOP 0x005e66b7
void tMetaClientMapPanel::fn_005e66b7( const fn_005ea9ce_elem& entry )
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >::iPtr list = field_fc.field_60.Lock();

	std::vector< fn_005ea9ce_elem >::iterator it;
	for( it = ( *list ).begin(); it != ( *list ).end(); ++it )
	{
		if( it->m_04 == entry.m_04 && it->m_4c == entry.m_4c && it->m_54 == entry.m_54 )
		{
			*it = entry;
			break;
		}
	}
	if( it == ( *list ).end() )
		( *list ).push_back( entry );
	list.Done();
	fn_005e5abe();
}

// FUNCTION: STARFLEETOP 0x005e67a8
void tMetaClientMapPanel::fn_005e67a8( const nDatabase::tID& id, const tHexPoint& position, long value, nDatabase::tID other )
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >::iPtr list = field_fc.field_60.Lock();

	for( std::vector< fn_005ea9ce_elem >::iterator it = ( *list ).begin(); it != ( *list ).end(); ++it )
	{
		if( it->m_04 == id && it->m_4c == value && it->m_54 == other )
		{
			bool own = id == ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba();
			if( own )
			{
				if( fn_005e653d( position ) )
					fn_005e5c72( position );
				( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a68f( position );
				( *gObject_0092deb4->fn_004d16b2() ).FUN_0042a73d();
			}
			// HYPOTHESIS: the element holds a tHexPoint at +0x18 (assigned through 0x005b69b0); placed in the
			// shared element type it makes the type non-trivial and changes this unit's other functions.
			*(tHexPoint*) ( it->m_14 + 0x18 - 0x14 ) = position;
			break;
		}
	}
	list.Done();
	fn_005e6991( id, position );
	fn_005e5abe();
}

// FUNCTION: STARFLEETOP 0x005e6991
void tMetaClientMapPanel::fn_005e6991( const nDatabase::tID& id, const tHexPoint& position )
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >::iPtr list = field_fc.field_60.Lock();

	for( std::vector< fn_005ea9ce_elem >::iterator it = ( *list ).begin(); it != ( *list ).end(); ++it )
	{
		if( it->m_04 == id )
			*(tHexPoint*) ( it->m_14 + 0x18 - 0x14 ) = position;
	}
}

// FUNCTION: STARFLEETOP 0x005e6a41
void tMetaClientMapPanel::fn_005e6a41()
{
	tOptex::tGuard guard( &field_dc );
	tSingleAccessWrapper< std::vector< fn_005ea9ce_elem > >::iPtr list = field_fc.field_60.Lock();

	std::vector< fn_005ea9ce_elem >::iterator it = ( *list ).begin();
	while( it != ( *list ).end() )
	{
		if( it->m_54.IsValid() == true )
			it = ( *list ).erase( it );
		else
			++it;
	}
	list.Done();
}

#include "unsorted/fn_004232aa_List.h"
#include "unsorted/fn_0042b270_tree.h"
#include "unsorted/fn_005e89fd_panel.h"
#include "unsorted/fn_005e8fd2_vector.h"
long __fastcall fn_005e8efa( void* self );
void __stdcall fn_005e8be0( std::map< std::pair< int, int >, bool >* known, char* record );
// MATCH-ONLY: the destructor of the map 0x0042ac56 returns is claimed as a member of fn_0042b270_tree.
typedef std::map< std::pair< int, int >, tHexPoint >::_Imp fn_005e6aeb_tree;
template<> inline fn_005e6aeb_tree::~_Tree() { ( (fn_0042b270_tree*) this )->fn_0042b077(); }

// HYPOTHESIS: fills the list with the hexes the viewport shows, one more on each side where the map
// goes on; param_1 is the address of the area to draw in. The results of the two calls on the
// layout at +0x120 are not used.
// FUNCTION: STARFLEETOP 0x005e6aeb
void tMetaClientMapPanel::fn_005e6aeb( int param_1, std::vector<tMetaMapNormalHex>& list )
{
	tOptex::tGuard guard( &field_dc );

	( (fn_005e9002_owner*) &list )->fn_005e95d1( list.begin(), list.end() );
	std::map< std::pair< int, int >, tHexPoint > known = ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042ac56();
	tSingleAccessWrapper< std::vector< tMetaMapNormalHex > >::iPtr hexes = field_fc.field_48.Lock();

	( (fn_004232aa_List*) &field_fc.field_24 )->fn_00423402();
	::fn_005e8efa( &field_fc.field_24 );
	fn_005e8c29( *(const tRect*) param_1 );

	int count = ( *hexes ).size();
	int left = field_fc.fn_005e8efe();
	int right = left + (int) ( (fn_004232aa_List*) &field_fc )->fn_00423402();
	int top = field_fc.fn_0055f269();
	int bottom = top + ::fn_005e8efa( &field_fc );
	if( left > 0 )
	{
		left--;
		right++;
	}
	if( right < field_190 )
		right++;
	if( top > 0 )
	{
		top--;
		bottom++;
	}
	if( bottom < field_194 )
		bottom++;

	int index = top * field_190 + left;
	if( ( *hexes ).size() > 0 )
	{
		for( int y = top; y < bottom; y++ )
		{
			for( int x = left; x < right; x++ )
			{
				tMetaMapNormalHex hex( *(const tMetaMapNormalHex*) ( (fn_005e8fd2_vector*) &*hexes )->fn_005e8fd2( index ) );
				tPoint point = ( (fn_005e89fd_panel*) this )->fn_005e89fd( hex.field_18 );
				hex.fn_005e4882( point );
				*(tPoint*) &hex.field_2c = point;
				if( hex.field_18.fn_005b69e9( field_1d0 ) )
					hex.field_40 = true;
				// MATCH-ONLY: the original loads this into ecx for the call to 0x005e8be0, which ignores it.
				union
				{
					void (__stdcall *plain)( std::map< std::pair< int, int >, bool >*, char* );
					void (tMetaClientMapPanel::*member)( std::map< std::pair< int, int >, bool >*, char* );
				} mark;
				mark.plain = fn_005e8be0;
				( this->*mark.member )( (std::map< std::pair< int, int >, bool >*) &known, (char*) &hex );
				( (fn_005e9002_owner*) &list )->fn_005e9002( hex );
				index++;
				if( index >= count )
					break;
			}
			index += field_190 - right + left;
			if( index >= count )
				break;
		}
	}
	hexes.Done();
}

#include "unsorted/tMetaMapNormalHex.h"

// FUNCTION: STARFLEETOP 0x005e6d7c
tMetaMapNormalHex::tMetaMapNormalHex( const tMetaMapNormalHex& other )
	: tMetaMapSprite( other ),
	  m_4c( other.m_4c ),
	  m_4e( other.m_4e ),
	  m_50( (const fn_0053a6cc_map::tree*)&other.m_50 )
{
}

#include "unsorted/fn_005e907e_owner.h"
#include "unsorted/fn_005eaa12_elem.h"
#include "unsorted/tTree_005ea14b.h"
#include "unsorted/fn_005b69e9_element.h"
int fn_00607906( int param_1, int param_2, int param_3 );
// MATCH-ONLY: the vectors' range erase and range insert by names of their own: named as the library's, VC6 would emit second copies here.
struct fn_005e971b_owner { fn_005ea9ce_elem* fn_005e971b( fn_005ea9ce_elem* first, fn_005ea9ce_elem* last ); };
struct fn_005e908f_owner { void fn_005e908f( fn_005eaa12_elem* _P, const fn_005eaa12_elem* _F, const fn_005eaa12_elem* _L ); };
namespace std { template<> void _Construct( fn_005eaa12_elem* _P, const fn_005eaa12_elem& _V ); }	// 0x005eaa12
// MATCH-ONLY: the exe folds this vector's destructor with the icon vector's (0x005e45d3); the cast
// calls it under that name, as in unsorted/fn_005E9000.cpp.
typedef std::vector< tMetaMapNormalIcon > fn_005e45d3_vector;
template<> inline std::vector< fn_005eaa12_elem >::~vector() { reinterpret_cast< fn_005e45d3_vector* >( this )->~fn_005e45d3_vector(); }

// HYPOTHESIS: the library's map from a position to the icons drawn there.
// MATCH-ONLY: written over the raw storage; its constructor (0x005e9771), index operator
// (0x005e9343) and destructor (0x005e93c2) are claimed on two classes of their own.
class fn_005e6dea_map
{
public:
	__forceinline fn_005e6dea_map( const std::less< int >& pred = std::less< int >(), const std::allocator< int >& al = std::allocator< int >() )
		: field_0( (const char&) pred, false, (const char&) al ) {}
	__forceinline ~fn_005e6dea_map() { tree().fn_005e93c2(); }
	typedef std::map< std::pair< int, int >, std::vector< fn_005eaa12_elem > > map_type;
	map_type& map() { return *(map_type*) this; }
	tTree_005ea14b& tree() { return *(tTree_005ea14b*) this; }
	fn_005e9771_object field_0;
	int field_10;
};

// Fills the list with the icons the viewport shows, moved by kind and zoom level (+0x1a0) and stacked
// up to three on a hex; param_1 is the area's address. HYPOTHESIS: not exact: the original calls the
// viewport's getter (0x0055f269) before the icon's (0x005e8f21) in the first test on the viewport.
// FUNCTION: STARFLEETOP 0x005e6dea
void tMetaClientMapPanel::fn_005e6dea( int param_1, std::vector<tMetaMapNormalIcon>& list )
{
	tOptex::tGuard guard( &field_dc );

	( (fn_005e971b_owner&) list ).fn_005e971b( (fn_005ea9ce_elem*) list.begin(), (fn_005ea9ce_elem*) list.end() );
	tSingleAccessWrapper< std::vector< int > >::iPtr entries = ( (tSingleAccessWrapper< std::vector< int > >&) field_15c ).Lock();
	tSingleAccessWrapper< std::vector< int > >::iPtr others = ( (tSingleAccessWrapper< std::vector< int > >&) field_174 ).Lock();
	std::vector< tMetaMapNormalIcon > icons;

// MATCH-ONLY: the pointer's operator* (0x00604259) and the vectors' one-element insert (0x005e96ee)
// by the names their addresses have.
#define ICONS( pointer ) ( (std::vector< tMetaMapNormalIcon >&) *(tAccessPointer< int, int >&) pointer )
#define INSERT( vector, icon ) ( (fn_005e907e_owner&) vector ).fn_005e96ee( (int) ( vector ).end(), (int) ( icon ) )
	std::vector< tMetaMapNormalIcon >::iterator it;
	switch( field_1a0 )
	{
	case 0:
		for( it = ICONS( entries ).begin(); it != ICONS( entries ).end(); ++it )
			INSERT( icons, it );
		( (fn_005e908f_owner&) icons ).fn_005e908f( (fn_005eaa12_elem*) icons.end(), (const fn_005eaa12_elem*) ICONS( others ).begin(), (const fn_005eaa12_elem*) ICONS( others ).end() );
		break;
	case 1:
		for( it = ICONS( entries ).begin(); it != ICONS( entries ).end(); ++it )
		{
			if( !( it->field_4c & 0x60 ) )
				INSERT( icons, it );
		}
		( (fn_005e908f_owner&) icons ).fn_005e908f( (fn_005eaa12_elem*) icons.end(), (const fn_005eaa12_elem*) ICONS( others ).begin(), (const fn_005eaa12_elem*) ICONS( others ).end() );
		break;
	case 2:
		for( it = ICONS( entries ).begin(); it != ICONS( entries ).end(); ++it )
		{
			if( !( it->field_4c & 0x60 ) )
				INSERT( icons, it );
		}
		break;
	}
	( (tAccessPointer_0060422e&) entries ).Done();
	( (tAccessPointer_0060422e&) others ).Done();

	fn_005e6dea_map bases;
	fn_005e6dea_map fleets;
	( (fn_004232aa_List*) &field_fc.field_24 )->fn_00423402();
	::fn_005e8efa( &field_fc.field_24 );
	fn_005e8c29( *(const tRect*) param_1 );
	std::map< std::pair< int, int >, tHexPoint > known = ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042ac56();

	for( it = icons.begin(); it != icons.end(); ++it )
	{
		// MATCH-ONLY: the casts call the hex point's first coordinate by the queue's name for the folded
		// getter (0x0055f269); by tHexPoint's the compiler calls it before the viewport's in the third test.
		if( it->field_18.fn_005e8f21() >= field_fc.fn_0055f269()
			&& it->field_18.fn_005e8f21() <= field_fc.fn_0055f269() + field_fc.fn_005e8efa()
			&& ( (tMetaClientMapQueue&) it->field_18 ).fn_0055f269() >= field_fc.fn_005e8efe()
			&& ( (tMetaClientMapQueue&) it->field_18 ).fn_0055f269() <= field_fc.fn_005e8efe() + field_fc.fn_00423402() )
		{
			tMetaMapNormalIcon icon( *it );
			int dy = 0;
			int dx = 0;
			bool own = ( (fn_005b69e9_element&) ( *gObject_0092deb4->fn_004d16b2() ).FUN_0042ac36() ).fn_005b69e9( (int) &tHexPoint( icon.field_18.fn_0055f269(), icon.field_18.fn_005e8f21() ) );
			if( own && ( icon.field_4c & 6 ) )
				icon.field_40 = true;
			// MATCH-ONLY: the original loads this into ecx for the call to 0x005e8be0, which ignores it.
			union
			{
				void (__stdcall *plain)( std::map< std::pair< int, int >, bool >*, char* );
				void (tMetaClientMapPanel::*member)( std::map< std::pair< int, int >, bool >*, char* );
			} mark;
			mark.plain = fn_005e8be0;
			( this->*mark.member )( (std::map< std::pair< int, int >, bool >*) &known, (char*) &icon );

			if( field_1a0 == 0 )
			{
				switch( icon.field_4c )
				{
				case 0x2:	dx = -17;	dy = -28;	break;
				case 0x4:	dx = 17;	dy = 28;	break;
				case 0x9:	icon.field_14 = 3;		break;
				case 0x21:	dx = -27;	dy = 22;	break;
				case 0x41:	dx = 27;	dy = -22;	break;
				case 0x80:	dx = 22;	dy = -38;	break;
				case 0x100:	dx = -34;				break;
				case 0x200:	dy = 38;				break;
				}
			}
			else if( field_1a0 == 1 )
			{
				switch( icon.field_4c )
				{
				case 0x2:	dx = -13;	dy = -22;	break;
				case 0x4:	dx = 13;	dy = 22;	break;
				case 0x9:	icon.field_14 = 4;		break;
				case 0x80:	dx = 17;	dy = -29;	break;
				case 0x100:	dx = -26;				break;
				case 0x200:	dy = 34;				break;
				}
			}
			else if( field_1a0 == 2 )
			{
				if( icon.field_4c == 0x9 )
				{
					icon.field_14 = 5;
					icon.field_50 = fn_00607906( 255, 255, 255 );
				}
				if( ( (fn_005b69e9_element&) icon.field_18 ).fn_005b69e9( (int) &field_1d0 ) )
					icon.field_40 = true;
			}

			*(tPoint*) &icon.field_2c = ( (fn_005e89fd_panel*) this )->fn_005e89fd( icon.field_18 );
			icon.field_2c += dx;
			icon.field_2e += dy;
			if( icon.field_4c != 0x9 )
			{
				if( icon.field_4c != 0x41 )
				{
					if( icon.field_44 == 0 || fn_005e6642( (const fn_005e6642_record&) icon ) )
						( (fn_005e907e_object&) list ).fn_005e907e( (long) &icon );
				}
				else if( icon.field_44 == 0 )
					( (fn_005e907e_object&) fleets.tree().fn_005e9343( std::pair< int, int >( icon.field_18.fn_0055f269(), icon.field_18.fn_005e8f21() ) ) ).fn_005e907e( (long) &icon );
			}
			else if( icon.field_44 == 0 )
			{
				std::vector< fn_005eaa12_elem >& stack = bases.tree().fn_005e9343( std::pair< int, int >( icon.field_18.fn_0055f269(), icon.field_18.fn_005e8f21() ) );
				INSERT( stack, &icon );
			}
		}
	}

	for( fn_005e6dea_map::map_type::const_iterator base = bases.map().begin(); base != bases.map().end(); ( (tTree_005ea14b::iterator&) base ).fn_005ea7c6() )
	{
		std::vector< fn_005eaa12_elem > stack( ( *base ).second );
		int offset = 0;
		int count = 0;
		for( tMetaMapNormalIcon* icon = (tMetaMapNormalIcon*) stack.begin(); icon != (tMetaMapNormalIcon*) stack.end() && count < 3; ++icon, ++count )
		{
			icon->field_2c += offset;
			( (fn_005e907e_object&) list ).fn_005e907e( (long) icon );
			offset -= 18;
		}
	}
	for( fn_005e6dea_map::map_type::const_iterator fleet = fleets.map().begin(); fleet != fleets.map().end(); ( (tTree_005ea14b::iterator&) fleet ).fn_005ea7c6() )
	{
		std::vector< fn_005eaa12_elem > stack( ( *fleet ).second );
		int offset = 0;
		int count = 0;
		for( tMetaMapNormalIcon* icon = (tMetaMapNormalIcon*) stack.begin(); icon != (tMetaMapNormalIcon*) stack.end() && count < 3; ++icon, ++count )
		{
			icon->field_2c += offset;
			( (fn_005e907e_object&) list ).fn_005e907e( (long) icon );
			offset -= 18;
		}
	}
#undef INSERT
#undef ICONS
}

#include <math.h>

// HYPOTHESIS: a two-float vector at the start of its object; the class is not recovered.
class fn_005e7744_vector
{
public:
	void fn_005e7744();
	float x;
	float y;
};

#include "unsorted/fn_005eae60_owner.h"
#include "unsorted/fn_005eae6a_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

// HYPOTHESIS: places the movement arrow: at the screen position of its first hex (+0x18), moved
// towards the edge of the cell that faces its second (+0x2c), with the number of that edge.
// MATCH-ONLY: the casts reach the folded or unnamed getters under the symbols the table has.
// FUNCTION: STARFLEETOP 0x005e7539
void tMetaClientMapPanel::fn_005e7539( const tRect* area, tMovementArrow* object )
{
	tOptex::tGuard guard( &field_dc );

	int width = (int) ( (fn_004232aa_List*) &field_fc.field_24 )->fn_00423402();
	int height = ::fn_005e8efa( &field_fc.field_24 );
	fn_005e8c29( *area );

	tPoint start = ( (fn_005e89fd_panel*) this )->fn_005e89fd( (const tHexPoint&) ( (const nStoredProcedureArguments::tGetCharactersRequest*) object )->fn_0055e877() );
	object->fn_005eae72( start );
	tPoint from = object->fn_005eae6e();
	tPoint to = ( (fn_005e89fd_panel*) this )->fn_005e89fd( *(const tHexPoint*) ( (fn_005eae6a_owner*) object )->fn_005eae6a() );

	fn_005e7744_vector direction;
	direction.x = (float)( from.x - to.x );
	direction.y = (float)( from.y - to.y );
	direction.fn_005e7744();

	int edge;
	int dx = 0;
	int dy = 0;
	if( direction.x == 0.0f && direction.y == 1.0f )
	{
		edge = 0;
		dy = height / -2;
	}
	else if( direction.x == 0.0f && direction.y == -1.0f )
	{
		edge = 3;
		dy = height / 2;
	}
	else if( direction.x < 0.0f && direction.y > 0.0f )
	{
		edge = 1;
		dy = height / -4;
		dx = width / 2;
	}
	else if( direction.x < 0.0f && direction.y < 0.0f )
	{
		edge = 2;
		dy = height / 4;
		dx = width / 2;
	}
	else if( direction.x > 0.0f && direction.y < 0.0f )
	{
		edge = 4;
		dy = height / 4;
		dx = width / -2;
	}
	else if( direction.x > 0.0f && direction.y > 0.0f )
	{
		edge = 5;
		dy = height / -4;
		dx = width / -2;
	}

	object->fn_005eae72( tPoint( object->fn_005eae6e().x + dx, object->fn_005eae6e().y + dy ) );
	( (fn_005eae60_owner*) object )->fn_005eae60( edge );
}

// FUNCTION: STARFLEETOP 0x005e7744
void fn_005e7744_vector::fn_005e7744()
{
	double length = y * y + x * x;
	length = sqrt( length );
	x = (float)( x / length );
	y = (float)( y / length );
}

// HYPOTHESIS: scrolls the viewport one hex in the direction given; the four shorts at +0x198 are
// read as the limits of its corner.
// FUNCTION: STARFLEETOP 0x005e7778
void tMetaClientMapPanel::fn_005e7778( int param_1, const tRect* area )
{
	tOptex::tGuard guard( &field_dc );

	fn_005e8c29( *area );
	tHexPoint corner( field_fc.fn_0058c2e1() );
	corner = fn_005e8acc( corner );
	const tRect* limits = (const tRect*) field_198;
	switch( param_1 )
	{
	case 2:
		corner.fn_005b6b81( corner.fn_005e8f21() + 1 < limits->bottom ? corner.fn_005e8f21() + 1 : limits->bottom );
		break;
	case 1:
		corner.fn_005b6b75( corner.fn_0055f269() - 1 > limits->left ? corner.fn_0055f269() - 1 : limits->left );
		break;
	case 0:
		corner.fn_005b6b75( corner.fn_0055f269() + 1 < limits->right ? corner.fn_0055f269() + 1 : limits->right );
		break;
	case 3:
		corner.fn_005b6b81( corner.fn_005e8f21() - 1 > limits->top ? corner.fn_005e8f21() - 1 : limits->top );
		break;
	}
	field_fc.fn_0054b6cf( (long) &corner );
}

// HYPOTHESIS: the object the smart pointer holds; a 0xc byte base, then its reference count.
class fn_005e78c6_base { public: virtual void vfunction0(); long field_4; long field_8; };
class fn_005e78c6_object : public fn_005e78c6_base, public tRefCount { };

// HYPOTHESIS: the panel's method that stores the flag at 0x18d under the optex; the third argument is unused.
// FUNCTION: STARFLEETOP 0x005e78c6
void tMetaClientMapPanel::fn_005e78c6( tSmartPtr< fn_005e78c6_object > object, int flag, int unused )
{
	tOptex::tGuard guard( &field_dc );

	if( flag == 0 )
	{
		field_18d[ 0 ] = 1;
	}
	else
	{
		field_18d[ 0 ] = 0;
	}
}

#include "unsorted/fn_005e89fd_layout.h"
long __fastcall fn_005c7fb7( class tCurrentTime* param_1 );
int fn_005e4a3c();
int fn_005e4a4d();

// HYPOTHESIS: the hex under a point of the screen, or (-1, -1): x is the address of the point, y is
// not used and arg is the address of a hex that receives the one found, or 0.
// FUNCTION: STARFLEETOP 0x005e7925
tHexPoint tMetaClientMapPanel::fn_005e7925( long x, long y, int arg )
{
	tOptex::tGuard guard( &field_dc );
	tHexPoint result;
	const tPoint* point = (const tPoint*) x;

	// MATCH-ONLY: the original loads the queue into ecx for these two calls; both are claimed as free
	// functions, which ignore it.
	union tOrigin
	{
		int (*plain)();
		int (tMetaClientMapQueue::*member)();
	};
	tOrigin left;
	tOrigin top;
	left.plain = fn_005e4a3c;
	top.plain = fn_005e4a4d;
	if( point->x < ( field_fc.*left.member )() || point->y < ( field_fc.*top.member )()
		|| point->x > ( field_fc.*left.member )() + 521 || point->y > ( field_fc.*top.member )() + 341 )
		return result;

	// MATCH-ONLY: the casts reach the layout's folded getters under the symbols the table has.
	tMetaClientMapQueue* layout = (tMetaClientMapQueue*) &field_fc.field_24;
	int height = ::fn_005e8efa( layout );
	int width = layout->fn_005e8efe();
	int half = layout->fn_0055f269();
	int side = ( (const tHexPoint*) layout )->fn_005e8f21();
	int columns = fn_005e5dde();
	int rows = fn_005e5e01();
	tHexPoint corner( field_fc.fn_0058c2e1() );
	tPoint cell;
	cell.x = corner.fn_0055f269() * width + point->x - fn_005c7fb7( (tCurrentTime*) layout );
	cell.y = corner.fn_005e8f21() * height + point->y - ( (fn_005e89fd_layout*) layout )->fn_005e8f29();
	if( cell.x < 0 || cell.y < 0 || cell.x > columns * width + side * 2 || cell.y > rows * height + half )
		return result;

	result.fn_005b6b75( ( cell.x - side ) / width );
	bool odd = ( result.fn_0055f269() & 1 ) != 0;
	if( odd )
		cell.y -= half;
	if( cell.y >= 0 && cell.y <= rows * height )
	{
		result.fn_005b6b81( cell.y / height );
		int dx = cell.x - result.fn_0055f269() * width;
		int dy = cell.y - result.fn_005e8f21() * height;
		int edge = side * 2;
		float slope = (float) half / (float) edge;
		if( dx < edge )
		{
			if( dy < half - dx * slope )
			{
				result.fn_005b6b75( result.fn_0055f269() - 1 );
				if( !odd )
					result.fn_005b6b81( result.fn_005e8f21() - 1 );
			}
			else if( dy > half + dx * slope )
			{
				result.fn_005b6b75( result.fn_0055f269() - 1 );
				if( odd )
					result.fn_005b6b81( result.fn_005e8f21() + 1 );
			}
		}
		else if( dx > edge * 3 )
		{
			if( dy < half + ( dx - edge * 4 ) * slope )
			{
				result.fn_005b6b75( result.fn_0055f269() + 1 );
				if( !odd )
					result.fn_005b6b81( result.fn_005e8f21() - 1 );
			}
			else if( dy > half - ( dx - edge * 4 ) * slope )
			{
				result.fn_005b6b75( result.fn_0055f269() + 1 );
				if( odd )
					result.fn_005b6b81( result.fn_005e8f21() + 1 );
			}
		}

		if( arg != 0 )
		{
			tSingleAccessWrapper< std::vector< tMetaMapNormalHex > >::iPtr hexes = field_144.Lock();
			int index = result.fn_005e8f21() * field_190 + result.fn_0055f269();
			if( index > -1 && index < ( *hexes ).size() )
				( (tMetaMapNormalHex*) arg )->fn_005e7cf6( *(const tMetaMapNormalHex*) ( (fn_005e8fd2_vector*) &*hexes )->fn_005e8fd2( index ) );
			hexes.Done();
		}
	}
	else
		result.fn_005b6b62( -1, -1 );
	return result;
}

// HYPOTHESIS: the assignment operator of the hex record: the point at +0x4c is one dword.
// FUNCTION: STARFLEETOP 0x005e7cf6
tMetaMapNormalHex& tMetaMapNormalHex::fn_005e7cf6( const tMetaMapNormalHex& other )
{
	tMetaMapSprite::operator=( other );
	*(long*)&m_4c = *(const long*)&other.m_4c;
	*(fn_0053a6cc_map*)&m_50 = *(const fn_0053a6cc_map*)&other.m_50;
	return *this;
}

#line 1147 "MetaViewPortHandler.cpp"
// HYPOTHESIS: the assignment operator, written out: the point at +0x2c is copied as one dword,
// which the class's two shorts do not give in an implicit one.
// FUNCTION: STARFLEETOP 0x005e7d1d
tMetaMapSprite& tMetaMapSprite::operator=( const tMetaMapSprite& other )
{
	field_4 = other.field_4;
	field_14 = other.field_14;
	field_18 = other.field_18;
	*(long*)&field_2c = *(const long*)&other.field_2c;
	field_30 = other.field_30;
	field_34 = other.field_34;
	field_38 = other.field_38;
	field_3c = other.field_3c;
	field_40 = other.field_40;
	field_44 = other.field_44;
	field_48 = other.field_48;
	return *this;
}

// MATCH-ONLY: only 0x005e6091 above needs these names; tPanelMgr.h declares slots of its own.
#undef vfunction16
#undef vfunction17
#include "unsorted/fn_0042a3f3_object.h"
#include "unsorted/fn_005eb3c5_class.h"
#include "unsorted/fn_005ed4c3_owner.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tPanelMgr.h"
#include "Switch/Switch.h"

// MATCH-ONLY: inline as in unsorted/tMetaMapControl.cpp, which claims its out-of-line copy (0x005e41b6).
inline fn_005eb3c5_class::~fn_005eb3c5_class()
{
}

// HYPOTHESIS: shows the move to the hex and asks the map server for it, unless the mission panel or
// the character refuses one now or the character is there already.
// FUNCTION: STARFLEETOP 0x005e7d80
void tMetaClientMapPanel::fn_005e7d80( const tHexPoint& position )
{
	// MATCH-ONLY: 0x0042a3f3 is claimed as void, but this caller tests what it leaves in al.
	bool (fn_0042a3f3_object::*test)() = (bool (fn_0042a3f3_object::*)()) &fn_0042a3f3_object::FUN_0042a3f3;
	fn_0042a480_object& character = *gObject_0092deb4->fn_004d16b2();

	if( ( (fn_005ed4c3_owner*) ( (tPanelMgr*) fn_00607d61() )->dc_GetMissionPanel() )->fn_005ed4c3() )
		return;
	if( ( ( (fn_0042a3f3_object*) &character )->*test )() )
		return;
	bool same = character.FUN_0042abe4().fn_005b69e9( position );
	if( same )
		return;

	fn_005eb3c5_class move( 0, fn_005e5d7a(), position, 120000 );
	fn_005e5ae0( (long) &move );
	if( !( (tPanelMgr*) fn_00607d61() )->dc_GetMissionPanel()->fn_005ed4b8() )
		( (tPanelMgr*) fn_00607d61() )->dc_GetMissionPanel()->fn_005ed50e( -1, 0 );

	nStoredProcedureArguments::tMetaMapMoveRequest request( fMyAddress, 0, character.FUN_0042a9ba(), position, 0 );
	// The member's name is from the validate text; the class still declares it as field_d8.
	tSmartPtr< nSwitch::tAddress >& fMapRelayID = field_d8;
#line 1833
	validate( fMapRelayID );
#line 1209 "MetaViewPortHandler.cpp"
	( (nSwitch::tSwitch*) field_cc )->fn_00714020( fMapRelayID, 6, &request );
}
