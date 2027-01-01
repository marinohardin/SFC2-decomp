#ifndef fn_00744a09_pool_h
#define fn_00744a09_pool_h

#include <new.h>

typedef void *(__cdecl *fn_00744a09_alloc)(unsigned);
typedef void (__cdecl *fn_00744a09_free)(void *);

// HYPOTHESIS: the name builder uses a bump allocator backed by linked
// blocks of 512 bytes. Its nested allocations draw from the same global pool.
struct fn_00744a09_pool {
	struct Block {
		Block *next;
		char bytes[508];
		Block() : next(0) {}
	};
	fn_00744a09_alloc allocate;
	fn_00744a09_free release;
	Block *first, *last;
	unsigned remaining;
	void *fn_00744a09(unsigned int size, int direct);
};
extern fn_00744a09_pool g_00c800e0;

// Replicator::operator+= (0x0074531f) and operator[] (0x00745366)
// both name DName in their decorated symbols.
// HYPOTHESIS: the simple constructors only store fields. Construction
// that can call the allocation callback still takes the pool overload.
class DName;
struct fn_0074538f_node {
	virtual int length() = 0;
	virtual char lastChar() = 0;
	virtual char *copy(char *, int) = 0;
	fn_0074538f_node *next;
	fn_0074538f_node() throw();
	fn_0074538f_node *fn_0074539c();
	fn_0074538f_node *fn_007453f1(fn_0074538f_node *);
	void *operator new(unsigned size, int direct) { return g_00c800e0.fn_00744a09(size, direct); }
};

struct fn_0074541a_char : fn_0074538f_node {
	char ch;
	fn_0074541a_char(char) throw();
	virtual int length();
	virtual char lastChar();
	virtual char *copy(char *, int);
};

struct fn_00745454_text : fn_0074538f_node {
	char *text;
	int size;
	fn_00745454_text(const char *, int);
	virtual int length();
	virtual char lastChar();
	virtual char *copy(char *, int);
};

struct fn_00745500_ref : fn_0074538f_node {
	DName *value;
	fn_00745500_ref(DName *) throw();
	virtual int length();
	virtual char lastChar();
	virtual char *copy(char *, int);
};

struct fn_00745576_status : fn_0074538f_node {
	int code, size;
	fn_00745576_status(int) throw();
	virtual int length();
	virtual char lastChar();
	virtual char *copy(char *, int);
};

// HYPOTHESIS: the adjacent fields at +4 are signed status and three flags.
// Numeric values 1 and 3 represent invalid or failed names, 2 is truncated.
class DName {
public:
	fn_0074538f_node *node;
	signed int status : 4;
	unsigned flag4 : 1;
	unsigned flag5 : 1;
	unsigned flag6 : 1;

	void *operator new(unsigned size, int direct) { return g_00c800e0.fn_00744a09(size, direct); }
	DName() throw();
	DName(char);
	DName(const DName &);
	DName(DName *);
	DName(const char *);
	DName(const char *&, char);
	DName(unsigned int);
	DName(int);
	DName(fn_0074538f_node *) throw();
	int fn_00744cf5() const;
	int fn_00744d09() const;
	int fn_00744d1e() const;
	int fn_00744d39() const;
	int fn_00744d54() const;
	char fn_00744d7b() const;
	char *fn_00744db5(char *, int) const;
	DName operator+(char) const;
	DName operator+(const char *) const;
	DName operator+(const DName &) const;
	DName operator+(int) const;
	DName &fn_00744f6f(char);
	DName &fn_00744fd4(const char *);
	DName &operator+=(const DName &);
	DName &fn_007450a4(int);
	DName &fn_0074511d(const DName &);
	DName &fn_00745159(char);
	DName &fn_00745172(const char *);
	DName &operator=(const DName &);
	DName &fn_007451ed(int);
	void fn_00745266(const char *, int);
};

int fn_007455e3(const char *);
char *fn_007455f3(char *, const char *, unsigned int);
extern int g_00c8010c;
extern const char *g_007bc0b4[];
extern const char *g_00c800fc;
DName fn_00741e8c();
DName fn_007433a1(DName *);
DName fn_0074414b(const DName &, char, const DName &, int);

// The accessors index ten slots at +4. The fallback DName objects
// at +0x2c and +0x34 are initialized by 0x00745301.
class Replicator {
public:
	int index;
	DName *slots[10];
	DName error, invalid;
	Replicator();
};
const char *fn_007449f0(int index);
DName fn_00741bbb();
unsigned long fn_00741f07();
DName fn_00743166();
DName fn_00743455(const DName &);
DName fn_0074379d(const DName &);
DName fn_00743cb0(const DName &);
DName fn_0074454d(const DName &, int);
DName fn_007445df(const DName &);
DName fn_00744955();

#endif
