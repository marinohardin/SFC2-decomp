#include "Common/Thread/Optex.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00571a58_owner.h"
#include <sstream>
#include "unsorted/tClientCharacter.h"
#include "unsorted/tMetaClientPlayerListPanel.h"
#include "unsorted/tAccessPointer_0060422e.h"
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }	// The SDK's inline tOptex destructor, as in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp. MATCH-ONLY: the SDK declares no throw(); 0x00603d8f otherwise keeps an unwind state store. One line keeps the line numbers. HYPOTHESIS: it belongs in Common/Thread/Optex.h once every unit agrees.
// HYPOTHESIS: the list object at +0x13c; slot 44 returns its count, slot 59 the item at an index.
class fn_006037fc_list
{
public:
	virtual void fn_slot0();
	virtual void fn_slot1();
	virtual void fn_slot2();
	virtual void fn_slot3();
	virtual void fn_slot4();
	virtual void fn_slot5();
	virtual void fn_slot6();
	virtual void fn_slot7();
	virtual void fn_slot8();
	virtual void fn_slot9();
	virtual void fn_slot10();
	virtual void fn_slot11();
	virtual void fn_slot12();
	virtual void fn_slot13();
	virtual void fn_slot14();
	virtual void fn_slot15();
	virtual void fn_slot16();
	virtual void fn_slot17();
	virtual void fn_slot18();
	virtual void fn_slot19();
	virtual void fn_slot20();
	virtual void fn_slot21();
	virtual void fn_slot22();
	virtual void fn_slot23();
	virtual void fn_slot24();
	virtual void fn_slot25();
	virtual void fn_slot26();
	virtual void fn_slot27();
	virtual void fn_slot28();
	virtual void fn_slot29();
	virtual void fn_slot30();
	virtual void fn_slot31();
	virtual void fn_slot32();
	virtual void fn_slot33();
	virtual void fn_slot34();
	virtual void fn_slot35();
	virtual void fn_slot36();
	virtual void fn_slot37();
	virtual void fn_slot38();
	virtual void fn_slot39();
	virtual void fn_slot40();
	virtual void fn_slot41();
	virtual void fn_slot42();
	virtual void fn_slot43();
	virtual int fn_count();
	virtual void fn_slot45();
	virtual void fn_slot46();
	virtual void fn_slot47();
	virtual void fn_slot48();
	virtual void fn_slot49();
	virtual void fn_slot50();
	virtual void fn_slot51();
	virtual void fn_slot52();
	virtual void fn_slot53();
	virtual void fn_slot54( const tString& name, int a, int b, int index );
	virtual void fn_slot55( int index );
	virtual tString* fn_slot56( int index );
	virtual void fn_slot57( int index, int value );
	virtual void fn_slot58();
	virtual void* fn_item( int index );
};

// HYPOTHESIS: an object holding an optex at +0xb8 and a vector of owned pointers at +0x150;
// the owning class is not recovered.
class fn_006032e7_object
{
public:
	void fn_006032e7();
	void fn_005ff7ac();
	void** fn_006033e7( const db::tID& id );
	void** fn_00603486( const std::string& name );
	void fn_00603713( fn_0042a480_object* character );
	void fn_00603978( void* record );
	void fn_0060378d( int* message );
	int fn_006037fc( int* record );
	void fn_00603873( const std::string& name, int a, int b );
	void fn_00603575( int* record );
	void fn_00603a08( int index, int value );
	void fn_00603c9a( int a, int b, int c );

	int8u	field_00[0xb8];
	tOptex	field_b8;
	int8u	field_e4[0x13c - 0xb8 - sizeof( tOptex )];
	fn_006037fc_list*	field_13c;
	int8u	field_140[0x150 - 0x140];
	int32u	field_150;
	void**	field_154;
	void**	field_158;
	int8u	field_15c[0x178 - 0x15c];
	fn_0042c709_wrapper	field_178;
};

// HYPOTHESIS: a vector of owned pointers (begin at +4, end at +8); the class is not recovered.
class fn_00603351_vector
{
public:
	void fn_00603dee( void** it );
	void fn_00603e35();
	void** fn_00603ebe( void** dest, void** src );

	int32u	field_00;
	void**	field_04;
	void**	field_08;
};

// HYPOTHESIS: an object holding an optex at +0xb8; the owning class is not recovered.
class fn_00603351_object
{
public:
	void fn_00603351( fn_00603351_vector* list );

