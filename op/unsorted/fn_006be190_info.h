#ifndef FN_006BE190_INFO_H
#define FN_006BE190_INFO_H

// HYPOTHESIS: profile fields follow the keys and copy lengths in 0x006bd330 and 0x006be320.
struct fn_006be190_info {
	char *nick, *email, *first, *last, *homepage;
	int icq;
	char zip[11], country[3];
	int day, month, year, sex, mask;
};

#endif
