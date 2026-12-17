// Unit:      unsorted/fn_006B5FE0.cpp
// Functions: 0x006b5fe0 to 0x006b5ff0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x006b5fe0
int tView3D_GetVersion()
{
	return 3;
}

// HYPOTHESIS: the surface's class and the other arguments' types are unknown. The surface is
// locked through slot 7 and released through slot 8; 0x006b6080 answers the size when it gets no buffer.
class fn_006b5ff0_surface
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual bool vfunction8();
	virtual void vfunction9();
};

int fn_006b6080( void *buffer, int param_1, fn_006b5ff0_surface *surface, int param_3, int param_4 );

// FUNCTION: STARFLEETOP 0x006b5ff0
void *CompressSprite( int param_1, fn_006b5ff0_surface *surface, int param_3, int param_4 )
{
	if( !surface->vfunction8() )
		return 0;

	int size = fn_006b6080( 0, param_1, surface, param_3, param_4 );
	if( size == 0 )
	{
		surface->vfunction9();
		return 0;
	}

	void *buffer = new char[size];
	if( buffer == 0 )
	{
		surface->vfunction9();
		return 0;
	}

	fn_006b6080( buffer, param_1, surface, param_3, param_4 );
	surface->vfunction9();
	return buffer;
}
