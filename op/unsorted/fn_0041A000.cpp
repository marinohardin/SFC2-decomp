// Unit:      unsorted/fn_0041A000.cpp
// Functions: 0x0041a061 to 0x0041af9d, 32 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00404230_open.h"
#include "unsorted/tEntityShip.h"
#include <limits.h>
#include <locale>
#include <locale.h>
#include <string.h>
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tEntityMgr.h"
#include <exception>
#include <iostream>

extern tEntityMgr g_008e1060;
extern const float g_00796eac;
extern const float g_00796eb0;
extern const float g_0079723c;

// The library's use_facet for ctype<char>, by the name it is claimed under in fn_00404000.cpp.
const std::ctype<char>& fn_00404b5e(const std::locale& _L, const std::ctype<char>*, bool _Cfacet);

template<> inline std::basic_ostream<char, std::char_traits<char> >::sentry::~sentry();
template<> inline bool std::basic_ostream<char, std::char_traits<char> >::opfx();
template<> std::streambuf::int_type std::streambuf::sputc( char _C );	// defined in fn_00404000.cpp (0x00404ece)

typedef std::ostreambuf_iterator<char, std::char_traits<char> > fn_0041af9d_Iter;

// The library's use_facet for numpunct<char>, by the name it is claimed under in fn_00406000.cpp.
const std::numpunct<char>& fn_004060d8(const std::locale& _L, const std::numpunct<char>*, bool _Cfacet);
// Defined in fn_00405000.cpp (0x00405f49, 0x00405f60).
template<> std::string std::numpunct<char>::falsename() const;
template<> std::string std::numpunct<char>::truename() const;

// The library's use_facet for num_put<char>, defined below (0x0041a7d6).
template<class _Facet> const _Facet& fn_0041a7d6(const std::locale& _L, const _Facet*, bool _Cfacet);

class fn_00402b90_Obj;
fn_00402b90_Obj* fn_0041b253(fn_00402b90_Obj* p);

// Defined below (0x0041a8b2), after the operators whose num_put holds it in its vftable.
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, bool _V) const;
// Defined below (0x0041aa4e), likewise.
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, long _V) const;

// Defined below (0x0041abc6, 0x0041aa99, 0x0041aae4, 0x0041ab55), likewise.
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, const void* _V) const;
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, unsigned long _V) const;
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, double _V) const;
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, long double _V) const;

// MATCH-ONLY: the original's linker folded the char number writer's _Ffmt with the wide one, claimed
// in fn_00750000.cpp (0x00750edb); this derived class reaches that protected member.
typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_00750edb_Iter;
template<> char* std::num_put<wchar_t, fn_00750edb_Iter>::_Ffmt(char* _Fmt, char _Spec, std::ios_base::fmtflags _Fl);
struct fn_00750edb_Access : std::num_put<wchar_t, fn_00750edb_Iter>
{
	static char* ffmt(char* fmt, char spec, std::ios_base::fmtflags flags) { return _Ffmt(fmt, spec, flags); }
};

// Defined below (0x0041af9d), after the operator whose num_put reaches it.
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::_Iput(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, char* _S, size_t _N);

// Defined below (0x0041ac90), after the operators whose num_put reaches it.
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::_Fput(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, const char* _S, size_t _Bz, size_t _N);

// MATCH-ONLY: the library's basic_ios<char>::widen, on a class named by its address: other units
// carry their own copies under the library's name, and those name their callees differently.
struct fn_0041a5f2_ios : std::basic_ios<char, std::char_traits<char> >
{
	char fn_0041a5f2(char _C) const;
};

extern double g_0090bef0;

