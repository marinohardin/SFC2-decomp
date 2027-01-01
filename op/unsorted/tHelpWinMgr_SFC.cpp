// Unit:      unsorted/tHelpWinMgr_SFC.cpp
// Functions: 0x004c525d to 0x004c55d9, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a string copy that cannot throw; the original constructor sets up no unwinding.
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

#include "unsorted/tHelpWinMgr_SFC.h"
// tHelpWinMgr_Base and tHelpWinMgr_SFC are in unsorted/tHelpWinMgr_SFC.h; empty lines keep the
// line numbers.

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration of a static with an empty destructor (0x004bd431), at the
// start of the object; written as a function.
// FUNCTION: STARFLEETOP 0x004c5247
void fn_004c5247()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the global manager at 0x00925378; its name is not known.
// FUNCTION: STARFLEETOP 0x004c5273
// FUNCTION: STARFLEETOP 0x004c5267
// FUNCTION: STARFLEETOP 0x004c525d
tHelpWinMgr_SFC g_00925378;

// HYPOTHESIS: the manager as tHelpMgr_SFC.cpp calls it, under the class that unit declares.
class fn_00925370_Object;
// MATCH-ONLY: the original stores the address at run time, as for 0x009252b4.
inline fn_00925370_Object *fn_emit_004c5282()
{
	return (fn_00925370_Object *)&g_00925378;
}
// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_004c5282_value fn_emit_004c5282()
// FUNCTION: STARFLEETOP 0x004c5282
fn_00925370_Object *g_p00925370 = fn_emit_004c5282_value;






// FUNCTION: STARFLEETOP 0x004c528d
tHelpWinMgr_SFC::tHelpWinMgr_SFC()
    : m04(0), m08(0), m0c(0)
{
    strcpy(m0d, "assets/help/");
}

// FUNCTION: STARFLEETOP 0x004c52b5
// FUNCTION: STARFLEETOP 0x004c52d1
tHelpWinMgr_SFC::~tHelpWinMgr_SFC()
{
    fn_004c533a();
}

#include "Tiger/tbasicfile.h"

// FUNCTION: STARFLEETOP 0x004c5304
inline tHelpWinMgr_Base::~tHelpWinMgr_Base()
{
}

// FUNCTION: STARFLEETOP 0x004c530b ??_GtHelpWinMgr_Base@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004c5328
unsigned char tHelpWinMgr_SFC::fn_004c5328()
{
    m04 = tBasicFile::mNewBasicFile();
    bool created = m04 != 0;
    return created;
}

// FUNCTION: STARFLEETOP 0x004c533a
void tHelpWinMgr_SFC::fn_004c533a()
{
    fn_004c55d9();
    if ( m08 ) {
        delete m08;
        m08 = 0;
    }
    if ( m04 ) {
        m04->mDispose();
        m04 = 0;
    }
}

// HYPOTHESIS: view the global through its tObjBase interface. The manager adds
// the frame through slot 4 in 0x004c5366 and removes it through slot 5 here.
extern tObjBase *g_00c690d0;

// HYPOTHESIS: a string append that cannot throw, like the copy above.
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );

// HYPOTHESIS: shows the help file of the name given, from the help folder, at a position.
// FUNCTION: STARFLEETOP 0x004c5366
bool tHelpWinMgr_SFC::fn_004c5366( const char *name, int x, int y )
{
    if ( m0c )
        fn_004c55d9();
    if ( !m08 )
        m08 = new tFrame( this );
    if ( !m08 )
        return false;
    char path[260];
    if ( m0d[0] ) {
        strcpy( path, m0d );
        strcat( path, name );
    }
    else
        strcpy( path, name );
    if ( !m04 )
        return false;
    if ( !m04->mOpenForRead( path ) )
        return false;
    unsigned long size = m04->mFileSize();
    char *page = new char[size + 1];
    if ( !page ) {
        m04->mClose();
        return false;
    }
    unsigned long read = m04->mRead( page, size );
    m04->mClose();
    if ( read != size ) {
        delete page;
        return false;
    }
    page[size] = 0;
    bool shown = m08->fn_004c5af7( (int)page, x, y );
    delete page;
    if ( shown ) {
        if ( g_00c690d0 ) {
            g_00c690d0->vfunction5( m08 );
            m0c = 1;
        }
        else {
            delete m08;
            m08 = 0;
            shown = false;
        }
    }
    return shown;
}

// HYPOTHESIS: shows the help text given, wrapped as a page, in the frame at a position.
// FUNCTION: STARFLEETOP 0x004c54b5
bool tHelpWinMgr_SFC::fn_004c54b5( const tString &text, int x, int y )
{
    if ( m0c )
        fn_004c55d9();
    if ( !m08 ) {
        m08 = new tFrame( this );
        if ( !m08 )
            return false;
    }
    tString head( "<HTML><HEAD></HEAD><BODY><BR>" );
    tString tail( "<BR></BODY></HTML>" );
    tString page( head + text + tail );
    bool shown = m08->fn_004c5af7( (int)page.mCharStr(), x, y );
    if ( shown ) {
        if ( g_00c690d0 ) {
            g_00c690d0->vfunction5( m08 );
            m0c = 1;
        }
        else {
            delete m08;
            m08 = 0;
            shown = false;
        }
    }
    return shown;
}

// FUNCTION: STARFLEETOP 0x004c55d9
void tHelpWinMgr_SFC::fn_004c55d9()
{
    if ( m0c ) {
        m0c = 0;
        tObjBase *owner;
        if ( m08 && ( owner = g_00c690d0 ) != 0 ) {
            m08->vfunction18();
            owner->vfunction6( m08, 1 );
        }
    }
}
