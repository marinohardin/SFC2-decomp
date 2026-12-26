// Unit:      unsorted/tMachine.cpp
// Functions: 0x0067eb80 to 0x0067f490, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#define TMACHINE_SPELLED_DELETING_DESTRUCTOR	// MATCH-ONLY: declares the member defined below
#define TMACHINE_WRITTEN_OUT_MEMBERS	// MATCH-ONLY: the members as the destructor expands them
#include "unsorted/tVisGroup.h"
#include "unsorted/c_00678500_assign.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/tControl.h"
#include "Tiger/tsay.h"

extern c_00c690d0_Object *g_00c690d0;
extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980).
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message, ... );
unsigned long fn_00672870();

// HYPOTHESIS: the map at +0x14 of the machine, ids by name; written int as in the symbol of
// the _Lbound (0x00684790) the original shares between its maps.
typedef std::map<tString, int, less_ss> fn_00674170_map;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_00674170_map::_Imp::_Nodeptr fn_00674170_map::_Imp::_Lbound( const tString& _Kv ) const;

// HYPOTHESIS: what the list's pointers reach: an id at +4 and, at +0xfe8, the time it waits for.
struct fn_0067f400_thread
{
	char	pad_000[ 4 ];
	int	field_004;
	char	pad_008[ 0xfe8 - 8 ];
	unsigned long	field_fe8;
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor; written before the destructor
// below was.
// FUNCTION: STARFLEETOP 0x0067eb80
void *tMachine::scalar_deleting_destructor( unsigned char flags )
{
	this->tMachine::~tMachine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// The bytes are the members' destructors, which the compiler expands here.
// FUNCTION: STARFLEETOP 0x0067eba0
c_tMachine_Field04::~c_tMachine_Field04()
{
}

// Takes the asset's description and keeps a copy of its string as a plain character array.
// FUNCTION: STARFLEETOP 0x0067ed50
void tMachine::fn_0067ed50( const c_00678500 &desc )
{
	field_04 = (const c_00678500_members&)desc;
	unsigned int size = field_04.field_28.mStrLen() + 1;
	if ( size > 1 )
	{
		field_54 = (int) new char[ size ];
		memcpy( (char*) field_54, field_04.field_28.mCharStr( 0 ), size );
	}
	else
		field_54 = 0;
}

// FUNCTION: STARFLEETOP 0x0067efb0
void fn_0067efb0( int id, int arg )
{
	if ( g_00c690d0 )
	{
		tControl *control = (tControl *)g_00c690d0->fn_00674750( id );
		if ( control )
		{
			control->vfunction38( -1, arg );
			return;
		}
	}
	if ( !g_00c69414 )
	{
		const char *message = "CallBack: object %d not found\n";
		( (fn_006c9980_Message)LogThreadEvent )( message, id );
		g_00c693a0.mSay( message, id );
	}
}

// FUNCTION: STARFLEETOP 0x0067f010
bool tMachine::fn_0067f010( tVisGroup *group, int *data )
{
	if ( data[ 3 ] && data[ 3 ] != (int)group )
		return false;
	fn_00674170_map *map = (fn_00674170_map *)( (char *)this + 0x14 );
	fn_00674170_map::iterator it = map->find( *(const tString *)data[ 0 ] );
	// MATCH-ONLY: end() is taken from the machine again, not from the pointer above.
	if ( it == ( (fn_00674170_map *)( (char *)this + 0x14 ) )->end() )
		return false;
	fn_0067f090( group, -2, (*it).second );
	return true;
}

// FUNCTION: STARFLEETOP 0x0067f400
void tMachine::fn_0067f400( tVisGroup *group )
{
	for ( std::list< tThread * >::iterator it = field_58.begin(); it != field_58.end(); ++it )
	{
		fn_0067f400_thread *thread = (fn_0067f400_thread *)*it;
		if ( thread && thread->field_fe8 && fn_00672870() >= thread->field_fe8 )
			fn_0067f090( group, -1, thread->field_004 );
	}
}

// FUNCTION: STARFLEETOP 0x0067f450
bool tMachine::fn_0067f450( std::list< tThread * >::iterator &it, int id )
{
	for ( it = field_58.begin(); it != field_58.end(); ++it )
	{
		if ( ( (fn_0067f400_thread *)*it )->field_004 == id )
			return true;
	}
	return false;
}

// HYPOTHESIS: what the list at +0x58 points to: an object whose first virtual is its destructor.
class fn_0067f490_item
{
public:
	virtual ~fn_0067f490_item();
};

// FUNCTION: STARFLEETOP 0x0067f490
tMachine::~tMachine()
{
	for ( std::list< tThread * >::iterator it = field_58.begin(); it != field_58.end(); ++it )
		delete (fn_0067f490_item*) *it;
	if ( field_54 )
		::operator delete( (void*) field_54 );
}
