#include "dmp3d/common/stream_basicfile.h"

// HYPOTHESIS: a chunk header of two 4-byte values, the tag and the data size. Its layout is
// declared only in unsorted/t3DVisual_Model.cpp, so it is read here through a cast.
struct tChunk_0042dd9b;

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
