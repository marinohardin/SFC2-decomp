//	tConnector.h: tConnector (RTTI, vtable 0x0079fa5c, 0x28 bytes); the classes derived from it
//	start their own members at +0x28 (tSkirmConnector's destructor, 0x00482b17).
// Evidence:  class (original file unknown)

#ifndef tConnector_h
#define tConnector_h 1

class tValueBase;
class tNotifiee;
class tString;

class tConnector
{
public:
	tConnector();
	virtual ~tConnector();
	// tScrollBox's override (0x00688cf0) adds the notifiee to the value the name stands for.
	virtual void fn_00671820( tNotifiee *notifiee, tString &name );
	// The shared body (0x00401038) is `ret 4`: one argument.
	virtual void fn_00401038( long a );
	// HYPOTHESIS: the argument's type is not known; 0x00496462 passes the object it connects.
	void fn_00671880( void *object );
	// HYPOTHESIS: files a value object under a name in the container at +0x4; the derived
	// classes' registration steps call it once per value (0x004a743a, 0x004a9695).
	void fn_00482c00( tValueBase *aValue, const char *aName );

	char m04[0x28 - 0x04];
};
typedef char tConnector_size_is_0x28[ sizeof( tConnector ) == 0x28 ? 1 : -1 ];

#endif
