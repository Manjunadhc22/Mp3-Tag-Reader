#ifndef MP3_HEADER_H
#define MP3_HEADER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void view_mp3_tag(const char *filename);
void edit_mp3_tag(const char *option, const char *new_value, const char *filename);

#endif
