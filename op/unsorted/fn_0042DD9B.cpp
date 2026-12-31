#include <windows.h>

#include "Tiger/tvectormath.h"
#include "dmp3d/common/stream_basicfile.h"

// HYPOTHESIS: a chunk header of two 4-byte values, the tag and the data size. Its layout is
// declared only in unsorted/t3DVisual_Model.cpp, so it is read here through a cast.
struct tChunk_0042dd9b;

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: tMatrix declares no destructor here.
// FUNCTION: STARFLEETOP 0x0042dd78
void fn_0042dd78()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008f57b0; its name is not known.
// FUNCTION: STARFLEETOP 0x0042dd89
tMatrix g_008f57b0;

// HYPOTHESIS: returns the stream it was given, as the original leaves it in eax. The caller's
// declaration in unsorted/t3DVisual_Model.cpp still says void.
// FUNCTION: STARFLEETOP 0x0042dd9b
tStream_BasicFile *fn_0042dd9b(tStream_BasicFile *stream, tChunk_0042dd9b *chunk)
{
	unsigned long *value = (unsigned long *)chunk;
	stream->mByteInput(value, 4);
	stream->mByteInput(value + 1, 4);
	return stream;
}

// FUNCTION: STARFLEETOP 0x0042ddc1
tStream_BasicFile &operator>>(tStream_BasicFile &stream, tPoint3 &point)
{
	stream.mByteInput(&point.x, 4);
	stream.mByteInput(&point.y, 4);
	stream.mByteInput(&point.z, 4);
	return stream;
}

// HYPOTHESIS: the four bytes are a Windows RGBQUAD, stored in the stream as red, green, blue,
// reserved.
// FUNCTION: STARFLEETOP 0x0042ddf4
tStream_BasicFile &operator>>(tStream_BasicFile &stream, RGBQUAD &color)
{
	stream.mByteInput(&color.rgbRed, 1);
	stream.mByteInput(&color.rgbGreen, 1);
	stream.mByteInput(&color.rgbBlue, 1);
	stream.mByteInput(&color.rgbReserved, 1);
	return stream;
}

// MATCH-ONLY: inlined in the original, so it has no address of its own.
inline tStream_BasicFile &operator>>(tStream_BasicFile &stream, int &value)
{
	stream.mByteInput(&value, 4);
	return stream;
}

// HYPOTHESIS: a record of nine dwords read field by field; the first dword holds flags, bit
// 0x20 says the last two fields are present, and the fourth is a colour. The record's type is
// not recovered, so it is read through offsets.
// FUNCTION: STARFLEETOP 0x0042de34
tStream_BasicFile *fn_0042de34(tStream_BasicFile *stream, int *record)
{
	*stream >> record[0];
	*stream >> *(RGBQUAD *)&record[1] >> record[2] >> record[3] >> record[4];
	*stream >> record[5];
	*stream >> record[6];
	if (record[0] & 0x20)
	{
		*stream >> record[7];
		*stream >> record[8];
	}
	return stream;
}