// HYPOTHESIS: a tEntityShip member, by the offsets it uses: it starts one of the four timers at
// 0xafc and takes 50 from the value at 0x8b8.
// FUNCTION: STARFLEETOP 0x0041a061
void tEntityShip::fn_0041a061()
{
	if (field_af4 < 4)
	{
		if (!field_af0)
			field_af0 = true;
		for (int i = 0; i < 4; i++)
		{
			if (!field_af8[i])
			{
				field_af8[i] = true;
				field_afc[i] = g_00796eb0;
				field_af4++;
				float value = fn_inline_8b8() - g_00796eac;
				field_8b8 = value;
				g_0084b47c->vfunction7(0x97, fID);
				break;
			}
		}
	}
}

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

// HYPOTHESIS: a tEntityShip member, by the offsets it uses: it works on the system the
// engineering officer is repairing.
// FUNCTION: STARFLEETOP 0x0041a164
void tEntityShip::fn_0041a164()
{
	if (g_008e1060.fn_004235fa(fID) && field_ad4)
	{
		tEngineeringOfficerSystem* officer = field_ad4->vfunction76();
		if (officer && officer->field_100[0])
			officer->field_100[0]->vfunction90(g_0079723c, 0);
		fn_00416085_Object* object = field_ad4->vfunction88();
		if (object)
			object->fn_004509ac();
	}
}


// The library's operator<<(int). MATCH-ONLY: written as a
// specialization; getloc and use_facet are called by the names they are claimed under.
// FUNCTION: STARFLEETOP 0x0041a1c9
template<>
inline std::basic_ostream<char, std::char_traits<char> > &std::basic_ostream<char, std::char_traits<char> >::operator<<( int _X )
{
	iostate _St = goodbit;
	const sentry _Ok( *this );
	if ( _Ok )
		{const _Nput &_Fac = fn_0041a7d6( ((const fn_00402b73_Src *)((const char *)this + (*(const int **)this)[1]))->fn_00402b73(), (_Nput *)0, true );
		fmtflags _Bfl = flags() & basefield;
		long _Y = ( _Bfl == oct || _Bfl == hex ) ? (long)(unsigned int)_X : (long)_X;
		_TRY_IO_BEGIN
		if ( _Fac.put( _Iter( rdbuf() ), *this, fill(), _Y ).failed() )
			_St |= badbit;
		_CATCH_IO_END}
	setstate( _St );
	return *this;
}
// MATCH-ONLY: never called; makes this unit emit the operator above. A template, so that the compiler
// reaches num_put's vftable only after the whole file, as with the library's own templates: earlier,
// it compiles do_put( bool ) (0x0041a8b2) and _Iput (0x0041af9d) differently.
template<class _Ty> void fn_0041a1c9_use( std::ostream &stream, _Ty value ) { stream << value; }
template void fn_0041a1c9_use( std::ostream &stream, int value );


// The library's operator<<(long). MATCH-ONLY: written as a
// specialization; getloc and use_facet are called by the names they are claimed under.
// FUNCTION: STARFLEETOP 0x0041a2f0
template<>
inline std::basic_ostream<char, std::char_traits<char> > &std::basic_ostream<char, std::char_traits<char> >::operator<<( long _X )
{
	iostate _St = goodbit;
	const sentry _Ok( *this );
	if ( _Ok )
		{const _Nput &_Fac = fn_0041a7d6(((const fn_00402b73_Src *)((const char *)this + (*(const int **)this)[1]))->fn_00402b73(), (_Nput *)0, true );
		_TRY_IO_BEGIN
		if ( _Fac.put( _Iter( rdbuf() ), *this, fill(), _X ).failed() )
			_St |= badbit;
		_CATCH_IO_END}
	setstate( _St );
	return *this;
}
// MATCH-ONLY: never called; makes this unit emit the operator above. A template for the reason given
// at fn_0041a1c9_use.
template<class _Ty> void fn_0041a2f0_use( std::ostream &stream, _Ty value ) { stream << value; }
template void fn_0041a2f0_use( std::ostream &stream, long value );

