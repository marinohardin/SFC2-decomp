//	fn_005e95b8_object.h: the queue whose destructor is 0x005e95b8 (unsorted/fn_005E9000.cpp).

#ifndef fn_005e95b8_object_h
#define fn_005e95b8_object_h 1

// HYPOTHESIS: a queue like those of unsorted/fn_005F745F.cpp: the destructor pops while the
// count at +0x10 is not zero (0x005e9b49), then frees the block map (0x005d97c1, a body the
// queues share).
class fn_005e95b8_object
{
public:
	~fn_005e95b8_object();
	void fn_005e9b49();
	void fn_005d97c1();

	char	m_00[0x10];
	unsigned int	m_10;
};

#endif
