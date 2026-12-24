//	fn_00529e49_owner.h: the record 0x00531306 fills through 0x00529e49.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00529e49_owner_h
#define fn_00529e49_owner_h 1

// HYPOTHESIS: the class's name is unknown. tSecurityPanel's 0x0048d2b4 builds one on its stack
// (0x130 bytes), hands it to 0x0052ce47, which passes it on to 0x00531306, and destroys it.
// HYPOTHESIS: an object the record owns and deletes; only its virtual destructor is known.
class fn_00529e49_item
{
public:
	virtual ~fn_00529e49_item();
};

class fn_00529e49_owner
{
public:
	fn_00529e49_owner();	// 0x00529c78
	~fn_00529e49_owner();	// 0x00529e92
	fn_00529e49_owner &fn_00529e49(void *p);
	void fn_00529f6c(void *p);

	char	m_00[0xd4];
	int	m_d4;	// HYPOTHESIS: flags; 0x0048d2b4 tests 0x10
	fn_00529e49_item	*m_d8[20];
	int	m_128;	// HYPOTHESIS: the number of items
	char	m_12c[0x130 - 0x12c];
};

#endif	// fn_00529e49_owner_h
