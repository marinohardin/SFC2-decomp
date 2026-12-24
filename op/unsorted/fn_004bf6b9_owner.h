#ifndef fn_004bf6b9_owner_h
#define fn_004bf6b9_owner_h 1

class fn_004d3ef7_object;
class tValueBase;

// HYPOTHESIS: the object at 0x009254f8, the value objects registered by name; 0x004bf6b9 takes
// two longs. fn_004D2000.cpp declares it as fn_004cb4a7_target.
class fn_004bf6b9_owner
{
public:
	tValueBase* fn_004bf65f( const char* name );
	bool fn_004bf6b9( long arg1, long arg2 );
	// HYPOTHESIS: both look a name up; 0x004bf774's callers use the object as a tMinMaxFloat.
	tValueBase* fn_004bf6ea( long name );
	bool fn_004bf74f( long arg1, float arg2 );
	class tMinMaxFloat* fn_004bf774( long name );
	void fn_004caf1b( fn_004d3ef7_object* arg1 );
	void fn_004caf40( fn_004d3ef7_object* arg1, long arg2 );
	void fn_004cb0ab( fn_004d3ef7_object* arg1 );
	long fn_004cb602( long arg1 );
	void fn_004cb56f( long arg1, long arg2, long arg3 );
	void fn_004cb5bd( long arg1 );
	void fn_004cb12a();
	void fn_004cb4a7( long arg1, long arg2 );
	class fn_004d35bf_object* fn_004cb4f8( long arg1 );
};

#endif	// fn_004bf6b9_owner_h
