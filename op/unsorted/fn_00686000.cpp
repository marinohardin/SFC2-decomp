// Unit:      unsorted/fn_00686000.cpp
// Functions: 0x00686060 to 0x006863b0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TCONTROL_SLOT35 1
#define fn_00686000_cpp 1	// MATCH-ONLY: tValueBtn.h declares tButton's 0x00686220 for this unit
#define tButtonAsset_strings 1	// the button asset's members, not bytes

#include "unsorted/fn_00677940_vector.h"
// The vector declarations are in that header; empty lines keep the line numbers.
#define fn_0068a440_Object_expands_copy 1	// 0x00686220 expands the copy constructor
#include "Common/Database/Database.h"

// MATCH-ONLY: the folded copy (0x00687860), under the name the symbol table has for it.
namespace std
{
nDatabase::tDatabase::tLockInfo** copy( nDatabase::tDatabase::tLockInfo** _F,
	nDatabase::tDatabase::tLockInfo** _L, nDatabase::tDatabase::tLockInfo** _X );
}
typedef nDatabase::tDatabase::tLockInfo **fn_00687860_iterator;



























#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tControl.h"
#include "unsorted/tPushToggle.h"	// tPushBtn
#include "unsorted/tStaticText.h"
#include "unsorted/c_tMouseOverBtn_00673ae0_Owner.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

extern c_tMouseOverBtn_00673ae0_Owner *g_00c690d0;
// HYPOTHESIS: their types; 0x00686220 hands both to 0x0068a3d0.
extern int g_00c69338;
extern int g_00883600;

int fn_00675ec0( const tString& name );	// defined in unsorted/tCastMgr.cpp

// FUNCTION: STARFLEETOP 0x00686060
void tControl::fn_00686060()
{
	if ( ( field_e0 & 4 ) && g_00c690d0 )
		g_00c690d0->fn_00673ae0( 0 );
}

// FUNCTION: STARFLEETOP 0x00686080
void tControl::vfunction18()
{
	if ( ( field_e0 & 4 ) && g_00c690d0 )
		g_00c690d0->fn_00673ae0( 0 );
	tObjBase::vfunction18();
}

// FUNCTION: STARFLEETOP 0x006860b0
void tControl::vfunction35( c_tObjBase_Field10 *target )
{
	if ( target && ( field_e0 & 4 ) && (void *)target != (void *)g_00c690d0 && g_00c690d0 )
		g_00c690d0->fn_00673ae0( 0 );
	tObjBase::vfunction35( target );
}

// HYPOTHESIS: turns the image ids of one vector into the control's own and loads each.
static inline void fn_006860f0_load( tControl *control, fn_005717f7_vector &images )
{
	for ( void **it = images.m_first; it != images.m_last; ++it )
	{
		*it = (void *)control->fn_0067cc50( (int)*it );
		if ( *it )
			g_00c69100.fn_006770a0( (int)*it );
	}
}

// FUNCTION: STARFLEETOP 0x006860f0
void tSpriteCntl::fn_006860f0( class tControl *control )
{
	if ( !field_04_1 )
	{
		field_04_1 = 1;
		fn_006860f0_load( control, field_08 );
		fn_006860f0_load( control, field_18 );
		fn_006860f0_load( control, field_28 );
	}
}

// FUNCTION: STARFLEETOP 0x006861a0
void tSpriteCntl::fn_006861a0()
{
	if ( field_04_1 )
	{
		void **it;
		for ( it = field_08.m_first; it != field_08.m_last; ++it )
			if ( *it )
				g_00c69100.fn_006773e0( (int)*it );
		for ( it = field_18.m_first; it != field_18.m_last; ++it )
			if ( *it )
				g_00c69100.fn_006773e0( (int)*it );
		for ( it = field_28.m_first; it != field_28.m_last; ++it )
			if ( *it )
				g_00c69100.fn_006773e0( (int)*it );
	}
}

