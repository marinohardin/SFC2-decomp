// Unit:      unsorted/fn_0050CAB5.cpp
// Functions: 0x0050cab5 to 0x0050cef5, 8 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <stdlib.h>
#include <string.h>

#include "Tiger/tbasic.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tbasicsoundfilezip.h"
#include "unsorted/fn_0050de56_element.h"
#include "unsorted/tSndMgr_Miles.h"

// MATCH-ONLY: the list's node allocation is written out in unsorted/fn_00520000.cpp.
template<> std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// FUNCTION: STARFLEETOP 0x0050cab5
fn_0050cb59_object::fn_0050cb59_object()
{
	field_0 = 0xffff;
	field_8 = 0;
	field_2 = 1;
	field_3 = 0;
	field_4 = 0;
	field_3c4 = 0;
}

// FUNCTION: STARFLEETOP 0x0050cb19
tSndZipInfoMgr::~tSndZipInfoMgr()
{
	mDone();
}

// HYPOTHESIS: an entry of the list at +0x18 below: two values and a list, by its destruction only.
struct fn_0050cc11_entry
{
	int					field_0;
	int					field_4;
	std::list<void*>	field_8;
};

// MATCH-ONLY: reaches std::list<int>'s protected _Buynode (0x0052090a), which the linker shares
// between the lists of 4-byte elements.
class fn_0050cddb_access : public std::list<int>
{
public:
	void *fn_0052090a( void *_Narg, void *_Parg ) { return _Buynode( (_Nodeptr)_Narg, (_Nodeptr)_Parg ); }
};

// MATCH-ONLY: calls the shared body by the name it is claimed under, for 0x0050cddb.
template<> inline std::list<fn_0050cc11_entry*>::_Nodeptr std::list<fn_0050cc11_entry*>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	return (_Nodeptr)( (fn_0050cddb_access*)this )->fn_0052090a( _Narg, _Parg );
}

// HYPOTHESIS: four lists, two positions in the last, a number and a name. The first two lists
// allocate nodes of 0x2c bytes; the third holds pointers the destructor deletes. It is probably
// fn_0050cec5_Owner below, which inserts in a list at the same +0x24.
class fn_0050cc11_type
{
public:
	fn_0050cc11_type( unsigned short param_1, const char *param_2 );
	~fn_0050cc11_type();

	// HYPOTHESIS: records a link from param_6 to param_7; the class and the parameters from the
	// call in 0x0050cef5.
	void fn_0050d0fa( unsigned short param_1, const char *param_2, const char *param_3, long param_4, fn_0050cc11_type *param_5, fn_0050cc11_type *param_6, fn_0050cc11_type *param_7 );

	std::list<fn_0050de56_element>	field_0;
	std::list<fn_0050de56_element>	field_c;
	std::list<fn_0050cc11_entry*>	field_18;
	// HYPOTHESIS: the element is a name of 16 bytes (0x0050cec5); long is the type the symbol of
	// the node allocation (0x0042d9c8) has in the table.
	std::list<long>					field_24;
	std::list<long>::iterator		field_30;
	std::list<long>::iterator		field_34;
	unsigned short					field_38;
	char							field_3a[32];
};

typedef char fn_0050cc11_type_size_is_0x5c[ sizeof( fn_0050cc11_type ) == 0x5c ? 1 : -1 ];

// HYPOTHESIS: owns a sound zip directory, a file and a list of the objects above; the other
// members are not known.
class fn_0050cb59_type
{
public:
	~fn_0050cb59_type();

protected:
	char							pad_0[0x60];
	tSndZipInfoMgr					field_60;
	tBasicFile						*field_2b4;
	char							pad_2b8[0x100];
	std::list<fn_0050cc11_type*>	field_3b8;
};

// FUNCTION: STARFLEETOP 0x0050cb59
fn_0050cb59_type::~fn_0050cb59_type()
{
	field_60.mDone();
	if ( field_2b4 )
	{
		field_2b4->mClose();
		field_2b4->mDispose();
		field_2b4 = 0;
	}
	std::list<fn_0050cc11_type*>::iterator it;
	while ( ( it = field_3b8.begin() ) != field_3b8.end() )
	{
		delete *it;
		field_3b8.erase( it );
	}
}

// FUNCTION: STARFLEETOP 0x0050cc11
fn_0050cc11_type::~fn_0050cc11_type()
{
	std::list<fn_0050cc11_entry*>::iterator it;
	while ( ( it = field_18.begin() ) != field_18.end() )
	{
		delete *it;
		field_18.erase( it );
	}
}

