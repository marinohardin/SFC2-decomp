//	fn_004587a5_Object.h: the class of the object at 0x0090bf18.
// Evidence:  class (original name and file unknown)

#ifndef fn_004587a5_Object_h
#define fn_004587a5_Object_h 1

// HYPOTHESIS: a constructor (it returns `this`) of a class the exe gives no name; the types of
// its members are guesses, and the ones not written here are padding.
class fn_004587a5_Object
{
public:
	fn_004587a5_Object();
	~fn_004587a5_Object();
	// HYPOTHESIS: 0x0047ad51 calls it on g_0090bf18 with 1; 0x004730ba passes a byte in a register.
	void fn_0045b76b( unsigned char a );
	void fn_0045b82f( const char *aName );	// HYPOTHESIS: 0x00534fc1 passes a script's name
	// HYPOTHESIS: these are methods of this class: 0x0045bed7 passes its own this to the other
	// three and clears the byte at +0x10, and they stand beside 0x0045b82f.
	void fn_0045a580();
	void fn_0045b7ad( const char *aName );
	void fn_0045b97d();
	// HYPOTHESIS: 0x0047c021 calls these two on g_0090bf18.
	void fn_0045a51a();
	void fn_0045a837( const char *aMap, const char *aScript, int a );
	// HYPOTHESIS: 0x00426f1a passes a team record's +0x4c and +0x50 and keeps the result as a race.
	int fn_0045ba1b( unsigned int aKind, unsigned int aMask );
	void fn_0045bed7( const unsigned char *aBuffer, unsigned long aSize );
	char m00;
	char m01;
	long m04;
	char m08;
	long m0c;
	char m10[2];
	char m12;
};

extern fn_004587a5_Object g_0090bf18;

#endif	// fn_004587a5_Object_h
