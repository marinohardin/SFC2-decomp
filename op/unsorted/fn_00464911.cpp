// Unit:      unsorted/fn_00464911.cpp
// Functions: 0x00464911 to 0x00464be8, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00464ae0_record.h"

fn_00464ae0_record fn_00464ae0(fn_00464ae0_record a, fn_00464ae0_record b, fn_00464ae0_record c);

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431); the object is not known and it has no initializer of its own.
// FUNCTION: STARFLEETOP 0x00464905
void fn_00464905()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the library's _Sort and _Insertion_sort_1 (<algorithm>), instantiated for this record.
// MATCH-ONLY: written as specializations so their bodies sit in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00464911
template<> void _Sort( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record* )
	{for (; _SORT_MAX < _L - _F; )
		{fn_00464ae0_record* _M = _Unguarded_partition(_F, _L, fn_00464ae0(fn_00464ae0_record(*_F),
			fn_00464ae0_record(*(_F + (_L - _F) / 2)), fn_00464ae0_record(*(_L - 1))));
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, (fn_00464ae0_record*)0), _L = _M;
		else
			_Sort(_F, _M, (fn_00464ae0_record*)0), _F = _M; }}

// FUNCTION: STARFLEETOP 0x00464a00
template<> void _Insertion_sort_1( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record* )
	{if (_F != _L)
		for (fn_00464ae0_record* _M = _F; ++_M != _L; )
			{fn_00464ae0_record _V = *_M;
			if (!(_V < *_F))
				_Unguarded_insert(_M, _V);
			else
				{copy_backward(_F, _M, _M + 1);
				*_F = _V; }}}
}

// HYPOTHESIS: the standard library's median of three, instantiated for this record.
// FUNCTION: STARFLEETOP 0x00464ae0
fn_00464ae0_record fn_00464ae0(fn_00464ae0_record a, fn_00464ae0_record b, fn_00464ae0_record c)
{
	if (a < b)
		return (b < c ? b : a < c ? c : a);
	else
		return (a < c ? a : b < c ? c : b);
}

#include <algorithm>

// HYPOTHESIS: the library's _Unguarded_partition (<algorithm>), instantiated for this record.
// MATCH-ONLY: written as a specialization so its body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00464b6a
template<> fn_00464ae0_record* _Unguarded_partition( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record _Piv )
	{for (; ; ++_F)
		{for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L); }}
}

namespace tState_Namespace_GameBrowser { class tState_GameBrowser; }
namespace tState_Namespace_Credits { class tState_Credits; }
namespace tState_Namespace_Upsell { class tState_Upsell; }
namespace tState_Namespace_SingleCampaignScreen { class tState_SingleCampaignScreen; }
namespace tState_Namespace_Setup { class tState_Setup; }
namespace tState_Namespace_Tactical { class tState_Tactical; tState_Tactical *fn_004adc83(); }
class tState_Campaign;
class tState_Skirmish;
class tState_HotKeys;

int fn_0060a7c9();
void* fn_004de2c5();
int fn_004ebb8d();
void* fn_004dff41();
void* fn_004e52dd();
void* fn_004e4bd1();
void* fn_004e6567();
void* fn_004e1e51();
void* fn_004e09c4();
int fn_004dc195();
int fn_004e727d();
int fn_004df5fc();
int fn_004dac66();
int fn_004e988b();
int fn_004e44ec();
void* fn_004234cf();
char *fn_00462fd2();
void* __stdcall FUN_00473c34();
tState_Namespace_GameBrowser::tState_GameBrowser *fn_00466393();
void* fn_00474fc7();
void* fn_0046991c();
void* fn_00477a2f();
tState_Namespace_Credits::tState_Credits *fn_00461c23();
tState_Namespace_Upsell::tState_Upsell *fn_00489610();
char *fn_004645c0();
char *fn_004857c2();
void* fn_0048a6e6();
tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen *fn_0047dd62();
char *fn_0047f720();
void* fn_0046d048();
void* fn_0045d8ca();
void* __stdcall fn_0047b30f();
void* __stdcall fn_00479c5a();
void* fn_0046b612();
void* fn_00479a91();
tState_Campaign *fn_0045dec8();
tState_Skirmish *fn_00482a2e();
tState_HotKeys *fn_0046b450();
char *fn_0047bc58();
tState_Namespace_Setup::tState_Setup *fn_0047c197();
void* fn_004848be();

// HYPOTHESIS: a sum that keeps the units of the game states and others linked; the one caller drops
// it. One statement per call: in a single expression VC6 reorders the calls (same bytes, wrong targets).
// FUNCTION: STARFLEETOP 0x00464be8
int fn_00464be8()
{
	int total = fn_0060a7c9();
	total += (int)fn_004de2c5();
	total += fn_004ebb8d();
	total += (int)fn_004dff41();
	total += (int)fn_004e52dd();
	total += (int)fn_004e4bd1();
	total += (int)fn_004e6567();
	total += (int)fn_004e1e51();
	total += (int)fn_004e09c4();
	total += fn_004dc195();
	total += fn_004e727d();
	total += fn_004df5fc();
	total += fn_004dac66();
	total += fn_004e988b();
	total += fn_004e44ec();
	total += (int)fn_004234cf();
	total += (int)fn_00462fd2();
	total += (int)FUN_00473c34();
	total += (int)fn_00466393();
	total += (int)fn_00474fc7();
	total += (int)fn_0046991c();
	total += (int)fn_00477a2f();
	total += (int)fn_00461c23();
	total += (int)fn_00489610();
	total += (int)fn_004645c0();
	total += (int)fn_004857c2();
	total += (int)fn_0048a6e6();
	total += (int)fn_0047dd62();
	total += (int)fn_0047f720();
	total += (int)fn_0046d048();
	total += (int)fn_0045d8ca();
	total += (int)fn_0047b30f();
	total += (int)fn_00479c5a();
	total += (int)fn_0046b612();
	total += (int)fn_00479a91();
	total += (int)fn_0045dec8();
	total += (int)fn_00482a2e();
	total += (int)tState_Namespace_Tactical::fn_004adc83();
	total += (int)fn_0046b450();
	total += (int)fn_0047bc58();
	total += (int)fn_0047c197();
	total += (int)fn_004848be();
	return total;
}
