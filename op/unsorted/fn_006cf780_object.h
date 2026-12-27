//	fn_006cf780_object.h: a value ordered by six of its bytes.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006cf780_object_h
#define fn_006cf780_object_h 1

// HYPOTHESIS: a value ordered by the six bytes at offset 2; the class is not known.
class fn_006cf780_object
{
public:
	bool fn_006cf780(const fn_006cf780_object &other) const;

	unsigned char	m_00[2];
	unsigned char	m_02[6];
};

#endif
