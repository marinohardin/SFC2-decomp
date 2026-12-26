//	fn_005ee1f6_owner.h: the class of the mission members in fn_005EE000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ee1f6_owner_h
#define fn_005ee1f6_owner_h 1

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"

class c_00546027;
class tClock;
class tObject_0042496f;
class tStoresState;
namespace nStoredProcedureArguments { class tReadyToPlayRequest; }

// HYPOTHESIS: the class of the members below is not identified (no name or vftable is tied
// to them). It may be tMatchedMission, whose 0x005ee5d4 (hypothesised) follows in this page.
// Only the offsets they use are laid out; member names and types are not recovered. That the
// members from 0x005ee872 on belong to it rests on the optex and the offsets fitting.
class fn_005ee1f6_owner
{
public:
	bool fn_005ee15c( void* argument );
	bool fn_005ee1a9( void* argument );
	// HYPOTHESIS: the argument's type is not identified; only its sub-object at +0x18 is used.
	void fn_005ee800( void* argument, bool flag );
	void fn_005ee894();
	void fn_005ef111( int state );
	unsigned char fn_005ee1f6();
	std::string fn_005ee218();
	unsigned char fn_005ee289();
	long fn_005ee2ab();
	unsigned char* fn_005ee30a();
	c_00546027* fn_005ee32d( tObject_0042496f* entity );
	void fn_005ee3f7( tObject_0042496f* entity );
	void fn_005ee4d5( tStoresState* stores );
	void fn_005ee757();
	void fn_005ee7b7();
	unsigned char fn_005ee872();
	void fn_005eea68( int param_1, const std::vector< class tShip > & ships, bool param_3 );
	// HYPOTHESIS: this class's, from its place in the page; 0x005ec491 hands it the request it has
	// read. Whether it returns anything is not known.
	void fn_005eeb64( const nStoredProcedureArguments::tReadyToPlayRequest& request );
	void fn_005eeca9( unsigned char value );
	unsigned char fn_005eecb6();
	void fn_005eecbd( const std::string& text );
	void fn_005eed93();
	void fn_005eeda7();
	void fn_005eee39( long value );
	void fn_005eeee1( long value );
	void fn_005eef89();
	void fn_005ef01b();
	void fn_005ef0ad( long milliseconds );
	void fn_005ef0df( long milliseconds );
	void fn_005ef462();
	void fn_005edf1d();

	unsigned char	f_00[ 0x04 ];
	unsigned char	f_04;
	unsigned char	f_05;
	unsigned char	f_06[ 0x44 - 0x06 ];
	unsigned char	f_44;
	unsigned char	f_45[ 0x78 - 0x45 ];
	unsigned char	f_78[ 0x8c - 0x78 ];
	std::string		f_8c;
	unsigned char	f_9c[ 0xb4 - 0x9c ];
	unsigned char	f_b4[ 0x14c - 0xb4 ];
	std::string		f_14c;
	std::string		f_15c;
	std::string		f_16c;
	long			f_17c;	// HYPOTHESIS: a state; 0x005ef71a tests it against 3
	long			f_180;	// HYPOTHESIS: seconds, set from milliseconds by 0x005ef0ad
	long			f_184;	// HYPOTHESIS: seconds, set from milliseconds by 0x005ef0df
	long			f_188;	// HYPOTHESIS: set from f_180 by 0x005ef111
	long			f_18c;	// HYPOTHESIS: set from f_184 by 0x005ef111
	tClock*			f_190;	// the tWinClock 0x005edca8 makes
	int32u			f_194;	// HYPOTHESIS: the clock's time when 0x005ef111 last set the state
	unsigned char	f_198;
	tOptex			f_19c;
};

#endif	// fn_005ee1f6_owner_h
