// Unit:      unsorted/tValueBtn.cpp
// Functions: 0x00686c60 to 0x00686ef0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define fn_tValueBtn_cpp 1	// MATCH-ONLY: tValueBtn.h declares tButton's 0x00686220 for this unit
#define tButtonAsset_strings 1	// the button asset's members, not bytes

#include "unsorted/fn_00677940_vector.h"
#include "Common/Database/Database.h"

// MATCH-ONLY: the folded copy (0x00687860), under the name the symbol table has for it.
namespace std
{
nDatabase::tDatabase::tLockInfo** copy( nDatabase::tDatabase::tLockInfo** _F,
	nDatabase::tDatabase::tLockInfo** _L, nDatabase::tDatabase::tLockInfo** _X );
}

#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tValueBase.h"	// tNotifier
#include "unsorted/tValueBtn.h"

// MATCH-ONLY: the original inlines this into 0x00686c60; the copy at 0x004a0384 is not claimed.
inline void tNotifiee::fn_004a0384()
{
	if ( field_0x4 )
		field_0x4->fn_00671410( this );
	field_0x4 = 0;
}

// MATCH-ONLY: the library's vector assignment, which 0x00686c60 expands for tSpriteCntl's first
// vector, written out so that each folded function it calls has the element type the symbol table
// knows it under. HYPOTHESIS: the element is a plain 4-byte value, void * as in tSpriteCntl.h.
struct fn_00686c60_vector : public std::vector< tCoopThread * >
{
	typedef tCoopThread * const *const_iterator;
	typedef nDatabase::tDatabase::tLockInfo **copy_iterator;
	const_iterator begin() const { return (const_iterator)_First; }
	const_iterator end() const { return (const_iterator)_Last; }

	fn_00686c60_vector &operator=( const fn_00686c60_vector &_X )
	{
		if( this == &_X )
			;
		else if( _X.size() <= size() )
		{
			tCoopThread **_S = (tCoopThread **)std::copy( (copy_iterator)_X.begin(), (copy_iterator)_X.end(), (copy_iterator)_First );
			_Destroy( _S, _Last );
			_Last = _First + _X.size();
		}
		else if( _X.size() <= ( (const fn_0068ed80_vector *)this )->capacity() )
		{
			const_iterator _S = _X.begin() + size();
			std::copy( (copy_iterator)_X.begin(), (copy_iterator)_S, (copy_iterator)_First );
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
// assignment that 0x00686c60 expands (0x004c99f4 is the game's own copy of it).
struct fn_00686c60_SpriteCntl
{
	virtual ~fn_00686c60_SpriteCntl();
	unsigned char field_04_0 : 1;
	unsigned char field_04_1 : 1;
	fn_00686c60_vector field_08;
	std::vector< void * > field_18;
	std::vector< void * > field_28;
};

// FUNCTION: STARFLEETOP 0x00686c60
void tValueBtn::vfunction37( tAsset *asset )
{
	fn_00686220( asset );
	tValueBtnAsset *button = dynamic_cast< tValueBtnAsset * >( asset );
	if ( button )
	{
		field_140 = button->field_118;
		(fn_00686c60_SpriteCntl &)field_144 = (const fn_00686c60_SpriteCntl &)button->field_11C;
		field_144.fn_006860f0( this );
		field_144.fn_00685fc0( this );
		if ( field_e4.mStrLen() )
		{
			m08 = field_e4;
			fn_Rejoin();
		}
	}
}

// FUNCTION: STARFLEETOP 0x00686e50
void tValueBtn::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 2:
		vfunction15( true );
		break;
	case 1:
		vfunction15( false );
	case 3:
		tValue<long> *value = dynamic_cast< tValue<long> * >( field_0x4 );
		if ( value )
			vfunction21( value->m18 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x00686ec0
void tValueBtn::vfunction21( int n )
{
	if ( n < 0 )
		n = field_140;
	if ( n > field_140 )
		n = 0;
	if ( n != field_70 )
	{
		field_70 = n;
		vfunction42();
	}
}

// HYPOTHESIS: free cdecl functions, called when the string at +0xe4 contains '.'; tPushBtnBase
// calls the first the same way.
class c_00c692fc_Object *fn_0067f830( tVisObject *object, const char *name, tVisObject *frame, const int *a, const int *b );
void fn_0067fc40( tVisObject *object, const char *name );

// FUNCTION: STARFLEETOP 0x00686ef0
void tValueBtn::vfunction43( tPoint pt )
{
	field_70++;
	if ( field_70 > field_140 || field_70 < 0 )
		field_70 = 0;
	field_74.fn_0067f090( (tVisGroup *)(tVisObject *)this, 2, 0 );
	vfunction42();
	if ( (unsigned int)field_e4.find( '.' ) < (unsigned int)field_e4.mStrLen() )
	{
		if ( field_70 == 1 )
			fn_0067f830( this, field_e4.mCharStr(), 0, 0, 0 );
		if ( field_70 == 0 )
			fn_0067fc40( this, field_e4.mCharStr() );
	}
	if ( field_0x4 )
	{
		tValue<long> *value = dynamic_cast< tValue<long> * >( field_0x4 );
		if ( value )
		{
			long state = vfunction20();
			value->vfunction2( state );
		}
	}
}
