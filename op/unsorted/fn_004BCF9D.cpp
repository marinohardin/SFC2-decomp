#include <memory>

// HYPOTHESIS: the owned type is the one 0x004bcfd3 returns; it has no declaration in a header.
class fn_004bcfd3_class;

// HYPOTHESIS: an owning pointer; the initializer clears a byte flag and then a pointer.
// FUNCTION: STARFLEETOP 0x004bcfac
// FUNCTION: STARFLEETOP 0x004bcf9d
std::auto_ptr<fn_004bcfd3_class> g_0091a288;