// HYPOTHESIS: not exact: the original copies the text's short at +0x38 after the three words at
// +0x2c; here VC6 schedules that load and store between them, also with the short in a struct
// of its own. All else is equal. Tried with the same result: a written copy constructor, the string
// and the words in a base class, the short as a bit field; a copy constructor for the three words
// loses their pointer (43%).
// FUNCTION: STARFLEETOP 0x00686220
void tButton::fn_00686220( tAsset *asset )
{
	tControl::vfunction37( asset );
	tButtonAsset *button = dynamic_cast< tButtonAsset * >( asset );
	if ( button )
	{
		field_e4 = button->field_EC;
		field_10c = button->field_114;
		// Bit 7 of the asset's flags becomes bit 1 of the object's.
		field_40 = ( field_40 & ~2 ) | ( ( ( (unsigned int)field_64 >> 7 ) & 1 ) << 1 );
		if ( field_10c == 0 && field_e4.mStrLen() )
			field_10c = fn_00675ec0( field_e4 );

		fn_0068a440_Object text( button->field_B0 );
		text.fn_0068a3d0( g_00c69338 );
		text.fn_0068a3d0( g_00883600 );
		if ( text.field_0.mStrLen() )
		{
			tStaticText *label = new tStaticText;
			label->field_34 = field_34;
			label->fn_0068ab30( text );
			vfunction5( label );
		}
	}
}

// MATCH-ONLY: the library's vector assignment, which 0x006863b0 expands for tSpriteCntl's first
// vector, written out so that each folded function it calls has the element type the symbol table
// knows it under. HYPOTHESIS: the element is a plain 4-byte value, void * as in tSpriteCntl.h.
struct fn_006863b0_vector : public std::vector< tCoopThread * >
{
	typedef tCoopThread * const *const_iterator;
	const_iterator begin() const { return (const_iterator)_First; }
	const_iterator end() const { return (const_iterator)_Last; }
	unsigned int inline_size() const { return _First == 0 ? 0 : _Last - _First; }

	fn_006863b0_vector &operator=( const fn_006863b0_vector &_X )
	{
		if( this == &_X )
			;
		else if( _X.inline_size() <= inline_size() )
		{
			tCoopThread **_S = std::copy( _X.begin(), _X.end(), _First );
			_Destroy( _S, _Last );
			_Last = _First + _X.inline_size();
		}
		// The casts on both sides make VC6 call size() first.
		else if( ( (const fn_00677940_vector *)&_X )->size() <= ( (const fn_0068ed80_vector *)this )->capacity() )
		{
			const_iterator _S = _X.begin() + size();
			std::copy( (fn_00687860_iterator)_X.begin(), (fn_00687860_iterator)_S, (fn_00687860_iterator)_First );
			_Ucopy( _S, _X.end(), _Last );
			_Last = _First + _X.size();
		}
		else
		{
			_Destroy( _First, _Last );
			_Alloc.deallocate( _First, _End - _First );
			_First = _Alloc.allocate( _X.size(), (void*)0 );
			_Last = _Ucopy( _X.begin(), _X.end(), _First );
			_End = _Last;
		}
		return *this;
	}
};

// MATCH-ONLY: tSpriteCntl with the vector above as its first, for the implicit
// assignment that 0x006863b0 expands (0x004c99f4 is the game's own copy of it).
struct fn_006863b0_SpriteCntl
{
	virtual ~fn_006863b0_SpriteCntl();
	unsigned char field_04_0 : 1;
	unsigned char field_04_1 : 1;
	fn_006863b0_vector field_08;
	std::vector< void * > field_18;
	std::vector< void * > field_28;
};

// FUNCTION: STARFLEETOP 0x006863b0
void tPushBtn::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tPushBtnAsset *button = dynamic_cast< tPushBtnAsset * >( asset );
	if ( button )
	{
		(fn_006863b0_SpriteCntl &)field_140 = (const fn_006863b0_SpriteCntl &)button->field_118;
		field_140.fn_006860f0( this );
		field_140.fn_00685fc0( this );
		fn_00686220( asset );
		if ( field_e4.mStrLen() )
			fn_00684920( field_e4 );
	}
}
