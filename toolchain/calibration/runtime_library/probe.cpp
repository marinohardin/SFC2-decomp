// Probes for the runtime library's compile flags (toolchain/calibration/runtime_library.md):
// small functions of the runtime area, written to the behaviour of the original at the address
// named on each; every probe's name carries that address. All names are placeholders, not
// recovered identifiers.

struct Probe_00737f63 { int offset, table, entry; };

// STARFLEETOP 0x00737f63
int probe_00737f63(char *object, const Probe_00737f63 &at)
{
    int n = 0;
    if (at.table >= 0) {
        n = at.table;
        n += *(int *)(*(char **)(object + n) + at.entry);
    }
    n += at.offset;
    return n;
}

// STARFLEETOP 0x0073b74b
void probe_0073b74b(void (**p)(), void (**end)())
{
    while (p < end) {
        if (*p)
            (**p)();
        ++p;
    }
}

// STARFLEETOP 0x007413f0
char *probe_007413f0(char *p, int n)
{
    *p++ = (char)(n / 10 + '0');
    *p++ = (char)(n % 10 + '0');
    return p;
}

struct Probe_00744d54_Node {
    virtual int length() const;
    Probe_00744d54_Node *next;
};

struct Probe_00744d54 {
    Probe_00744d54_Node *first;
    int empty() const;
    int length() const;
};

// STARFLEETOP 0x00744d54
int Probe_00744d54::length() const
{
    int n = 0;
    if (!empty())
        for (Probe_00744d54_Node *p = first; p; p = p->next)
            n += p->length();
    return n;
}

// STARFLEETOP 0x007465bd
int probe_007465bd(int *p)
{
    for (int i = 0; i < 3; i++)
        if (p[i])
            return 0;
    return 1;
}

// STARFLEETOP 0x0074a0f5
void probe_0074a0f5(unsigned *p)
{
    unsigned low = p[0] & 0x80000000 ? 1 : 0;
    unsigned mid = p[1] & 0x80000000 ? 1 : 0;
    p[0] <<= 1;
    p[1] = p[1] << 1 | low;
    p[2] = p[2] << 1 | mid;
}

struct Probe_0074c0ee;
struct Probe_0074c0ee_Call {
    Probe_0074c0ee_Call *next;
    int index;
    void (*function)(int, Probe_0074c0ee &, int);
};

struct Probe_0074c0ee {
    char pad[0x1c];
    Probe_0074c0ee_Call *calls;
    void run(int event);
};

// STARFLEETOP 0x0074c0ee
void Probe_0074c0ee::run(int event)
{
    for (Probe_0074c0ee_Call *p = calls; p; p = p->next)
        (*p->function)(event, *this, p->index);
}

struct Probe_007526a8_Buffer { unsigned short get(); };

struct Probe_007526a8 {
    Probe_007526a8_Buffer *buffer;
    bool got;
    unsigned short value;
    unsigned short peek();
};

// STARFLEETOP 0x007526a8
unsigned short Probe_007526a8::peek()
{
    unsigned short c;
    if (buffer == 0 || (c = buffer->get()) == 0xffff)
        buffer = 0;
    else
        value = c;
    got = true;
    return value;
}

extern "C" unsigned strlen(const char *);
unsigned short probe_widen(int c);

// STARFLEETOP 0x007535df (its call of strlen stays a call only without /Oi)
unsigned short *probe_007535df(const char *s)
{
    unsigned n = strlen(s) + 1;
    unsigned short *first = new unsigned short[n];
    for (unsigned short *p = first; 0 < n; --n, ++p, ++s)
        *p = probe_widen(*s);
    return first;
}

struct Probe_00754565 { long hash(const char *p, const char *end) const; };

// STARFLEETOP 0x00754565
long Probe_00754565::hash(const char *p, const char *end) const
{
    unsigned long h = 0;
    for (; p != end; ++p)
        h = (h << 8 | h >> 24) + *p;
    return (long)h;
}

int probe_convert(unsigned short *to, const char *from, int size, int *state, void *locale);

// STARFLEETOP 0x00756f8d
unsigned short probe_00756f8d(int c)
{
    if (c == -1)
        return 0xffff;
    char from = (char)c;
    int state = 0;
    unsigned short to;
    return probe_convert(&to, &from, 1, &state, 0) < 0 ? 0xffff : to;
}

int probe_open(const char *name, int mode);
int probe_time(int handle, int *times);
int probe_shut(int handle);

// STARFLEETOP 0x0075a656
int probe_0075a656(const char *name, int *times)
{
    int handle = probe_open(name, 0x8002);
    if (handle < 0)
        return -1;
    int result = probe_time(handle, times);
    probe_shut(handle);
    return result;
}

void probe_lock(void *file);
void probe_unlock(void *file);
unsigned short probe_put(int c, void *file);

// STARFLEETOP 0x0075a86e
unsigned short probe_0075a86e(int c, void *file)
{
    probe_lock(file);
    unsigned short result = probe_put(c, file);
    probe_unlock(file);
    return result;
}