// The library's basic_ostream<char>::put. MATCH-ONLY: written as a specialization.
// FUNCTION: STARFLEETOP 0x0041a403
template<> inline std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::put( char _X )
{
	iostate _St = goodbit;
	const sentry _Ok( *this );
	if ( !_Ok )
		_St |= badbit;
	else
		{_TRY_IO_BEGIN
		if ( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), rdbuf()->sputc( _X ) ) )
			_St |= badbit;
		_CATCH_IO_END}
	setstate( _St );
	return *this;
}
// MATCH-ONLY: never called; makes this unit emit put.
#pragma inline_depth( 0 )
void fn_emit_0041a403( std::ostream &stream ) { stream.put( ' ' ); }
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0041a4ca
std::ofstream::ofstream(const char* _S, std::ios_base::openmode _M)
	: std::basic_ostream<char, std::char_traits<char> >(&_Fb)
{
	if (_Fb.open(_S, _M | out) == 0)
		setstate(failbit);
}

// FUNCTION: STARFLEETOP 0x0041a581
std::ofstream::~ofstream()
{
}

// HYPOTHESIS: a caller in the original constructs a std::ofstream and so uses this instantiation.
template class std::basic_ofstream<char, std::char_traits<char> >;

// The library's basic_ios<char>::widen.
// FUNCTION: STARFLEETOP 0x0041a5f2
char fn_0041a5f2_ios::fn_0041a5f2(char _C) const
{
	return fn_00404b5e(((const fn_00402b73_Src*)(const std::ios_base*)this)->fn_00402b73(), 0, true).widen(_C);
}

// The library's ostream sentry destructor. MATCH-ONLY: written as a specialization.
// FUNCTION: STARFLEETOP 0x0041a630
template<> inline std::basic_ostream<char, std::char_traits<char> >::sentry::~sentry()
{
	if (!std::uncaught_exception())
		_Ostr.osfx();
}

// The library's basic_ostream<char>::opfx. MATCH-ONLY: written as a specialization.
// FUNCTION: STARFLEETOP 0x0041a652
template<> inline bool std::basic_ostream<char, std::char_traits<char> >::opfx()
{
	if (good() && tie() != 0)
		tie()->flush();
	return good();
}
// MATCH-ONLY: never called; makes this unit emit opfx.
#pragma inline_depth( 0 )
void fn_0041a652_use( std::ostream &stream ) { stream.opfx(); }
#pragma inline_depth()

namespace std
{

// The library's operator<<(ostream&, char). MATCH-ONLY: written as a
// specialization.
// FUNCTION: STARFLEETOP 0x0041a682
template<> inline basic_ostream<char, char_traits<char> >& __cdecl operator<<( basic_ostream<char, char_traits<char> >& _O, char _C )
{
	std::ios_base::iostate _St = std::ios_base::goodbit;
	const std::basic_ostream<char, std::char_traits<char> >::sentry _Ok( _O );
	if ( _Ok )
		{size_t _M = _O.width() <= 1 ? 0 : _O.width() - 1;
		_TRY_IO_BEGIN
		if ( ( _O.flags() & std::ios_base::adjustfield ) != std::ios_base::left )
			for ( ; _St == std::ios_base::goodbit && 0 < _M; --_M )
				if ( _O.rdbuf()->sputc( _O.fill() ) == EOF )
					_St |= std::ios_base::badbit;
		if ( _St == std::ios_base::goodbit && _O.rdbuf()->sputc( _C ) == EOF )
			_St |= std::ios_base::badbit;
		for ( ; _St == std::ios_base::goodbit && 0 < _M; --_M )
			if ( _O.rdbuf()->sputc( _O.fill() ) == EOF )
				_St |= std::ios_base::badbit;
		_CATCH_IO_( _O )}
	_O.width( 0 );
	_O.setstate( _St );
	return _O;
}
}
// MATCH-ONLY: never called; makes this unit emit the operator above.
#pragma inline_depth( 0 )
void fn_0041a682_use( std::ostream &stream, char value ) { stream << value; }
#pragma inline_depth()

