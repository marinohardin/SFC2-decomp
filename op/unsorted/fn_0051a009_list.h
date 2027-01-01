//	fn_0051a009_list.h: the list of 0x14-byte entries whose constructor is 0x0051a009.
// Evidence:  0x0051a009 and 0x00518f89 (original name and file unknown)

#ifndef fn_0051a009_list_h
#define fn_0051a009_list_h 1

// HYPOTHESIS: the holder of an array of 0x20 entries of 0x14 bytes and their count; each entry is
// built by the constructor at 0x0051872f. Neither the holder's nor the entry's real name is known.
struct fn_0051872f_elem
{
	fn_0051872f_elem();

	char	pad00[0x14];
};

struct fn_0051a009_list
{
	fn_0051872f_elem	m_00[0x20];
	int	m_280;

	fn_0051a009_list();
};

#endif	// fn_0051a009_list_h
