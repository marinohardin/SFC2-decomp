//	tState_Namespace_FilmRoom__tState_FilmRoom.cpp: tState_Namespace_FilmRoom::tState_FilmRoom.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tListBox_Select.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tstring.h"
#include "Tiger/tpart.h"
#include "Tiger/tFSSession.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_004645c6_owner.h"
#include <string.h>

// HYPOTHESIS: the state's name, a pointer variable at 0x0084498c to "FilmRoom".
extern char *g_0084498c;

// HYPOTHESIS: a table of 15 pairs of words at 0x008449ac, the first of each pair a control name
// ("GoBack" first); this function does not read the second.
extern char *g_008449ac[15][2];

// Defined in fn_004D3143.cpp; its header does not declare it yet.
bool fn_004d37c1( long arg1 );

// HYPOTHESIS: a pointer variable at 0x0090d5fc to a control name.
extern char *g_0090d5fc;

// Defined in fn_004CBD87.cpp.
void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004cbdae( const char *spec, int index, const char *name, const tString &value, tString &result );
void fn_004cbe85( const char *spec, int index, const char *name, long value, tString &result );
extern const char *g_00844998;

// HYPOTHESIS: fifteen pairs of control names. The second column starts at g_008449ac.
extern const char *g_008449a8[];

// HYPOTHESIS: the first word of a recording's header, checked before it is listed.
extern int g_00844988;
// HYPOTHESIS: pointer variables to control names: the radio at 0x0084499c and the two
// confirmation dialogs, for deleting (0x008449a0) and overwriting (0x008449a4).
extern const char *g_0084499c;
extern const char *g_008449a0;
extern const char *g_008449a4;
// HYPOTHESIS: passed by address to fn_004d31ed; its type is not known.
extern char g_00844a20[];

int fn_0040f9ea(char *a, char *b);
char fn_0046a713();
void fn_0060d7c6();
// HYPOTHESIS: the argument is the address of a tString, as 0x0060de73 passes it.
void fn_0060de93( char *aRecord );
void *fn_0060df6e();
void fn_007364c0( char *aDest, const char *aSource );
// HYPOTHESIS: a C runtime function that deletes the file with the name.
int fn_00738748( const char *name );

namespace tState_Namespace_FilmRoom
{

class tState_FilmRoom : public tGameState
{
public:
	void fn_00464103();
	void fn_00463cad( int index );
	bool fn_004641e4( bool check );
	void fn_00463618();
	tState_FilmRoom();
	virtual char *vfunction13();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual void vfunction15( c_0046aa10_message *msg );
	// HYPOTHESIS: a member, as the call passes this in ecx.
	void fn_004636e2();
	// HYPOTHESIS: a member, as the call passes this in ecx.
	void fn_00464032(const char *name);
	// HYPOTHESIS: returns the selected recording's file name.
	tString fn_0046409d();

