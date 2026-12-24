//	fn_00529e49_owner.h: the record 0x00531306 fills through 0x00529e49.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00529e49_owner_h
#define fn_00529e49_owner_h 1

// HYPOTHESIS: the class's name is unknown. tSecurityPanel's 0x0048d2b4 builds one on its stack
// (0x130 bytes), hands it to 0x0052ce47, which passes it on to 0x00531306, and destroys it.
class fn_00529e49_owner
{
public:
	fn_00529e49_owner();	// 0x00529c78
	~fn_00529e49_owner();	// 0x00529e92
	void fn_00529e49(void *p);

	char	m_00[0x4];
	// HYPOTHESIS: a std::string (0x0052e41e assigns a file name to it); left as bytes, so that
	// this header does not need <string>.
	char	m_04[0x10];
	char	m_14[0xd4 - 0x14];
	int	m_d4;	// HYPOTHESIS: flags; 0x0048d2b4 tests 0x10
	char	m_d8[0x130 - 0xd8];
};

#endif	// fn_00529e49_owner_h