// The library's use_facet for num_put<char>, as the header writes it, by a name of its own as the ones
// for ctype<char> (0x00404b5e) and numpunct<char> (0x004060d8): other units carry copies under the
// library's name, and those name the library's _Save, which is claimed as fn_0041b253. MATCH-ONLY:
// a template, for the reason given at fn_0041a1c9_use.
// FUNCTION: STARFLEETOP 0x0041a7d6
template<class _Facet> const _Facet& fn_0041a7d6(const std::locale& _L, const _Facet*, bool _Cfacet)
{
	static const std::locale::facet* _Psave = 0;
	std::_Lockit _Lk;
	size_t _Id = _Facet::id;
	const std::locale::facet* _Pf = _L._Getfacet(_Id, true);
	if (_Pf != 0)
		;
	else if (!_Cfacet || !_L._Iscloc())
		throw std::bad_cast("missing locale facet");
	else if (_Psave != 0)
		_Pf = _Psave;
	else
		_Pf = _Psave = (const std::locale::facet*)fn_0041b253((fn_00402b90_Obj*)new _Facet);
	return *(const _Facet*)_Pf;
}

// std::num_put<char>::do_put(bool), as the library header writes it. MATCH-ONLY: written as a
// specialization; getloc and use_facet are called by the names they are claimed under.
// FUNCTION: STARFLEETOP 0x0041a8b2
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, bool _V) const
{
	const std::numpunct<char>& _Fac = fn_004060d8(((const fn_00402b73_Src&)_X).fn_00402b73(), 0, true);
	std::string _Str;
	if (!(_X.flags() & std::ios_base::boolalpha))
		_Str.append(1, (char)(_V ? '1' : '0'));
	else if (_V)
		_Str = _Fac.truename();
	else
		_Str = _Fac.falsename();
	size_t _M = _X.width() <= 0 || (size_t)_X.width() <= _Str.size() ? 0 : _X.width() - _Str.size();
	std::ios_base::fmtflags _Afl = _X.flags() & std::ios_base::adjustfield;
	if (_Afl != std::ios_base::left)
		_F = _Rep(_F, _Fill, _M), _M = 0;
	_F = _Putc(_F, _Str.c_str(), _Str.size());
	_X.width(0);
	return (_Rep(_F, _Fill, _M));
}

// std::num_put<char>::do_put(long), as the library header writes it.
// FUNCTION: STARFLEETOP 0x0041aa4e
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, long _V) const
{
	char _Buf[2 * 32], _Fmt[6];
	return (_Iput(_F, _X, _Fill, _Buf, sprintf(_Buf, _Ifmt(_Fmt, 'd', _X.flags()), _V)));
}

// std::num_put<char>::do_put(unsigned long), as the library header writes it.
// FUNCTION: STARFLEETOP 0x0041aa99
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, unsigned long _V) const
{
	char _Buf[2 * 32], _Fmt[6];
	return (_Iput(_F, _X, _Fill, _Buf, sprintf(_Buf, _Ifmt(_Fmt, 'u', _X.flags()), _V)));
}

// std::num_put<char>::do_put(double), as the library header writes it.
// FUNCTION: STARFLEETOP 0x0041aae4
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, double _V) const
{
	char _Buf[_MAX_EXP_DIG + _MAX_SIG_DIG + 32], _Fmt[8];
	std::streamsize _Prec = _X.precision() <= 0 && !(_X.flags() & std::ios_base::fixed) ? 6 : _X.precision();
	int _Psig = _MAX_SIG_DIG < _Prec ? _MAX_SIG_DIG : _Prec;
	_Prec -= _Psig;
	return (_Fput(_F, _X, _Fill, _Buf, _Prec, sprintf(_Buf, fn_00750edb_Access::ffmt(_Fmt, 0, _X.flags()), _Psig, _V)));
}

