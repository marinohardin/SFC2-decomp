// Unit:      unsorted/fn_0073E000.cpp
// Functions: 0x0073e046 to 0x0073eef6, 36 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdio.h>
#include <stdlib.h>

int fn_00746a39(int fd);
extern int g_00c7fee0;
extern char* g_00c7ffc0[2];

// HYPOTHESIS: temporarily buffer terminal output on stdout and stderr.
// 0x0073e2e0 removes the temporary buffer after the formatted write.
// FUNCTION: STARFLEETOP 0x0073e253
int fn_0073e253(FILE* stream)
{
	if (!fn_00746a39(stream->_file))
		return 0;
	int index;
	if (stream == stdout)
		index = 0;
	else if (stream == stderr)
		index = 1;
	else
		return 0;
	++g_00c7fee0;
	if (stream->_flag & 0x10c)
		return 0;
	if (!g_00c7ffc0[index] && !(g_00c7ffc0[index] = (char*)malloc(4096)))
	{
		stream->_ptr = stream->_base = (char*)&stream->_charbuf;
		stream->_cnt = stream->_bufsiz = 2;
	}
	else
	{
		stream->_ptr = stream->_base = g_00c7ffc0[index];
		stream->_cnt = stream->_bufsiz = 4096;
	}
	stream->_flag |= 0x1102;
	return 1;
}

int fn_00736d20(FILE* stream);

// HYPOTHESIS: 0x1000 marks a temporary buffer installed by 0x0073e253.
// FUNCTION: STARFLEETOP 0x0073e2e0
void fn_0073e2e0(int temporary, FILE* stream)
{
	if (temporary && (stream->_flag & 0x1000))
	{
		fn_00736d20(stream);
		stream->_flag &= ~0x1100;
		stream->_bufsiz = 0;
		stream->_ptr = 0;
		stream->_base = 0;
	}
}
