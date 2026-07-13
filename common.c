#include "mp3_header.h"

unsigned int to_little_endian(unsigned char s[4])
{
    return (s[0] << 24) | (s[1] << 16) | (s[2] << 8) | s[3];
}

unsigned int to_big_endian(unsigned int size)
{
    unsigned char *p = (unsigned char *)&size;
    return (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
}
