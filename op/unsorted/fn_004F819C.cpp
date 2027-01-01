#include <stdlib.h>

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tHypermass.h"

void fn_004bd431();	// the empty exit destructor

// The effect's grids; their constructors are specializations of other units.
template<> tHypermass<12>::tHypermass();
template<> tHypermass<16>::tHypermass();
template<> tHypermass<20>::tHypermass();
template<> tHypermass<24>::tHypermass();
template<> tHypermass<28>::tHypermass();
template<> tHypermass<32>::tHypermass();
template<> tHypermass<36>::tHypermass();

extern char g_009461ac;
extern long g_00857c14;
extern long g_00857c18;

// HYPOTHESIS: the atexit registration of a global whose initializer (not listed) jumps here.
// FUNCTION: STARFLEETOP 0x004f80f0
void fn_004f80f0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix; its name is not known.
// FUNCTION: STARFLEETOP 0x004f8101
tMatrix g_00946168;

// HYPOTHESIS: the name of this global is not known.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00946158_VALUE tPoint3( 0.0f, 0.3f, 1.0f )
// FUNCTION: STARFLEETOP 0x004f8118
tPoint3 g_00946158 = g_00946158_VALUE;

// HYPOTHESIS: the names of these seven grids are not known.
// FUNCTION: STARFLEETOP 0x004f8138
tHypermass<12> g_00945838;
// FUNCTION: STARFLEETOP 0x004f8147
tHypermass<16> g_00944818;
// FUNCTION: STARFLEETOP 0x004f8156
tHypermass<20> g_00942ef8;
// FUNCTION: STARFLEETOP 0x004f8165
tHypermass<24> g_00940ad8;
// FUNCTION: STARFLEETOP 0x004f8174
tHypermass<28> g_0093d9b8;
// FUNCTION: STARFLEETOP 0x004f8183
tHypermass<32> g_00939998;
// FUNCTION: STARFLEETOP 0x004f8192
tHypermass<36> g_00934878;

// FUNCTION: STARFLEETOP 0x004f819c
void fn_004f819c()
{
	if (!g_009461ac)
	{
		g_00857c14 = g_008cc620->vfunction2( "assets/textures/skybgnd-mono.BMP", 1, 0, 0 );
		g_00857c18 = g_008cc620->vfunction2( "assets/textures/SkyBgnd.bmp", 1, 0, 0 );
	}
	g_009461ac = 1;
}
