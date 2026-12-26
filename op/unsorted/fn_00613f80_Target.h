//	fn_00613f80_Target.h: a DirectPlay session, as the enumeration at 0x00619bc0 lists it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00613f80_Target_h
#define fn_00613f80_Target_h 1

// HYPOTHESIS: 0x00616540 hands the session description it read to this member function.
class fn_00613f80_Target
{
public:
	// HYPOTHESIS: 0x00613f50; 0x00619bc0 hands it a session description too, so it is taken for
	// this class's constructor.
	fn_00613f80_Target( const void* pDesc );
	void fn_00613f80( void* pDesc );
	char fPad[0x54];	// the size 0x00619bc0 allocates
};

#endif	// fn_00613f80_Target_h
