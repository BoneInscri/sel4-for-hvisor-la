#include <stdlib.h>
#include <string.h>

extern unsigned short __seed48[7];

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-parameter"
unsigned short *seed48(unsigned short *s)
{
	static unsigned short p[3];
	memcpy(p, __seed48, sizeof p);
	memcpy(__seed48, s, sizeof p);
	return p;
}
#pragma GCC diagnostic pop
