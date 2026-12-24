//	fn_004D3143.h: the cdecl helpers of fn_004D3143.cpp that other units call.
// Evidence:  calls (original names and file unknown)

#ifndef fn_004D3143_h
#define fn_004D3143_h 1

class tString;
class tValueBase;
class c_00468677_source;

#include "unsorted/tVarImageBtn.h"

// HYPOTHESIS: the parameter types are the ones the callers in tState_NetSetup and
// tState_GameConnections pass (control names, a value object, a control id); the widths of the
// bool parameters are the byte compares in the bodies (0x004d34c5, 0x004d35bf), and
// 0x004d31ed returns the found flag in al.
void fn_004d3179( const char* name, const tString& value );
bool fn_004d31ed( const char* name, int arg, void* p, int width, int height );
void fn_004d32c4( const char* name );
void fn_004d3331( const char* name );
void fn_004d3340( const char* name );
// HYPOTHESIS: returns the control with the given id.
c_00468677_source* fn_004d3446( int id );
// HYPOTHESIS: the second argument is the group's name.
void fn_004d346f( const char* name, const char* group );
// HYPOTHESIS: enables (true) or disables (false) the control with the given id.
void fn_004d34c5( int id, bool enable );
// HYPOTHESIS: the same for the control with the given name in the given group.
void fn_004d34e8( long name, long group, char enable );
void fn_004d3564( const char* psz1, const char* psz2, int n );
// Reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );
// HYPOTHESIS: binds a value object to a control name; registers a control name; unregisters
// one; and unbinds a value object from a name, returning it (deleted first when asked).
void fn_004d35ac( tValueBase* value, const char* name );
tValueBase* fn_004d35bf( const char* name, bool del );
void fn_004d35e3( const char* name, const char* group, int n );
void fn_004d35fa( const char* name );
void fn_004d3774( int id );

class c_tListBox_Base_Event;
class tAsset;

// HYPOTHESIS: a reduced declaration; tVarButtonGroup is a tVisObject through tVisGroup, and
// 0x0045f4c2 is the base's member.
// MATCH-ONLY: the reduced declaration is what the callers compile against; the constructor's
// unit (fn_004BE773.cpp) defines TVARBUTTONGROUP_WITH_BASES to see the real bases, which the
// constructor's bytes show.
#ifdef TVARBUTTONGROUP_WITH_BASES
#include "unsorted/tFleetEntry.h"
#define tVarButtonGroup tVarButtonGroup : public tVisGroup, public tVisNotifiee
#endif
class tVarButtonGroup
{
#undef tVarButtonGroup
public:
#ifndef TVARBUTTONGROUP_WITH_BASES
	virtual void vfunction0();
	// HYPOTHESIS: slot 1 takes the group itself; 0x004b54ba pushes it.
	virtual bool vfunction1( tVarButtonGroup *group );
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual bool vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	bool fn_004b54ba();
	// Slot 30 of the vftable: hands the event to tVisGroup's handler.
	bool fn_004bec5f( c_tListBox_Base_Event *event );
	// HYPOTHESIS: finds the group's button with the given name; 0x004d6501 calls it on its group.
	tVarImageBtn *fn_004bec6b( const char *name );
	// Slot 36 of the vftable: loads the group from its asset.
	void fn_004bebc9( tAsset *asset );
	// Slot 41 of the vftable: puts a prefix before the group's name and its children's.
	void fn_004becea( const char *prefix );
#endif

	tVarButtonGroup();	// 0x004beaef
	// HYPOTHESIS: the object's size, 0x104, is what 0x004beaba allocates; no member is read here.
#ifndef TVARBUTTONGROUP_WITH_BASES
	unsigned char fVarButtonGroupRest[ 0x104 - 4 ];
#endif
};

#endif	// fn_004D3143_h
