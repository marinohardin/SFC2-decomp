//	c_00c692fc_Object.h: the class of the object that 0x00c692fc points to.
//	Moved from unsorted/tMachine.cpp so unsorted/fn_0067F000.cpp can read it.

#ifndef c_00c692fc_Object_h
#define c_00c692fc_Object_h 1

struct tRect;

// HYPOTHESIS: the object at 0x00c692fc; slot 11 takes the words of an interpreter's answer, the
// group's id, the interpreter's number and the function to call when it is done.
class c_00c692fc_Object
{
public:
	virtual void vfunction1();
	virtual void vfunction2( tRect area );	// HYPOTHESIS: 0x0067f830 gives it the area to play in
	// HYPOTHESIS: 0x0067f830 passes the addresses of two blocks of three words (all 0 by default).
	virtual void vfunction3( const int *a, const int *b );
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12( int *data, int id, int thread, void (*done)( int, int, int ) );
};

#endif	// end c_00c692fc_Object_h block
