//	tTigerQ3Glue.h
//
//	The 3D driver glue, one global object at 0x0090db70. Name from the exe's RTTI, vftable
//	0x007b79bc.
//
#if !defined( tTigerQ3Glue_h )
#define tTigerQ3Glue_h

class tApplication;

// Layout from the constructor 0x00672b00, which clears five words and stores the object at
// 0x00c68c24; the destructor 0x00672b40 clears that word again.
class tTigerQ3Glue
{
public:
	tTigerQ3Glue();
	virtual ~tTigerQ3Glue();
	// HYPOTHESIS: the vftable's second and third slots; the type of their argument is not known.
	virtual void fn_00672f80( void *arg1 );
	virtual void fn_006734b0( void *arg1 );
	// HYPOTHESIS: opens the glue (0x00469e75 passes the application, two of its values and 1).
	bool fn_00672b60( tApplication *app, int arg2, int arg3, int mode );
	// HYPOTHESIS: 0x00672b60 calls both on itself; the second closes what it opened.
	void fn_006945c0();
	void fn_00672f40();

	// HYPOTHESIS: the parameters' types; the callers use the global object at 0x0090db70.
	bool fn_006734e0( int x, int y, int buttons, int message );
	bool fn_006735e0( unsigned int key );

	int field_04[5];	// HYPOTHESIS: the types
};

// HYPOTHESIS: 0x18, the end of the last word the constructor clears.
typedef char tTigerQ3Glue_size_is_0x18[ sizeof( tTigerQ3Glue ) == 0x18 ? 1 : -1 ];

#endif
