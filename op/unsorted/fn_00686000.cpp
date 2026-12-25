// Unit:      unsorted/fn_00686000.cpp
// Functions: 0x00686060 to 0x006863b0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TCONTROL_SLOT35 1
#define fn_00686000_cpp 1	// MATCH-ONLY: tValueBtn.h declares tButton's 0x00686220 for this unit
#define tButtonAsset_strings 1	// the button asset's members, not bytes

#include <vector>
#include "Common/SmartPtr.h"

class tCoopThread;
class tLanguageTag;

// MATCH-ONLY: whole-class specializations that only declare, so that VC6 calls the copies the
// original shares and emits none of its own: the assignment (0x004cab61), capacity() (0x0068ed80),
// size() (0x00677940), _Destroy (0x006dfe40), _Ucopy (0x0068eda0) and copy (0x00687860).
namespace std
{
template<> class vector< void* >
{
public:
	vector& operator=( const vector& _X );
protected:
	allocator< void* > _Alloc;
	void **_First, **_Last, **_End;
};
template<> class vector< tSmartPtr< tLanguageTag > >
{
public:
	unsigned int capacity() const;
};
template<> class vector< tCoopThread* >
{
public:
	unsigned int size() const;
protected:
	void _Destroy( tCoopThread** _F, tCoopThread** _L );
	tCoopThread** _Ucopy( tCoopThread* const* _F, tCoopThread* const* _L, tCoopThread** _P );
	allocator< tCoopThread* > _Alloc;
	tCoopThread **_First, **_Last, **_End;
};
unsigned long* copy( unsigned long* _F, unsigned long* _L, unsigned long* _X );
}
typedef std::vector< tCoopThread* > fn_00677940_vector;
typedef std::vector< tSmartPtr< tLanguageTag > > fn_0068ed80_vector;

#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tControl.h"
#include "unsorted/tPushToggle.h"	// tPushBtn
#include "unsorted/tStaticText.h"
#include "unsorted/c_tMouseOverBtn_00673ae0_Owner.h"

extern c_tMouseOverBtn_00673ae0_Owner *g_00c690d0;
// HYPOTHESIS: their types; 0x00686220 hands both to 0x0068a3d0.
extern int g_00c69338;
extern int g_00883600;

int fn_00675ec0( const tString& name );	// defined in unsorted/tCastMgr.cpp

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

// HYPOTHESIS: not exact: the original copies the text's short at +0x38 after the three words at
// +0x2c; here VC6 schedules that load and store between them. All else is equal.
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
			std::copy( (unsigned long *)_X.begin(), (unsigned long *)_S, (unsigned long *)_First );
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
