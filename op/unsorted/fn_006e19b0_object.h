//	fn_006e19b0_object.h: the reader a received message is taken apart with.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e19b0_object_h
#define fn_006e19b0_object_h 1

// HYPOTHESIS: the class is not known; 0x005d870f reads two bytes and a dword from it.
class fn_006e19b0_object
{
public:
	unsigned char fn_006e19b0();
	unsigned long fn_006e19d0();
	const void* fn_006e1700(unsigned long size);	// throws WONAPI::ReadBufferException

	unsigned long m00;	// how far it has read
	const char* m04;
	unsigned long m08;	// the size of the data
};

#endif