void __cdecl fn_007364c0(char *aDest, const char *aSource);

// HYPOTHESIS: class and member types are not known; layout from the bytes only.
class fn_0050cec5_Owner
{
public:
	class tMember
	{
	public:
		void fn_0050deb5(const char **, const char *, char *);
	};

	void fn_0050cec5(const char *);

protected:
	char		pad_0[0x24];
	tMember		field_24;
	const char	*field_28;
};

// FUNCTION: STARFLEETOP 0x0050ccaa
char fn_0050cb59_object::fn_0050ccaa( ParseTabData *param_1 )
{
	long state = 0;
	long count = 0;
	fn_0050cc11_type *entry;
	char *text;

	for ( unsigned long row = 0; row < param_1->vfunction9(); ++row )
	{
		if ( param_1->vfunction8( row, 0, &text ) && *text > ' ' )
		{
			switch ( state )
			{
			case 0:
				{
					char *name = text;
					if ( !param_1->vfunction8( row, 1, &text ) )
						return 0;
					int id = atoi( text );
					if ( !id )
						return 0;
					entry = new fn_0050cc11_type( id, name );
					if ( !entry )
						return 0;
					field_3b8.push_back( (const int&)entry );
					state = 1;
				}
				break;
			case 1:
				count = atoi( text );
				if ( !count )
					return 0;
				state = 2;
				break;
			case 2:
				( (fn_0050cec5_Owner*)entry )->fn_0050cec5( text );
				if ( --count == 0 )
					state = 0;
				break;
			}
		}
	}
	return state == 0;
}

// FUNCTION: STARFLEETOP 0x0050cddb
fn_0050cc11_type::fn_0050cc11_type( unsigned short param_1, const char *param_2 )
{
	assert( param_2 );
	assert( strlen( param_2 ) < 32 );
	field_38 = param_1;
	fn_007364c0( field_3a, param_2 );
	field_30 = field_24.begin();
	field_34 = field_30;
}

// FUNCTION: STARFLEETOP 0x0050cec5
void fn_0050cec5_Owner::fn_0050cec5(const char *aName)
{
	char buf[16];
	fn_007364c0(buf, aName);
	field_24.fn_0050deb5(&aName, field_28, buf);
}

// HYPOTHESIS: 95.78%; only the block order at the end differs. The original places the `return 1`
// block after the three throws of the loop, so the loop closes with a ja over a jmp.
// FUNCTION: STARFLEETOP 0x0050cef5
char fn_0050cb59_object::fn_0050cef5( ParseTabData *param_1, fn_0050cc11_type *param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5 )
{
	char *name;
	char *text;
	char *condition;
	char buffer[32];
	long kind;
	fn_0050cc11_type *from = 0;
	fn_0050cc11_type *to;	// the original does not set it when no name matches; nor buffer at first
	std::list<int>::iterator it;

	if ( param_1->vfunction8( param_3, param_5, &name ) && *name )
	{
		if ( stricmp( name, "LOOP" ) == 0 )
		{
			kind = 0;
			from = param_2;
		}
		else if ( stricmp( name, "END" ) == 0 )
		{
			kind = 1;
			from = param_2;
		}
		else
		{
			kind = 2;
			for ( it = field_3b8.begin(); it != field_3b8.end(); ++it )
			{
				if ( stricmp( ( (fn_0050cc11_type*)*it )->field_3a, name ) == 0 )
				{
					from = (fn_0050cc11_type*)*it;
					break;
				}
			}
		}
		assert( from );

		for ( unsigned long i = 1; i <= param_4; ++i )
		{
			if ( !param_1->vfunction8( param_3 + i, param_5, &text ) || !*text )
				continue;
			param_1->vfunction8( param_3 + i, 0, &condition );
			assert( condition );
			if ( kind == 2 && stricmp( buffer, name ) != 0 )
			{
				fn_007364c0( buffer, text );
				char *end = strstr( buffer, "_" );
				assert( end );
				*end = 0;
				for ( it = field_3b8.begin(); it != field_3b8.end(); ++it )
				{
					if ( stricmp( ( (fn_0050cc11_type*)*it )->field_3a, buffer ) == 0 )
					{
						to = (fn_0050cc11_type*)*it;
						break;
					}
				}
			}
			else
				to = from;
			assert( to );
			param_2->fn_0050d0fa( from->field_38, condition, text, kind, param_2, from, to );
		}
		return 1;
	}
	return 0;
}
