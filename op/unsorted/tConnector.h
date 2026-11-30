//	tConnector.h: tConnector (RTTI, vtable 0x0079fa5c); tReconnector's first member follows
//	at +0x2c.
// Evidence:  class (original file unknown)

#ifndef tConnector_h
#define tConnector_h 1

class tValueBase;

class tConnector
{
public:
	tConnector();
	virtual ~tConnector();
	virtual void fn_00671820( long a, int b );
	// The shared body (0x00401038) is `ret 4`: one argument.
	virtual void fn_00401038( long a );
	// HYPOTHESIS: the argument's type is not known; 0x00496462 passes the object it connects.
	void fn_00671880( void *object );
	// HYPOTHESIS: files a value object under a name in the container at +0x4; the derived
	// classes' registration steps call it once per value (0x004a743a, 0x004a9695).
	void fn_00482c00( tValueBase *aValue, const char *aName );

	char m04[0x28 - 0x04];
	// HYPOTHESIS: the object connected; 0x00671880 compares it with its argument and stores it.
	void *m28;
};

#endif