// std::num_put<char>::do_put(long double), as the library header writes it.
// FUNCTION: STARFLEETOP 0x0041ab55
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, long double _V) const
{
	char _Buf[_MAX_EXP_DIG + _MAX_SIG_DIG + 32], _Fmt[8];
	std::streamsize _Prec = _X.precision() <= 0 && !(_X.flags() & std::ios_base::fixed) ? 6 : _X.precision();
	int _Psig = _MAX_SIG_DIG < _Prec ? _MAX_SIG_DIG : _Prec;
	_Prec -= _Psig;
	return (_Fput(_F, _X, _Fill, _Buf, _Prec, sprintf(_Buf, fn_00750edb_Access::ffmt(_Fmt, 'L', _X.flags()), _Psig, _V)));
}

// std::num_put<char>::do_put(const void*), a pointer's text with its padding. HYPOTHESIS: the
// buffer's size; the frame allows 65 to 68 bytes.
// FUNCTION: STARFLEETOP 0x0041abc6
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::do_put(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, const void* _V) const
{
	char _Buf[2 * 32 + 1];
	int _N = sprintf(_Buf, "%p", _V);
	size_t _M = _X.width() <= 0 || _X.width() <= _N ? 0 : _X.width() - _N;
	std::ios_base::fmtflags _Afl = _X.flags() & std::ios_base::adjustfield;
	if (_Afl != std::ios_base::left)
		_F = _Rep(_F, _Fill, _M), _M = 0;
	_F = _Putc(_F, _Buf, _N);
	_X.width(0);
	return (_Rep(_F, _Fill, _M));
}

// std::num_put<char>::_Fput: writes a floating-point number's text with its decimal point, trailing
// zeros and padding. MATCH-ONLY: written as a specialization; getloc and use_facet are called by the
// names they are claimed under.
// FUNCTION: STARFLEETOP 0x0041ac90
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::_Fput(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, const char* _S, size_t _Bz, size_t _N)
{
	size_t _M = _X.width() <= 0 || (size_t)_X.width() <= _Bz + _N ? 0 : _X.width() - _Bz - _N;
	std::ios_base::fmtflags _Afl = _X.flags() & std::ios_base::adjustfield;
	if (_Afl != std::ios_base::left && _Afl != std::ios_base::internal)
		_F = _Rep(_F, _Fill, _M), _M = 0;
	else if (_Afl == std::ios_base::internal)
	{
		if (0 < _N && (*_S == '+' || *_S == '-'))
		{
			_F = _Putc(_F, _S, 1);
			++_S, --_N;
		}
		_F = _Rep(_F, _Fill, _M), _M = 0;
	}
	const char* _P = (const char*)memchr(_S, localeconv()->decimal_point[0], _N);
	if (_P != 0)
	{
		const std::numpunct<char>& _Fac = fn_004060d8(((const fn_00402b73_Src&)_X).fn_00402b73(), 0, true);
		size_t _Nf = _P - _S + 1;
		_F = _Putc(_F, _S, _Nf - 1);
		_F = _Rep(_F, _Fac.decimal_point(), 1);
		_S += _Nf, _N -= _Nf;
	}
	if ((_P = (const char*)memchr(_S, 'e', _N)) != 0)
	{
		size_t _Nx = _P - _S + 1;
		_F = _Putc(_F, _S, _Nx - 1);
		_F = _Rep(_F, '0', _Bz), _Bz = 0;
		_F = _Putc(_F, _X.flags() & std::ios_base::uppercase ? "E" : "e", 1);
		_S += _Nx, _N -= _Nx;
	}
	_F = _Putc(_F, _S, _N);
	_F = _Rep(_F, '0', _Bz);
	_X.width(0);
	return (_Rep(_F, _Fill, _M));
}

