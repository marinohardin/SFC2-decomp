#include <vector>
// MATCH-ONLY: the library's vector as 0x00680710 uses it, its insert declared only: VC6 expands the
// library's own there, where the original calls it (0x0071b780).
namespace std
{
template<> class vector< unsigned long, allocator< unsigned long > >
{
public:
	typedef allocator< unsigned long > _A;
	typedef _A::size_type size_type;
	typedef _A::pointer iterator;

	explicit vector( const _A& _Al = _A() ) : allocator( _Al ), _First( 0 ), _Last( 0 ), _End( 0 ) {}
	~vector()
	{
		allocator.deallocate( _First, _End - _First );
		_First = 0, _Last = 0, _End = 0;
	}
	iterator end() { return ( _Last ); }
	void push_back( const unsigned long& _X ) { insert( end(), 1, _X ); }
	void insert( iterator _P, size_type _M, const unsigned long& _X );

protected:
	_A allocator;
	iterator _First, _Last, _End;
};
}

#include "Tiger/tstring.h"

#include "Tiger/tsay.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;
// HYPOTHESIS: the release diagnostic at 0x006c9980 takes the same format and
// argument as the tSay call immediately following it.
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message, ... );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

// MATCH-ONLY: each switch shows this unit the members that 0x00680710 calls.
#define TOBJBASE_FN_0067D7B0
#define TOBJBASE_FN_00681FA0
#define TMAINSTAGE_FN_00674A00 1
#define TMAINSTAGE_FN_006749F0 1
#define TVISNOTIFIEE_FN_00684900 1
#define TINTERPRETER_FN_00680710 1
#define C_00C690D0_OBJECT_FN_00680710 1
#define TNOTIFIEE_PLAIN_DESTRUCTOR
#include "unsorted/tInterpreter.h"
#include "unsorted/fn_00680420_owner.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tControl.h"
#include "unsorted/tVisStateObject.h"
#include "unsorted/tScrollBox.h"
#include "unsorted/tUIStage.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/tActionUser.h"
#include "unsorted/tActionBase.h"
#include "unsorted/fn_00571a58_owner.h"

extern c_00c690d0_Object *g_00c690d0;
int fn_00675ec0( const tString &name );
unsigned long fn_00672870();
void fn_0067efb0( int id, int arg );
void fn_0067f830( tVisObject *object, const char *name, int a, int b, int c );
void fn_0067fc40( tVisObject *object, const char *name );
void fn_0067fe30( tVisObject *object, const char *name );
void fn_0067ff90( tVisObject *object, const char *name );
// HYPOTHESIS: 0x0067f830 answers what the interpreter has to wait for, or 0; the symbol its other
// callers gave it returns nothing.
typedef int (*fn_0067f830_Call)( tVisObject *object, const char *name, int a, int b, int c );

// HYPOTHESIS: the text an empty message starts from, as in unsorted/c_00692f60_Error.h, whose
// g_00c690d0 has another type than the one here.
extern const char g_0083b344[];

// HYPOTHESIS: a warning, on the empty debug print and in the log; its arguments are evaluated twice.
#define fn_00680710_WARN( args ) \
	if ( !g_00c69414 ) \
	{ \
		( (fn_006c9980_Message)LogThreadEvent ) args; \
		g_00c693a0.mSay args; \
	}

// HYPOTHESIS: the stage's object of an id, and the same made under a parent when there is none.
inline tVisObject *fn_00680710_find( int id )
{
	return g_00c690d0 ? (tVisObject *)g_00c690d0->fn_00674750( id ) : 0;
}
inline tVisObject *fn_00680710_make( int id, tVisObject *parent )
{
	return g_00c690d0 ? g_00c690d0->fn_00674800( id, (c_00c690d0_Object *)parent ) : 0;
}
// HYPOTHESIS: starts the stage's change of scene; nothing to wait for when there is no stage.
inline int fn_00680710_change( void *from, void *to, int flags, int a, int b, int c, void (*callback)( int, int ), int id, int thread )
{
	return g_00c690d0 ? g_00c690d0->fn_00674270( *(const std::vector< tVisObject * > *)from, *(const std::vector< int > *)to, flags, a, b, c, callback, id, thread ) : 1;
}