	// HYPOTHESIS: the types and meanings of the members at 0x0c and 0x50; 0x0c is a list.
	// The selection calls at +0x114 and +0x118 in 0x004641e4 identify tListBox_Select.
	tListBox_Select *m_0c;
	// The destructor destroys this value at 0x10.
	tValueI<tString> m_10;	char *m_50;
	int m_54;	// HYPOTHESIS: the selected recording index, set by 0x00463cad.
	// HYPOTHESIS: a mode with the values 0, 1 and others.
	int m_58;
	bool m_5c;	// HYPOTHESIS: true while the exit confirmation is open.
};

// FUNCTION: STARFLEETOP 0x00463612
char *tState_FilmRoom::vfunction13()
{
	return g_0084498c;
}

// HYPOTHESIS: a state member by the call from 0x00463726 and the fields at +0x10 and +0x58.
// FUNCTION: STARFLEETOP 0x00463618
void tState_FilmRoom::fn_00463618()
{
	for (const char **p = g_008449a8; (int)p < (int)(g_008449a8 + 30); p += 2)
		fn_004d35e3( p[0], p[1], 0 );
	fn_004d35ac( new tValueI<tString>, g_0090d5fc );
	m_10 = tString( "" );
	fn_004d35ac( &m_10, "FileName" );
	m_58 = 0;
}

// FUNCTION: STARFLEETOP 0x004636e2
void tState_FilmRoom::fn_004636e2()
{
	for (int i = 0; i < 15; i++)
		fn_004d35fa(g_008449ac[i][0]);
	delete fn_004d35bf(g_0090d5fc, false);
	fn_004d35bf("FileName", false);
}

// FUNCTION: STARFLEETOP 0x00463726
bool tState_FilmRoom::vfunction2()
{
	fn_00463618();
	gObject_0090b730.fn_0060ca42( 0 );
	m_50 = g_0084498c;
	fn_004d31ed( g_0084498c, 1, g_00844a20, 640, 480 );
	g_0090b670.fn_0045860b();
	m_0c = (tListBox_Select *)fn_004d3446( 0x10004 );
	if (m_0c)
	{
		m_0c->vfunction51();
		tFileSession session;
		tDir dir = session.mGetAppPath().mGetParentDir();
		int extLength = strlen( ".rec" );
		tPathIterator iterator = dir.mGetPathIterator();
		tPath path;
		for (path = iterator.mFirst(); path.mValid(); path = iterator.mNext( path ))
		{
			char *name = path.mGetName().mCharStr();
			int length = strlen( name );
			tDate date = path.mGetDate();
			if (length > extLength && fn_0040f9ea( name + (length - extLength), ".rec" ) == 0)
			{
				tBasicFile *file = tBasicFile::mNewBasicFile();
				if (file)
				{
					// The header fn_00463cad reads.
					int header[31];
					if (file->mOpenForRead( name ) &&
						file->mRead( header, sizeof(header) ) == sizeof(header) &&
						header[0] == g_00844988)
						fn_00464032( name );
					file->mClose();
					file->mDispose();
				}
			}
		}
		fn_00464103();
	}
	fn_00463cad( 0 );
	fn_004d3564( vfunction13(), g_0084499c, gObject_0092deb4->vfunction29() ? 2 : 1 );
	fn_004d3774( 0x1000b );
	m_5c = false;
	fn_0060d7c6();
	return true;
}

// FUNCTION: STARFLEETOP 0x0046395c
bool tState_FilmRoom::vfunction4()
{
	fn_004636e2();
	fn_004d32c4(m_50);
	m_0c = 0;
	return true;
}

// FUNCTION: STARFLEETOP 0x00463975
void tState_FilmRoom::vfunction3()
{
	c_0046aa10_message msg;

	while (fn_0046aa10( &msg ))
	{
		if (m_5c)
		{
			switch (msg.id)
			{
			case 0x10010:
				m_5c = false;
				fn_004d32c4( "CC_A3_ExitGame" );
				break;
			case 0x1000f:
				fn_004d32c4( "CC_A3_ExitGame" );
				fn_00469e0c( "Upsell" );
				return;
			}
			continue;
		}
		if (m_58 != 0)
		{
			switch (msg.id)
			{
			case 0x10009:
				fn_004641e4( false );
			case 0x1000a:
				m_58 = 0;
				fn_004d32c4( g_008449a4 );
				break;
			case 0x10007:
				{
					int index = m_0c->vfunction71();
					tString name = fn_0046409d();
					m_0c->vfunction56( m_0c->vfunction71() );
					fn_00738748( name.mCharStr() );
					fn_00463cad( index );
				}
			case 0x10008:
				m_58 = 0;
				fn_004d32c4( g_008449a0 );
				break;
			}
			continue;
		}
		switch (msg.id)
		{
		case 0x10002:
			fn_004d3774( 0x1000b );
			if (!fn_004641e4( true ))
			{
				fn_004d31ed( g_008449a4, 0, 0, 640, 480 );
				m_58 = 1;
			}
			break;
		case 0x10000:
			fn_0046a713();
			break;
		case 0x202:
			if (m_0c->vfunction71() != m_54)
			{
				fn_00463cad( m_0c->vfunction71() );
				break;
			}
		case 0x10001:
			{
				tString name = fn_0046409d();
				fn_0060de93( (char *)&tString( "Gen_Playback.scr" ) );
				fn_0060df6e();
				gNetControl.fn_00434439( name.mCharStr() );
			}
			break;
		case 0x102:
			fn_004d31ed( "CC_A3_ExitGame", 0, 0, 640, 480 );
			m_5c = true;
			break;
		case 0x10003:
			fn_004d31ed( g_008449a0, 0, 0, 640, 480 );
			m_58 = 2;
			break;
		case 0x1000d:
			fn_00469e0c( "VesselLibrary" );
			break;
		case 0x1000c:
			fn_00469e0c( "HotKeys" );
			break;
		case 0x10006:
			{
				long choice = fn_004d3551( (long)vfunction13(), (long)g_0084499c );
				gObject_0092deb4->vfunction28( (char)(choice - 1) );
			}
			break;
		case 0x1000e:
			fn_00469e0c( "Credits" );
			return;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00463c4e
void tState_FilmRoom::vfunction15( c_0046aa10_message *msg )
{
	switch (msg->m_04)
	{
	case 0x103:
		if (m_58 != 0)
			msg->id = m_58 == 1 ? 0x1000a : 0x10008;
		else
			msg->id = 0x10000;
		break;
	case 0x102:
		if (m_58 != 0)
			msg->id = m_58 == 1 ? 0x10009 : 0x10007;
		else if (!fn_004d37c1(0x1000b))
			msg->id = 0x10002;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x00463cad
void tState_FilmRoom::fn_00463cad( int index )
{
	m_10 = "";
	tString details;
	bool flag = true;
	int count;
	if (m_0c && (count = m_0c->vfunction45()) != 0)
	{
		if (count <= index)
			index = count - 1;
		m_0c->vfunction70( index );
		m_54 = index;
		tString fileName = fn_0046409d();
		tString name( fileName );
		long pos = name.find( ".rec", 0 );
		if (pos > 0)
			name.mEndStrAt( pos );
		m_10 = name;
		tBasicFile *file = tBasicFile::mNewBasicFile();
		if (file)
		{
			// Reads 0x7c bytes. The two strings start at +4 and +0x54, and the
			// MissionType and RaceName indices occupy the last two words.
			int header[31];
			if (file->mOpenForRead( fileName.mCharStr() ) &&
				file->mRead( header, sizeof(header) ) == sizeof(header))
			{
				tString line;
				fn_004cbdae( "FilmDetail", 0, "title", tString( (const char *)(header + 1) ), line );
				details = line;
				details += "\n";
				fn_004cbdae( "FilmDetail", 1, "missionmap", tString( (const char *)(header + 21) ), line );
				details += line;
				details += "\n";
				tString value;
				fn_004cbd87( "MissionType", header[29], value );
				fn_004cbdae( "FilmDetail", 2, "missiontype", value, line );
				details += line;
				details += "\n";
				fn_004cbd87( "RaceName", header[30], value );
				fn_004cbdae( "FilmDetail", 3, "racetype", value, line );
				details += line;
				details += "\n";
				fn_004cbe85( "FilmDetail", 4, "filesize", file->mFileSize(), line );
				details += line;
				details += "\n";
			}
			file->mClose();
			file->mDispose();
		}
		m_0c->vfunction68( true, 0 );
		flag = false;
	}
	fn_004d3179( g_00844998, details );
	fn_004d34c5( 0x10001, flag );
	fn_004d34c5( 0x10002, flag );
	fn_004d34c5( 0x10003, flag );
}

// FUNCTION: STARFLEETOP 0x00464032
void tState_FilmRoom::fn_00464032(const char *name)
{
	tString text(name);
	long pos = text.find(".rec", 0);
	if (pos > 0)
		text.mEndStrAt(pos);
	m_0c->vfunction55(&text, -1, 0, -1);
}

// FUNCTION: STARFLEETOP 0x0046409d
tString tState_FilmRoom::fn_0046409d()
{
	// The list exposes the selected item's data pointer as an int (0x004c754b).
	tString text(*(tString *)m_0c->vfunction69());
	text += ".rec";
	return text;
}

// Takes the recordings off the list and adds them back sorted by name.
// HYPOTHESIS: the vector is the library's, of fn_00464ae0_record; the casts name the copies the
// linker kept of its destructor (0x00571a7a) and its push_back (0x004645c6).
// FUNCTION: STARFLEETOP 0x00464103
void tState_FilmRoom::fn_00464103()
{
	if (m_0c)
	{
		fn_005717f7_vector files;
		int i = m_0c->vfunction45();
		while (i--)
		{
			m_0c->vfunction70( i );
			tString name = fn_0046409d();
			fn_00464ae0_record file;
			fn_007364c0( file.m00.m00, name.mCharStr() );
			((fn_004645c6_owner *)&files)->fn_004645c6( (int)&file );
			std::sort( (fn_00464ae0_record *)files.m_first, (fn_00464ae0_record *)files.m_last );
		}
		m_0c->vfunction51();
		for (fn_00464ae0_record *p = (fn_00464ae0_record *)files.m_first; p != (fn_00464ae0_record *)files.m_last; ++p)
			fn_00464032( p->m00.m00 );
	}
}

// HYPOTHESIS: the flag checks whether the requested recording name is already in the list.
// FUNCTION: STARFLEETOP 0x004641e4
bool tState_FilmRoom::fn_004641e4( bool check )
{
	if (m_0c && m_0c->vfunction45())
	{
		int selected = m_0c->vfunction71();
		tString original = fn_0046409d();
		tString name = m_10;
		if (!name.mStrLen())
			return true;
		if (name.find( ".rec", 0 ) <= 0)
			name += ".rec";

		bool found = false;
		int i = m_0c->vfunction45();
		while (i--)
		{
			m_0c->vfunction70( i );
			tString item = fn_0046409d();
			if (item == name)
			{
				found = true;
				break;
			}
		}
		if (check && found)
		{
			m_0c->vfunction70( selected );
			return false;
		}
		if (original == name)
			return true;

		tBasicFile *input = tBasicFile::mNewBasicFile();
		tBasicFile *output = tBasicFile::mNewBasicFile();
		if (input && output && input->mOpenForRead( original.mCharStr() ) &&
			output->mOpenForWrite( name.mCharStr() ))
		{
			char buffer[1024];
			int count;
			while ((count = input->mRead( buffer, 1024 )) > 0 && count <= 1024)
				output->mWrite( buffer, count );
			fn_00464032( name.mCharStr() );
			fn_00464103();
			selected = 0;
			i = m_0c->vfunction45();
			while (i--)
			{
				m_0c->vfunction70( i );
				tString item = fn_0046409d();
				if (item == name)
				{
					selected = i;
					if (found)
					{
						m_0c->vfunction56( m_0c->vfunction71() );
						selected = i - 1;
					}
					break;
				}
			}
		}
		if (input)
		{
			input->mClose();
			input->mDispose();
		}
		if (output)
		{
			output->mClose();
			output->mDispose();
		}
		fn_00463cad( selected );
	}
	return true;
}

// The destructor is the compiler's own: the class declares none. The deleting destructor
// (0x004645a4) is unclaimed, as there is no destructor definition to stack it on.
// FUNCTION: STARFLEETOP 0x00464500 ??1tState_FilmRoom@tState_Namespace_FilmRoom@@UAE@XZ

// HYPOTHESIS: the one object of the state; the code after the class's constructor and deleting
// destructor has the shape of its initializer and atexit pieces. Its name is ours.
tState_FilmRoom g_tState_FilmRoom;

// HYPOTHESIS: a declared constructor with an empty body; the compiler's own would give the
// same code.
// FUNCTION: STARFLEETOP 0x00464553
tState_FilmRoom::tState_FilmRoom()
{
}

}

// FUNCTION: STARFLEETOP 0x004645a4 ??_GtState_FilmRoom@tState_Namespace_FilmRoom@@UAEPAXI@Z