// The library's num_put<char>::_Ifmt: builds the printf format of an integer. MATCH-ONLY: written as
// a specialization.
// FUNCTION: STARFLEETOP 0x0041af43
template<> inline char *std::num_put<char, fn_0041af9d_Iter>::_Ifmt(char *_Fmt, char _Spec, std::ios_base::fmtflags _Fl)
{
	char *_S = _Fmt;
	*_S++ = '%';
	if (_Fl & std::ios_base::showpos)
		*_S++ = '+';
	if (_Fl & std::ios_base::showbase)
		*_S++ = '#';
	*_S++ = 'l';
	std::ios_base::fmtflags _Bfl = _Fl & std::ios_base::basefield;
	*_S++ = _Bfl == std::ios_base::oct ? 'o'
		: _Bfl != std::ios_base::hex ? _Spec
		: _Fl & std::ios_base::uppercase ? 'X' : 'x';
	*_S = '\0';
	return (_Fmt);
}
// MATCH-ONLY: never called; a derived class reaches the protected member, so this unit emits it.
struct fn_0041af43_use : std::num_put<char, fn_0041af9d_Iter>
{
	static void use(char *fmt) { _Ifmt(fmt, 'd', 0); }
};
#pragma inline_depth( 0 )
void fn_0041af43_call( char *fmt ) { fn_0041af43_use::use(fmt); }
#pragma inline_depth()

// std::num_put<char>::_Iput: writes an integer's text with its grouping and padding, as the library
// header writes it.
// FUNCTION: STARFLEETOP 0x0041af9d
template<> inline fn_0041af9d_Iter std::num_put<char, fn_0041af9d_Iter>::_Iput(fn_0041af9d_Iter _F, std::ios_base& _X, char _Fill, char* _S, size_t _N)
{
	size_t _Pn = *_S == '+' || *_S == '-' ? 1
		: *_S == '0' && (_S[1] == 'x' || _S[1] == 'X') ? 2
		: 0;
	const std::numpunct<char>& _Fac = fn_004060d8(((const fn_00402b73_Src&)_X).fn_00402b73(), 0, true);
	const std::string _Gr = _Fac.grouping();
	const char _Ks = _Fac.thousands_sep();
	bool _Grp = '\0' < *_Gr.c_str();
	if (_Grp)
	{
		const char* _Pg = _Gr.c_str();
		size_t _I = _N;
		for (_Grp = false; *_Pg != CHAR_MAX && '\0' < *_Pg && (size_t)*_Pg < _I - _Pn; _Grp = true)
		{
			_I -= *_Pg;
			memmove(&_S[_I + 1], &_S[_I], _N + 1 - _I);
			_S[_I] = ',', ++_N;
			if ('\0' < _Pg[1])
				++_Pg;
		}
	}
	size_t _M = _X.width() <= 0 || (size_t)_X.width() <= _N ? 0 : _X.width() - _N;
	std::ios_base::fmtflags _Afl = _X.flags() & std::ios_base::adjustfield;
	if (_Afl != std::ios_base::left && _Afl != std::ios_base::internal)
		_F = _Rep(_F, _Fill, _M), _M = 0;
	else if (_Afl == std::ios_base::internal)
	{
		_F = _Putc(_F, _S, _Pn);
		_S += _Pn, _N -= _Pn;
		_F = _Rep(_F, _Fill, _M), _M = 0;
	}
	if (!_Grp)
		_F = _Putc(_F, _S, _N);
	else
		for (; ; ++_S, --_N)
		{
			size_t _Np = strcspn(_S, ",");
			_F = _Putc(_F, _S, _Np);
			_S += _Np, _N -= _Np;
			if (_N == 0)
				break;
			if (_Ks != (char)0)
				_F = _Rep(_F, _Ks, 1);
		}
	_X.width(0);
	return (_Rep(_F, _Fill, _M));
}

template const std::num_put<char, fn_0041af9d_Iter>& fn_0041a7d6(const std::locale& _L, const std::num_put<char, fn_0041af9d_Iter>*, bool _Cfacet);
