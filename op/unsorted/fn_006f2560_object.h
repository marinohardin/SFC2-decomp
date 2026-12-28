//	fn_006f2560_object.h: moved from unsorted/fn_006F2000.cpp so that another unit can use it.

#ifndef fn_006f2560_object_h
#define fn_006f2560_object_h 1

class fn_006f2630_object;

// HYPOTHESIS: the owner of the thread object; 0x006f25c0 is taken to be its member too.
class fn_006f2560_object
{
public:
	void fn_006f2560();
	void fn_006f25c0( unsigned long milliseconds );

	fn_006f2630_object* field_0;
	bool field_4;
};

#endif // fn_006f2560_object_h
