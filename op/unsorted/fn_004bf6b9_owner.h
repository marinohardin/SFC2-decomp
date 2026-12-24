//	fn_004bf6b9_owner.h: the class of the object at 0x009254f8.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004bf6b9_owner_h
#define fn_004bf6b9_owner_h 1

class fn_004d3ef7_object;

class fn_004bf6b9_owner
{
public:
	void fn_004bf6b9( long arg1, long arg2 );
	void fn_004bf6ea( long arg1 );
	void fn_004bf74f( long arg1, float arg2 );
	void fn_004caf1b( fn_004d3ef7_object* arg1 );
	void fn_004caf40( fn_004d3ef7_object* arg1, long arg2 );
	void fn_004cb0ab( fn_004d3ef7_object* arg1 );
	long fn_004cb602( long arg1 );
	void fn_004cb56f( long arg1, long arg2, long arg3 );
	void fn_004cb5bd( long arg1 );
	void fn_004cb12a();
	void fn_004cb4a7( long arg1, long arg2 );
	class fn_004d35bf_object* fn_004cb4f8( long arg1 );

	// HYPOTHESIS: the layout is read from 0x004caf40.
	char field_00[ 0x2c ];
	char field_2c[ 0x14 ];	// the map 0x004cb62a indexes: a visual object by its control id
	unsigned char field_40;	// set once field_41 is read
	unsigned char field_41;	// the setting "UIDebug"
};

#endif	// fn_004bf6b9_owner_h