	int8u	field_00[0xb8];
	tOptex	field_b8;
};

// Copies the first string without the characters of the second (unsorted/fn_005C8CAF.cpp).
std::string __cdecl fn_005c8caf( const std::string & a1, const std::string & a2 );

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// HYPOTHESIS: the 0x100-byte record of a character that the vector at +0x150 owns: the kind (2),
// a flag word and the character; its name is not recovered.
class fn_00603575_record
{
public:
	fn_00603575_record( const tClientCharacter& character );

	int					m_kind;
	int					m_flags;
	tClientCharacter	m_character;
};

inline fn_00603575_record::fn_00603575_record( const tClientCharacter& character )
	: m_kind( 2 ), m_flags( 0 ), m_character( character )
{
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x006032e7
void fn_006032e7_object::fn_006032e7()
{
	tOptex::tGuard guard( &field_b8 );
	for ( void** it = field_154; it != field_158; ++it )
	{
		if ( *it )
			delete *it;
	}
	( (fn_006032e7_object*)&field_150 )->fn_005ff7ac();
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x00603351
void fn_00603351_object::fn_00603351( fn_00603351_vector* list )
{
	tOptex::tGuard guard( &field_b8 );
	for ( void** it = list->field_04; it != list->field_08; ++it )
	{
		if ( *it )
			delete *it;
	}
	list->fn_00603e35();
	guard.Leave();
}

// HYPOTHESIS: the character object (see fn_0042a480_object) extended with two counts at +0x140
// and +0x148; the owning class is not recovered.
class fn_006033b4_object : public fn_0042a480_object
{
public:
	int fn_006033b4( int* record );

	int8u	field_110[0x140 - sizeof( fn_0042a480_object )];
	int32u	field_140;
	int8u	field_144[4];
	int32u	field_148;
};

// FUNCTION: STARFLEETOP 0x006033b4
int fn_006033b4_object::fn_006033b4( int* record )
{
	int result = 0;
	switch ( *record )
	{
	case 2:
		// HYPOTHESIS: the record holds a character object at +8.
		result = ( (fn_0042a480_object*)( record + 2 ) )->FUN_0042aa2b();
		result += ( *(byte*)( record + 1 ) & 2 ) ? field_148 : field_140;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x006033e7
void** fn_006032e7_object::fn_006033e7( const db::tID& id )
{
	tOptex::tGuard guard( &field_b8 );
	void** it = field_158;
	if ( id.IsValid() )
	{
		for ( it = field_154; it != field_158; ++it )
		{
			int* record = (int*)*it;
			if ( record && *record == 2 )
			{
				// HYPOTHESIS: the record holds a character object at +8, as in fn_006033b4.
				if ( ( (fn_0042a480_object*)( record + 2 ) )->FUN_0042a9ba() == id )
					break;
			}
		}
	}
	guard.Leave();
	return it;
}

// FUNCTION: STARFLEETOP 0x00603486
void** fn_006032e7_object::fn_00603486( const std::string& name )
{
	tOptex::tGuard guard( &field_b8 );
	void** it = field_154;
	for ( ; it != field_158; ++it )
	{
		if ( *it && *(int*)*it == 2 )
		{
			std::string stripped = fn_005c8caf( ( (fn_0042a480_object*)( (int*)*it + 2 ) )->FUN_0042aa0b(), std::string( " " ) );
			if ( stripped == name )
				break;
		}
	}
	guard.Leave();
	return it;
}

// HYPOTHESIS: the parameter is the character at +8 of a record, as fn_0060378d passes it.
// FUNCTION: STARFLEETOP 0x00603575
void fn_006032e7_object::fn_00603575( int* character )
{
	tOptex::tGuard guard( &field_b8 );
	{
		void** it = fn_006033e7( ( (fn_0042a480_object*)character )->FUN_0042a9ba() );
		fn_00603575_record* record;
		if ( it == field_158 )
		{
			record = new fn_00603575_record( *(tClientCharacter*)character );
			{
				void* added = record;
				( (fn_00571a58_owner*)&field_150 )->fn_00571a69( (int)&added );
			}
		}
		else
		{
			record = (fn_00603575_record*)*it;
			record->m_character.fn_0042984d( *(tClientCharacter*)character );
		}
		std::string name = fn_005c8caf( ( (fn_0042a480_object*)character )->FUN_0042aa0b(), std::string( " " ) );
		std::stringstream stream;
		fn_00404e8a( stream, name );
		fn_00603873( stream.str(), ( (fn_006033b4_object*)this )->fn_006033b4( (int*)record ), (int)record );
	}
	guard.Leave();
}

// HYPOTHESIS: the object at +8 of the entry (a tClientCharacter) is destroyed before the entry
// is freed; its destructor has no shared header yet, so only the free is written here.
// FUNCTION: STARFLEETOP 0x00603713
void fn_006032e7_object::fn_00603713( fn_0042a480_object* character )
{
	void** it = fn_006033e7( character->FUN_0042a9ba() );
	if ( it != field_158 )
	{
		void* entry = *it;
		( (fn_00603351_vector*)&field_150 )->fn_00603dee( it );
		fn_00603978( entry );
		if ( entry )
			delete entry;
	}
}

// FUNCTION: STARFLEETOP 0x0060378d
void fn_006032e7_object::fn_0060378d( int* message )
{
	int** it = (int**)field_158;
	switch ( message[0] )
	{
	case 2:
		it = (int**)fn_00603486( *(std::string*)( message + 3 ) );
		break;
	}
	if ( it != (int**)field_158 )
	{
		( *it )[1] = ( ~message[2] & ( *it )[1] ) | message[1];
		int found = fn_006037fc( *it );
		if ( found != -1 )
			fn_00603a08( found, ( (fn_006033b4_object*)this )->fn_006033b4( *it ) );
		else
			fn_00603575( *it + 2 );
	}
}

// FUNCTION: STARFLEETOP 0x006037fc
int fn_006032e7_object::fn_006037fc( int* record )
{
	tOptex::tGuard guard( &field_b8 );
	int index = 0;
	if ( field_13c )
	{
		int count = field_13c->fn_count();
		if ( count > 0 )
		{
			do
			{
				if ( field_13c->fn_item( index ) == record )
					goto done;
				++index;
			} while ( index < count );
		}
	}
	index = -1;
done:
	guard.Leave();
	return index;
}

// HYPOTHESIS: the original calls slot 56 before it builds the string it compares, and keeps the
// result in the parameter's stack slot with the index in ebx and name in edi; this form builds
// the string first. A named local for the result gives the order but takes the index's register.
// FUNCTION: STARFLEETOP 0x00603873
void fn_006032e7_object::fn_00603873( const std::string& name, int a, int b )
{
	tOptex::tGuard guard( &field_b8 );
	int index = 0;
	if ( field_13c )
	{
		int count = field_13c->fn_count();
		for ( ; index < count; ++index )
		{
			if ( field_13c->fn_item( index ) && field_13c->fn_slot56( index )->mStrICmp( name.c_str() ) > 0 )
				break;
		}
		field_13c->fn_slot54( tString( name.c_str() ), a, b, index );
	}
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x00603978
void fn_006032e7_object::fn_00603978( void* record )
{
	tOptex::tGuard guard( &field_b8 );
	if ( field_13c )
	{
		for ( unsigned int index = 0; index < (unsigned int)field_13c->fn_count(); ++index )
		{
			if ( field_13c->fn_item( index ) == record )
			{
				field_13c->fn_slot55( index );
				break;
			}
		}
	}








	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x00603a08
void fn_006032e7_object::fn_00603a08( int index, int value )
{
	tOptex::tGuard guard( &field_b8 );
	if ( field_13c )
		field_13c->fn_slot57( index, value );
	guard.Leave();
}

// HYPOTHESIS: the three ints ahead of the string are a base whose inline constructor assigns
// them in its body: the original stores the kind, then +8, then +4, before the string is built,
// which one class's initializer list (declaration order) cannot give. Name not recovered.
class fn_00603d4a_head
{
public:
	fn_00603d4a_head( int kind, int a, int b );

	int			m_kind;
	int			m_a;
	int			m_b;
};

inline fn_00603d4a_head::fn_00603d4a_head( int kind, int a, int b )
{
	m_kind = kind;
	m_b = b;
	m_a = a;
}

// HYPOTHESIS: a node holding a kind, two ints and a string; its name is not recovered.
class fn_00603d4a_node : public fn_00603d4a_head
{
public:
	fn_00603d4a_node( const std::string& text, int a, int b );

	std::string	m_text;
};

// HYPOTHESIS: the target of a forwarding call with a leading constant 1; its class is not known.
class fn_00603ef0_target;

void __stdcall fn_00603ef0( fn_00603ef0_target* target, int flag, int arg );

class fn_00603e24_object
{
public:
	void fn_00603e24( int arg );

	int8u				field_00[8];
	fn_00603ef0_target*	field_08;
};

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// tClientCharacter.cpp.
// MATCH-ONLY: the original sets no unwind state before the guard's release; the SDK declares no
// throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol; the body is the one
// unsorted/fn_0042C000.cpp claims at 0x0042c75e.
template<> inline tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// Name and base from the exe's RTTI (vtable 0x007b5f48, .?AVtRemoveItem@tMetaClientPlayerListPanel@@).
// HYPOTHESIS: a character to take off the list, with a flag its constructor clears.
class tMetaClientPlayerListPanel::tRemoveItem : public tClientCharacter
{
public:
	tRemoveItem() : field_f8( false ) {}

	bool	field_f8;
};

// Queues the character with this database identifier for removal from the list.
// HYPOTHESIS: the parameter is the identifier, by the call that stores it in the character.
// FUNCTION: STARFLEETOP 0x00603b91
void tMetaClientPlayerListPanel::fn_00603b91( int32 id )
{
	tOptex::tGuard guard( &field_b8 );
	if( id > 0 )
	{
		tSingleAccessWrapper< std::vector< int > >::iPtr lock = ( (tSingleAccessWrapper< std::vector< int > >&)field_160 ).Lock();
		( (fn_00603e24_object&)*(tAccessPointer< int, int >&)lock ).fn_00603e24( (int)&tRemoveItem() );
		tRemoveItem& item = ( (std::vector< tRemoveItem >&)*(tAccessPointer< int, int >&)lock ).back();
		tClientCharacter character;
		( (fn_0042a480_object&)character ).FUN_0042a587( id );
		item.fn_0042984d( character );
		( (tAccessPointer_0060422e&)lock ).Done();
	}
}

// HYPOTHESIS: the first parameter is the address of the text the node copies.
// FUNCTION: STARFLEETOP 0x00603c9a
void fn_006032e7_object::fn_00603c9a( int a, int b, int c )
{
	tOptex::tGuard guard( &field_b8 );
	{
		tSingleAccessWrapper< std::vector< int > >::iPtr lock = ( (tSingleAccessWrapper< std::vector< int > >&)field_178 ).Lock();
		fn_00603d4a_node* entry = new fn_00603d4a_node( *(const std::string*)a, b, c );
		( (fn_00571a58_owner&)*(tAccessPointer< int, int >&)lock ).fn_00571a69( (int)&entry );
		( (tAccessPointer_0060422e&)lock ).Done();
	}
}

// FUNCTION: STARFLEETOP 0x00603d4a
fn_00603d4a_node::fn_00603d4a_node( const std::string& text, int a, int b )
	: fn_00603d4a_head( 2, a, b ), m_text( text )
{
}

#include "unsorted/fn_005541af_vector.h"
// The declaration that stood here is in fn_005541af_vector.h, shared with the unit that
// defines its function; the blank lines keep this unit's line numbers.





class fn_00603d8f_object
{
public:
	void fn_00603d8f( int arg );

	int8u	field_00[0x190];
	fn_0042c709_wrapper	field_190;
};

// FUNCTION: STARFLEETOP 0x00603d8f
void fn_00603d8f_object::fn_00603d8f( int arg )
{
	fn_0042c709_iptr lock = field_190.Lock();
	( (fn_005541af_vector*)&*lock )->fn_005541af( arg );
	lock.Done();
}

// FUNCTION: STARFLEETOP 0x00603e24
void fn_00603e24_object::fn_00603e24( int arg )
{
	fn_00603ef0( field_08, 1, arg );
}

// FUNCTION: STARFLEETOP 0x00603e35
void fn_00603351_vector::fn_00603e35()
{
	fn_00603ebe( field_04, field_08 );
}

// HYPOTHESIS: moves the tail [src, end) down to dest and shrinks the end; returns dest.
// FUNCTION: STARFLEETOP 0x00603ebe
void** fn_00603351_vector::fn_00603ebe( void** dest, void** src )
{
	void** last = field_08;
	void** out = dest;
	void** it = src;
	for ( ; it != last; ++it )
	{
		*out = *it;
		++out;
	}
	void** first = out;
	void** oldEnd = field_08;
	for ( ; first != oldEnd; ++first ) {} // HYPOTHESIS: the dropped elements' empty destroy loop
	field_08 = out;
	return dest;
}