// HYPOTHESIS: three words 0x0067f830 takes by address.
struct fn_00680710_triple
{
	int	field_0;
	int	field_4;
	int	field_8;
};

// HYPOTHESIS: an inline of the original's: the same four stores through a pointer open 0x006805d0's
// failure.
inline void fn_00680710_clear( tInterpreter_Result &result )
{
	result.field_00 = 0;
	result.field_04 = 0;
	result.field_14 = 0;
	result.field_08[0] = 0;
}

// The next byte of the code, by the class its reader is claimed on, and the object that runs it.
#define fn_00680710_READ() ( (fn_00680420_owner *)this )->fn_00680480()
#define fn_00680710_SELF ( (tVisObject *)field_FC8 )

// Runs the code from an offset until it ends, waits or gives up its turn.
// FUNCTION: STARFLEETOP 0x00680710
tInterpreter_Result tInterpreter::fn_00680710( int start, int value )
{
	fn_00680710_clear( field_FCC );
	field_FEC = 0;
	field_FE4 = start + value;
	field_FC4 = 0;
	field_FC0 = 3;
	for ( ;; )
	{
		unsigned char op = fn_00680710_READ();
		switch ( op )
		{
		case 0x07:
		{
			int *address = (int *)fn_00680570();
			if ( address )
				fn_00680550( *address );
			else
				fn_00680550( 0 );
			break;
		}
		case 0x13:
		{
			tString *text = (tString *)fn_00680570();
			tString *copy = new tString;
			if ( text )
				*copy = *text;
			fn_00680550( (int)copy );
			break;
		}
		case 0x08:
			fn_00680550( (short)fn_006804a0() );
			break;
		case 0x11:
			fn_00680550( fn_006804d0() );
			break;
		case 0x15:
		{
			char *text = fn_00680520();
			tString *copy = new tString;
			*copy = text;
			fn_00680550( (int)copy );
			break;
		}
		case 0x1a:
			fn_00680550( (int)( (fn_00680420_owner *)this )->fn_00680460( fn_006804a0() ) );
			break;
		case 0x09:
		{
			int word = fn_00680570();
			int *address = (int *)fn_00680570();
			if ( address )
				*address = word;
			break;
		}
		case 0x14:
		{
			tString *text = (tString *)fn_00680570();
			tString *variable = (tString *)fn_00680570();
			if ( variable && text )
				*variable = *text;
			delete text;
			break;
		}
		case 0x17:
		{
			unsigned char kind = fn_00680710_READ();
			tString *right = (tString *)fn_00680570();
			tString *left = (tString *)fn_00680570();
			fn_00681aa0( kind, right, left );
			break;
		}
		case 0x00:
			fn_00680550( fn_00680570() + fn_00680570() );
			break;
		case 0x01:
		{
			int right = fn_00680570();
			int left = fn_00680570();
			fn_00680550( left - right );
			break;
		}
		case 0x03:
		{
			int right = fn_00680570();
			int left = fn_00680570();
			fn_00680550( left / right );
			break;
		}
		case 0x02:
			fn_00680550( fn_00680570() * fn_00680570() );
			break;
		case 0x04:
			fn_00680550( fn_00680570() == fn_00680570() );
			break;
		case 0x05:
		{
			int right = fn_00680570();
			int left = fn_00680570();
			fn_00680550( left < right );
			break;
		}
		case 0x06:
		{
			int right = fn_00680570();
			int left = fn_00680570();
			fn_00680550( left > right );
			break;
		}
		case 0x1d:
			fn_00680550( fn_00680570() && fn_00680570() );
			break;
		case 0x1e:
			fn_00680550( fn_00680570() || fn_00680570() );
			break;
		case 0x1c:
			fn_00680550( !fn_00680570() );
			break;
		case 0x0d:
			field_FE4 = (short)fn_006804a0();
			break;
		case 0x0e:
		{
			int target = (short)fn_006804a0();
			if ( !fn_00680570() )
				field_FE4 = target;
			break;
		}
		case 0x0f:
			return field_FCC;
		case 0x10:
			fn_00680550( -fn_00680570() );
			break;
		case 0x12:
		{
			int number = fn_00680570();
			fn_00680710_WARN( ( "%d", number ) )
			break;
		}
		case 0x16:
			if ( field_10 < 0x98 )
			{
				fn_00680710_WARN( ( "%s", fn_00680520() ) )
			}
			else
			{
				tString *text = (tString *)fn_00680570();
				if ( text )
				{
					fn_00680710_WARN( ( "%s", text->mCharStr() ) )
					delete text;
				}
				else
				{
					fn_00680710_WARN( ( g_0083b344 ) )
				}
			}
			break;
		case 0x19:
			break;
		case 0x20:
			fn_00680550( (int)fn_00680710_find( fn_00680710_SELF->fn_0067cc50( fn_006804d0() ) ) );
			break;
		case 0x2f:
			fn_00680550( fn_00680710_SELF->fn_0067cc50( fn_006804d0() ) );
			break;
		case 0x3c:
			if ( field_10 < 0x98 )
			{
				tString name( fn_00680520() );
				fn_00680550( fn_00675ec0( name ) );
			}
			else
			{
				tString *name = (tString *)fn_00680570();
				int id = fn_00675ec0( *name );
				if ( !id )
				{
					fn_00680710_WARN( ( "does not recognize object named '%s'\n", name->mCharStr() ) )
				}
				delete name;
				fn_00680550( id );
			}
			break;
		case 0x3b:
			if ( field_10 < 0x98 )
			{
				tString name( fn_00680520() );
				fn_00680550( (int)fn_00680710_find( fn_00675ec0( name ) ) );
			}
			else
			{
				tString *name = (tString *)fn_00680570();
				tVisObject *object = fn_00680710_find( fn_00675ec0( *name ) );
				if ( !object )
				{
					fn_00680710_WARN( ( "could not find object named '%s'\n", name->mCharStr() ) )
				}
				delete name;
				fn_00680550( (int)object );
			}
			break;
		case 0x21:
			fn_00680550( (int)field_FC8 );
			break;
		case 0x30:
			fn_00680550( field_FC8->field_48 );
			break;
		case 0x22:
			fn_00680550( (int)fn_00680710_SELF->field_0C );
			break;
		case 0x31:
		{
			tVisObject *parent = fn_00680710_SELF->field_0C;
			if ( parent )
				fn_00680550( parent->field_48 );
			else
				fn_00680550( 0 );
			break;
		}
		case 0x23:
		case 0x24:
		{
			int y = fn_00680570();
			int x = fn_00680570();
			tVisObject *object = (tVisObject *)fn_00680570();
			if ( object )
				object->vfunction7( x, y );
			break;
		}
		case 0x40:
		case 0x41:
		{
			tVisObject *other = (tVisObject *)fn_00680570();
			tVisObject *object = (tVisObject *)fn_00680570();
			if ( other && object )
			{
				if ( other->field_0C != object->field_0C )
				{
					fn_00680710_WARN( ( "Move: objects don't have a common parent\n" ) )
				}
				else if ( op == 0x41 )
					other->field_0C->fn_0067d7b0( object, other );
				else
					other->field_0C->fn_0067d870( object, other );
			}
			else
			{
				fn_00680710_WARN( ( "bad object(s) in Move command\n" ) )
			}
			break;
		}
		case 0x25:
		{
			tVisObject *object = (tVisObject *)fn_00680570();
			if ( object )
				object->vfunction18();
			break;
		}
		case 0x26:
		{
			tVisObject *object = (tVisObject *)fn_00680570();
			if ( object )
				object->fn_0067ce90();
			break;
		}
		case 0x3e:
		{
			tVisStateObject *control = dynamic_cast< tVisStateObject * >( (tObjBase *)fn_00680570() );
			if ( control )
				control->vfunction15( true );
			break;
		}
		case 0x3f:
		{
			tVisStateObject *control = dynamic_cast< tVisStateObject * >( (tObjBase *)fn_00680570() );
			if ( control )
				control->vfunction15( false );
			break;
		}
		case 0x32:
		{
			int y = fn_00680570();
			int x = fn_00680570();
			tScrollBox *box = dynamic_cast< tScrollBox * >( (tObjBase *)fn_00680570() );
			if ( box )
				box->fn_006883e0( -x, -y );
			break;
		}
		case 0x33:
		{
			int y = fn_00680570();
			int x = fn_00680570();
			tScrollBox *box = dynamic_cast< tScrollBox * >( (tObjBase *)fn_00680570() );
			if ( box )
				box->fn_00688440( x, y );
			break;
		}
		case 0x27:
		{
			int id = fn_00680570();
			tVisObject *object = fn_00680710_make( id, (tVisObject *)g_00c690d0 );
			if ( object )
				( (tControl *)object )->vfunction40();
			break;
		}
		case 0x38:
		case 0x39:
		case 0x3a:
		{
			unsigned long shown = 0;
			int hidden = 0;
			int b = 0;
			int a = 0;
			int c = 0;
			int flags = fn_00680710_READ();
			if ( flags & 0x20 )
				c = fn_00680570();
			if ( flags & 0x80 )
				b = fn_00680570();
			if ( flags & 0x40 )
				a = fn_00680570();
			flags &= 0x1f;
			std::vector< unsigned long > from;
			std::vector< unsigned long > to;
			if ( op != 0x39 )
			{
				int count = (short)fn_006804a0();
				for ( int i = 0; i < count; i++ )
				{
					shown = fn_00680570();
					if ( shown )
						to.push_back( shown );
				}
			}
			if ( op != 0x38 )
			{
				int count = (short)fn_006804a0();
				for ( int i = 0; i < count; i++ )
				{
					hidden = fn_00680570();
					// MATCH-ONLY: the cast names the folded insert (0x005de471) by its one symbol.
					if ( hidden )
						( (fn_00571a58_owner &)from ).fn_005de471( (fn_00571a58_inner *)from.end(), 1, (int)&hidden );
				}
			}
			if ( !fn_00680710_change( &from, &to, flags, a, b, c, fn_0067efb0, field_FC8->field_48, field_04 ) )
				return fn_00680590();
			break;
		}
		case 0x2e:
		{
			int id = fn_00680570();
			tVisObject *object = fn_00680710_find( id );
			if ( !object )
				object = fn_00680710_make( id, fn_00680710_SELF );
			if ( object )
				( (tControl *)object )->vfunction40();
			break;
		}
		case 0x46:
			fn_00680570();
		case 0x45:
		{
			tVisObject *parent = (tVisObject *)fn_00680570();
			int id = fn_00680570();
			if ( parent && id && !fn_00680710_find( id ) )
				fn_00680710_make( id, parent );
			break;
		}
		case 0x51:
		{
			tVisObject *parent = (tVisObject *)fn_00680570();
			int id = fn_00680570();
			if ( parent && id && !fn_00680710_find( id ) )
			{
				tScrollBox *box = dynamic_cast< tScrollBox * >( (tObjBase *)parent );
				if ( box )
					box->fn_00688aa0( id );
				else
				{
					fn_00680710_WARN( ( "Cannot append child: object %d is not a scroll box\n", parent->field_48 ) )
				}
			}
			break;
		}
		case 0x2b:
			if ( g_00c690d0 )
				( (tMainStage *)g_00c690d0 )->fn_006749a0( (long)field_FC8 );
			break;
		case 0x2a:
		{
			tVisObject *object = fn_00680710_find( fn_00680570() );
			if ( object && g_00c690d0 )
				( (tMainStage *)g_00c690d0 )->fn_006749f0( object );
			break;
		}
		case 0x44:
		{
			tVisObject *object = (tVisObject *)fn_00680570();
			if ( object && g_00c690d0 )
				( (tMainStage *)g_00c690d0 )->fn_00674a00( object );
			break;
		}
		case 0x4c:
			fn_00680650( 1 );
			break;
		case 0x4b:
		{
			int wanted = fn_00680710_READ();
			int word = fn_00680570();
			fn_00680650( wanted );
			fn_00680550( word );
			break;
		}
		case 0x1b:
			fn_006825b0( fn_00680710_READ() );
			break;
		case 0x2c:
		{
			fn_00680710_triple to = { 0 };
			fn_00680710_triple from = { 0 };
			int rate = 0;
			int waited;
			int flags = fn_00680710_READ();
			if ( flags & 4 )
			{
				to.field_8 = fn_00680570();
				to.field_0 = fn_00680570();
				to.field_4 = fn_00680570();
			}
			if ( flags & 2 )
			{
				from.field_8 = fn_00680570();
				from.field_0 = fn_00680570();
				from.field_4 = fn_00680570();
			}
			if ( flags & 1 )
				rate = fn_00680570();
			if ( field_10 < 0x98 )
				waited = ( (fn_0067f830_Call)fn_0067f830 )( fn_00680710_SELF, fn_00680520(), rate, (int)&from, (int)&to );
			else
			{
				tString *name = (tString *)fn_00680570();
				waited = ( (fn_0067f830_Call)fn_0067f830 )( fn_00680710_SELF, name->mCharStr(), rate, (int)&from, (int)&to );
				delete name;
			}
			if ( waited && ( flags & 8 ) )
			{
				field_FCC.field_04 = 2;
				field_FCC.field_14 = waited;
			}
			break;
		}
		case 0x36:
			if ( field_10 < 0x98 )
				fn_0067fe30( fn_00680710_SELF, fn_00680520() );
			else
			{
				tString *name = (tString *)fn_00680570();
				fn_0067fe30( fn_00680710_SELF, name->mCharStr() );
				delete name;
			}
			break;
		case 0x35:
			if ( field_10 < 0x98 )
				fn_0067ff90( fn_00680710_SELF, fn_00680520() );
			else
			{
				tString *name = (tString *)fn_00680570();
				fn_0067ff90( fn_00680710_SELF, name->mCharStr() );
				delete name;
			}
			break;
		case 0x37:
		{
			tString *name = (tString *)fn_00680570();
			if ( name && name->mStrLen() )
			{
				tActionUser user;
				user.fn_00684900( name->mCharStr() );
				if ( user.field_0x4 )
				{
					tActionBase *action = dynamic_cast< tActionBase * >( user.field_0x4 );
					if ( action && action->m18 == 0 )
					{
						if ( user.field_0x4 )
							( (tActionBase *)user.field_0x4 )->vfunction2( &user, 1 );
					}
					else
					{
						fn_00680710_WARN( ( "'%s' is not an action or not active\n", name->mCharStr() ) )
					}
				}
				else
				{
					fn_00680710_WARN( ( "'%s' is not understood\n", name->mCharStr() ) )
				}
			}
			break;
		}
		case 0x2d:
			if ( field_10 < 0x98 )
				fn_0067fc40( fn_00680710_SELF, fn_00680520() );
			else
			{
				tString *name = (tString *)fn_00680570();
				if ( name )
				{
					fn_0067fc40( fn_00680710_SELF, name->mCharStr() );
					delete name;
				}
			}
			break;
		case 0x47:
		{
			tVisObject *object = (tVisObject *)fn_00680570();
			if ( object )
			{
				if ( object->vfunction11() )
				{
					if ( object->vfunction2( object ) )
						object->vfunction12();
				}
				else
				{
					fn_00680710_WARN( ( "Object %d does not take focus\n", object->field_48 ) )
				}
			}
			break;
		}
		case 0x34:
			field_FCC = fn_00680590();
			field_FCC.field_00 = field_FE4 - start;
			field_FCC.field_04 = 3;
			field_FCC.field_08[2] = fn_00680570();
			field_FCC.field_08[0] = fn_00680570();
			field_FCC.field_08[1] = fn_00680570();
			return field_FCC;
		case 0x42:
		{
			int delay = fn_00680570();
			if ( delay > 0 )
			{
				field_FE8 = fn_00672870() + delay;
				return fn_00680590();
			}
			break;
		}
		case 0x4d:
		case 0x4e:
		case 0x4f:
			fn_00681c20( op );
			break;
		case 0x50:
			fn_00681d60( fn_00680710_READ() );
			break;
		case 0x3d:
			( (tMainStage *)g_00c690d0 )->vfunction39();
			break;
		case 0x43:
			field_FEC = fn_006804a0();
			break;
		default:
			fn_00680710_WARN( ( "UNDEFINED OP CODE %d\n", op ) )
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00681aa0
iTruth tInterpreter::fn_00681aa0( int op, tString *right, tString *left )
{
    if ( op != 0 ) {
        if ( op > 3 && op <= 6 ) {
            if ( right && left ) {
                switch ( op ) {
                    case 4: fn_00680550( *right == *left ); break;
                    case 5: fn_00680550( *left < *right ); break;
                    case 6: fn_00680550( *right < *left ); break;
                }
            }
            else {
                fn_00680550( 0 );
            }
            delete right;
            delete left;
        }
        else {
            if ( !g_00c69414 ) {
                const char *message = "bad tString op: %d\n";
                ( (fn_006c9980_Message)LogThreadEvent )( message, op );
                g_00c693a0.mSay( message, op );
            }
            if ( !right ) {
                right = left;
            }
            else {
                delete left;
            }
            if ( !right ) {
                right = new tString;
            }
            fn_00680550( (int)right );
            return 0;
        }
    }
    else {
        if ( left && right ) {
            *left += *right;
        }
        fn_00680550( (int)left );
        delete right;
    }
    return 1;
}

#include "unsorted/tEvtMgr.h"

// Sends an event: without an action through the event manager, with one straight to the target, as
// a mouse event at its centre or as a scroll event.
// FUNCTION: STARFLEETOP 0x00681c20
void tInterpreter::fn_00681c20( int op )
{
	int action = -1;
	tObjBase *target = 0;
	int *data = 0;
	if ( op == 0x4f )
	{
		action = fn_00680710_READ();
		target = (tObjBase *)fn_00680570();
	}
	else if ( op == 0x4e )
		target = (tObjBase *)fn_00680570();

	int kind = fn_00680710_READ();
	if ( kind == 8 )
		kind = fn_00680570();
	int value;
	switch ( kind )
	{
	case 1:
		value = fn_00680570();
		data = &value;
		break;
	case 7:
		data = (int *)fn_00680570();
		break;
	}

	if ( action == -1 )
	{
		int event = fn_00680570();
		g_00c69828.fn_00693400( (int)field_FC8, 0x15, event, target, kind, data );
	}
	else if ( target )
	{
		tRect area = target->field_34;
		int y = ( area.top + area.bottom ) / 2;
		int x = ( area.left + area.right ) / 2;
		c_tListBox_Base_Event event;
		event.field_00 = 0;
		event.field_04 = x;
		event.field_08 = y;
		switch ( action )
		{
		case 2:
			event.field_00 = 9;
			event.field_04 = x;
			event.field_08 = y;
			event.field_0C = target->field_48;
			event.field_10 = target;
			event.field_14 = 1;
			break;
		case 6:
			event.field_00 = 1;
			break;
		case 7:
			event.field_00 = 4;
			break;
		default:
			return;
		}
		target->vfunction31( &event );
	}
}

#include <stdio.h>
#include <stdlib.h>

// FUNCTION: STARFLEETOP 0x00681d60
void tInterpreter::fn_00681d60( int op )
{
    switch ( op ) {
        case 1: {
            char text[20];
            sprintf( text, "%d", fn_00680570() );
            fn_00680550( (int)new tString( text ) );
            break;
        }
        case 3: {
            tString *s = (tString *)fn_00680570();
            if ( s ) {
                fn_00680550( atoi( s->mCharStr() ) );
                delete s;
            }
            else {
                fn_00680550( 0 );
            }
            break;
        }
        case 5: {
            tString *s = (tString *)fn_00680570();
            if ( s ) {
                fn_00680550( s->mStrLen() );
                delete s;
            }
            else {
                fn_00680550( 0 );
            }
            break;
        }
        case 2:
            fn_00680550( abs( fn_00680570() ) );
            break;
        case 4: {
            fn_00680480();
            int length = fn_00680570();
            int start = fn_00680570();
            tString *s = (tString *)fn_00680570();
            tString *part;
            if ( s ) {
                part = new tString( s->substr( start, length ) );
                delete s;
            }
            else {
                part = new tString;
            }
            fn_00680550( (int)part );
            break;
        }
        case 6: {
            int found = -1;
            int start = fn_00680570();
            tString *needle = (tString *)fn_00680570();
            tString *s = (tString *)fn_00680570();
            if ( needle && s ) {
                found = s->find( *needle, start );
            }
            fn_00680550( found );
            delete needle;
            delete s;
            break;
        }
    }
}

// Reads (0x48) or sets (0x49) an object's member by its name; false when the object has none.
// FUNCTION: STARFLEETOP 0x00681fa0
bool tInterpreter::fn_00681fa0( tObjBase *object, int op, const tString &name )
{
	bool done = false;
	int type = 0;
	if ( op == 0x48 || op == 0x49 )
	{
		int kind;
		if ( name == "value" && object->vfunction19() )
			kind = 1;
		else if ( name == "text" && object->vfunction22() )
			kind = 7;
		else
			kind = object->vfunction25( name );
		if ( kind == 1 )
		{
			if ( op == 0x48 )
			{
				type = 1;
				op = 7;
			}
			else
				op = 9;
		}
		else if ( kind == 7 )
		{
			if ( op == 0x48 )
			{
				type = 7;
				op = 0x13;
			}
			else
				op = 0x14;
		}
		else
		{
			fn_00680710_WARN( ( "bad object type!\n" ) )
			return false;
		}
	}

	if ( name == "text" )
	{
		if ( op == 0x14 )
		{
			tString *text = (tString *)fn_00680570();
			if ( text )
			{
				object->vfunction24( *text );
				delete text;
			}
			done = true;
		}
		else if ( op == 0x13 )
		{
			tString *text = new tString;
			*text = *(const tString *)object->vfunction23();
			fn_00680550( (int)text );
			done = true;
		}
	}
	else if ( name == "value" )
	{
		if ( op == 9 )
		{
			object->vfunction21( fn_00680570() );
			done = true;
		}
		else if ( op == 7 )
		{
			fn_00680550( object->vfunction20() );
			done = true;
		}
	}
	else
	{
		int value;
		switch ( op )
		{
		case 7:
			done = object->vfunction29( (int)&name, &value );
			if ( done )
				fn_00680550( value );
			break;
		case 9:
			value = fn_00680570();
			done = object->vfunction27( name, value );
			if ( !done )
				fn_00680550( value );
			break;
		case 0x13:
		{
			tString *text = new tString;
			done = object->vfunction28( (int)&name, text );
			if ( done )
				fn_00680550( (int)text );
			else
				delete text;
			break;
		}
		case 0x14:
		{
			tString *text = (tString *)fn_00680570();
			done = object->vfunction26( name, text );
			if ( !done )
				fn_00680550( (int)text );
			else
				delete text;
			break;
		}
		}
	}
	if ( type )
		fn_00680550( type );
	return done;
}

#include "unsorted/tValueI.h"

// Reads (0x48) or sets (0x49) the value object a name is connected to; false when it holds neither
// a number nor a text.
// FUNCTION: STARFLEETOP 0x006822c0
bool tInterpreter::fn_006822c0( tNotifier *connector, int op )
{
	bool done = false;
	int type = 0;
	if ( op == 0x48 || op == 0x49 )
	{
		if ( dynamic_cast< tValue<long> * >( connector ) )
		{
			if ( op == 0x48 )
			{
				type = 1;
				op = 7;
			}
			else
				op = 9;
		}
		else if ( dynamic_cast< tValueI<tString> * >( connector ) )
		{
			if ( op == 0x48 )
			{
				type = 7;
				op = 0x13;
			}
			else
				op = 0x14;
		}
		else
		{
			fn_00680710_WARN( ( "bad connector type!\n" ) )
			return false;
		}
	}

	switch ( op )
	{
	case 7:
	case 9:
	{
		tValue<long> *number = dynamic_cast< tValue<long> * >( connector );
		if ( number )
		{
			if ( op == 7 )
				fn_00680550( number->m18 );
			else
				number->vfunction2( fn_00680570() );
			done = true;
		}
		break;
	}
	case 0x13:
	case 0x14:
	{
		tValueI<tString> *string = dynamic_cast< tValueI<tString> * >( connector );
		if ( string )
		{
			if ( op == 0x13 )
			{
				tString *text = new tString;
				*text = string->m18;
				fn_00680550( (int)text );
			}
			else
			{
				tString *text = (tString *)fn_00680570();
				if ( text )
				{
					string->vfunction2( *text );
					delete text;
				}
			}
			done = true;
		}
		break;
	}
	}
	if ( done && type )
		fn_00680550( type );
	return done;
}

// FUNCTION: STARFLEETOP 0x006824c0
bool fn_006824c0( tString &name, tString &prefix, tString &suffix )
{
	int32 split = name.find( ".", 0 );
	int32 length = name.mStrLen();
	if ( split < 0 )
	{
		prefix = name;
		suffix = "";
		return false;
	}

	prefix = name.substr( 0, split );
	suffix = name.substr( split + 1, length - split );
	return true;
}

// Runs an operation on the two typed values on top of the stack, prints one (0x4a), or reads or
// sets the member that "object.member" names, on an object or on a value object.
// FUNCTION: STARFLEETOP 0x006825b0
void tInterpreter::fn_006825b0( int op )
{
	tString name;
	tString member;
	if ( op <= 6 && op >= 0 )
	{
		int leftType = fn_00680570();
		int left = fn_00680570();
		int rightType = fn_00680570();
		int right = fn_00680570();
		if ( rightType != leftType )
		{
			if ( rightType == 7 )
				delete (tString *)right;
			if ( leftType == 7 )
				delete (tString *)left;
			fn_00680710_WARN( ( "opValueOp: type mismatch %d != %d (op: %d)\n", rightType, leftType, op ) )
			fn_00680550( 0 );
			fn_00680550( 1 );
		}
		else if ( rightType == 7 )
		{
			iTruth compared = fn_00681aa0( op, (tString *)right, (tString *)left );
			if ( op != 0 && compared )
				fn_00680550( 1 );
			else
				fn_00680550( 7 );
		}
		else if ( rightType == 1 )
		{
			switch ( op )
			{
			case 0:
				fn_00680550( right + left );
				break;
			case 1:
				fn_00680550( left - right );
				break;
			case 3:
				fn_00680550( right / left );
				break;
			case 2:
				fn_00680550( right * left );
				break;
			case 4:
				fn_00680550( right == left );
				break;
			case 5:
				fn_00680550( right < left );
				break;
			case 6:
				fn_00680550( right > left );
				break;
			}
			fn_00680550( 1 );
		}
		return;
	}

	if ( op == 0x4a )
	{
		switch ( fn_00680570() )
		{
		case 1:
		{
			int number = fn_00680570();
			fn_00680710_WARN( ( "%d", number ) )
			break;
		}
		case 7:
		{
			tString *text = (tString *)fn_00680570();
			if ( text )
			{
				fn_00680710_WARN( ( "%s", text->mCharStr() ) )
				delete text;
			}
			break;
		}
		default:
			fn_00680570();
			break;
		}
		return;
	}

	if ( op == 0x49 )
	{
		int type = fn_00680570();
		if ( type == 1 )
			op = 9;
		else if ( type == 7 )
			op = 0x14;
	}
	tString *path;
	if ( op == 0x14 || op == 9 )
	{
		int value = fn_00680570();
		path = (tString *)fn_00680570();
		fn_00680550( value );
	}
	else
		path = (tString *)fn_00680570();

	if ( !fn_006824c0( *path, name, member ) )
		return;

	tObjBase *object = 0;
	int id = 0;
	if ( name == "my" )
		object = (tObjBase *)field_FC8;
	else
		id = fn_00675ec0( name );

	bool done = false;
	if ( !object && !id )
	{
		tVisNotifiee *user = new tVisNotifiee;
		user->fn_00684900( path->mCharStr() );
		if ( user->field_0x4 )
			done = fn_006822c0( user->field_0x4, op );
	}
	else
	{
		if ( !object )
			object = (tObjBase *)fn_00680710_find( id );
		if ( object )
			done = fn_00681fa0( object, op, member );
	}
	if ( done )
		return;

	if ( op == 0x49 )
	{
		switch ( fn_00680570() )
		{
		case 1:
			op = 9;
			break;
		case 7:
			op = 0x14;
			break;
		}
	}
	switch ( op )
	{
	case 7:
	case 0x48:
		fn_00680550( 0 );
		if ( op == 0x48 )
			fn_00680550( 1 );
		break;
	case 9:
		fn_00680570();
		break;
	case 0x13:
		fn_00680550( (int)new tString );
		break;
	case 0x14:
		delete (tString *)fn_00680570();
		break;
	}
}
