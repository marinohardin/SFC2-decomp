// Unit:      unsorted/fn_00694000.cpp
// Functions: 0x00694130 to 0x006942f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The class is in unsorted/fn_006942d0_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_006942d0_owner.h"
// tStageBase's further slots are declared on tMainStage (unsorted/tUIStage.h).
#include "unsorted/tUIStage.h"

// FUNCTION: STARFLEETOP 0x00694130
void tStageBase::fn_00694130()
{
	vfunction30();
	( (tMainStage *)this )->vfunction42();
	( (tMainStage *)this )->vfunction44( 0 );
}


// HYPOTHESIS: an entry of a list: the next one, the pointer that points at this one, and the
// rectangle that 0x00694150 stores.
struct fn_00694290_Entry
{
	fn_00694290_Entry *next;
	fn_00694290_Entry **link;
	tRect rect;
};

void *fn_00695120( int zero, int size );
int fn_00695140( void *entry );

// FUNCTION: STARFLEETOP 0x00694150
bool fn_00694150_owner::fn_00694150( const tRect *area )
{
	if ( area == 0 )
		return false;
	if ( area->mIsEmpty() )
		return false;

	tRect clip;
	if ( !area->mIsEnclosedBy( &field_04 ) )
	{
		clip.left	= area->left < field_04.left ? field_04.left : area->left;
		clip.top	= area->top < field_04.top ? field_04.top : area->top;
		clip.right	= area->right > field_04.right ? field_04.right : area->right;
		clip.bottom	= area->bottom > field_04.bottom ? field_04.bottom : area->bottom;
		if ( clip.mIsEmpty() )
			return false;
		area = &clip;
	}

	fn_00694290_Entry *entry = (fn_00694290_Entry *)fn_00695120( 0, sizeof( fn_00694290_Entry ) );
	if ( entry == 0 )
		return false;
	entry->rect = *area;
	entry->next = (fn_00694290_Entry *)field_0C;
	entry->link = 0;
	field_0C = (int)entry;
	if ( entry->next != 0 )
		entry->next->link = &entry->next;
	return true;
}

// FUNCTION: STARFLEETOP 0x00694290
void fn_006942d0_owner::fn_00694290( void* entry )
{
	fn_00694290_Entry *e = (fn_00694290_Entry *)entry;
	fn_00694290_Entry *next = e->next;
	fn_00694290_Entry **link = e->link;
	if ( next != 0 )
		next->link = link;
	if ( link != 0 )
		*link = next;
	else
		m_0c = next;
	fn_00695140( e );
}

// FUNCTION: STARFLEETOP 0x006942d0
void fn_006942d0_owner::fn_006942d0()
{
	while( m_0c != 0 )
	{
		fn_00694290( m_0c );
	}
}

// The first pair of entries that overlap.
// MATCH-ONLY: the search is a separate inline function; written inside the loop, the compiler
// drops the second test of the outer entry.
inline bool fn_006942f0_find( fn_00694290_Entry *entry, fn_00694290_Entry *&first, fn_00694290_Entry *&second )
{
	for ( ; entry != 0; entry = entry->next )
	{
		for ( fn_00694290_Entry *other = entry->next; other != 0; other = other->next )
		{
			if ( entry->rect.mIntersects( &other->rect ) )
			{
				first = entry;
				second = other;
				return true;
			}
		}
	}
	return false;
}

// Joins the overlapping rectangles of the list until none overlap.
// FUNCTION: STARFLEETOP 0x006942f0
bool fn_006942d0_owner::fn_006942f0()
{
	if ( m_0c == 0 )
		return false;

	fn_00694290_Entry *entry;
	fn_00694290_Entry *other;
	while ( fn_006942f0_find( (fn_00694290_Entry *)m_0c, entry, other ) )
	{
		if ( other->rect.left < entry->rect.left )
			entry->rect.left = other->rect.left;
		if ( other->rect.top < entry->rect.top )
			entry->rect.top = other->rect.top;
		if ( other->rect.right > entry->rect.right )
			entry->rect.right = other->rect.right;
		if ( other->rect.bottom > entry->rect.bottom )
			entry->rect.bottom = other->rect.bottom;
		fn_00694290( other );
	}
	return true;
}

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006943c0_Type
{
	~g_006943c0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006943c0 _$E4
g_006943c0_Type g_006943c0;
