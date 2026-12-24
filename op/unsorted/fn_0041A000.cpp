// Unit:      unsorted/fn_0041A000.cpp
// Functions: 0x0041a061 to 0x0041af9d, 32 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00404230_open.h"
#include "unsorted/tEntityShip.h"

extern double g_0090bef0;

// HYPOTHESIS: a tEntityShip member, by the offsets it uses: it runs down the four timers at 0xafc
// and gives back 50 of the value at 0x8b8, up to 310, as each one ends.
// FUNCTION: STARFLEETOP 0x0041a0d4
void tEntityShip::fn_0041a0d4()
{
	double now = g_0090bef0;
	float elapsed = now - field_930;
	for (int i = 0; i < 4; i++)
	{
		if (field_af8[i])
		{
			field_afc[i] -= elapsed;
			if (field_afc[i] <= 0.0f)
			{
				field_afc[i] = 0.0f;
				field_af8[i] = false;
				field_af4--;
				if (field_8b8 + 50.0f <= 310.0f)
					field_8b8 = field_8b8 + 50.0f;
				else
					field_8b8 = 310.0f;
			}
		}
	}
	if (field_af4 == 0)
		field_af0 = false;
}

// HYPOTHESIS: the library's operator<<(int). Not exact: the analysis splits off the tail after the
// catch block (0x0041a2a9), so the rebuilt tail scores as extra. MATCH-ONLY: written as a
// specialization.
// FUNCTION: STARFLEETOP 0x0041a1c9
template<>
inline std::basic_ostream<char, std::char_traits<char> > &std::basic_ostream<char, std::char_traits<char> >::operator<<( int _X )
{
	iostate _St = goodbit;
	const sentry _Ok( *this );
	if ( _Ok )
		{const _Nput &_Fac = std::use_facet( getloc(), (_Nput *)0, true );
		_TRY_IO_BEGIN
		fmtflags _Bfl = flags() & basefield;
		long _Y = ( _Bfl == oct || _Bfl == hex ) ? (long)(unsigned int)_X : (long)_X;
		if ( _Fac.put( _Iter( rdbuf() ), *this, fill(), _Y ).failed() )
			_St |= badbit;
		_CATCH_IO_END}
	setstate( _St );
	return *this;
}
// MATCH-ONLY: never called; makes this unit emit the operator above.
#pragma inline_depth( 0 )
void fn_0041a1c9_use( std::ostream &stream, int value ) { stream << value; }
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0041a581
std::ofstream::~ofstream()
{
}

// HYPOTHESIS: a caller in the original constructs a std::ofstream and so uses this instantiation.
template class std::basic_ofstream<char, std::char_traits<char> >;
