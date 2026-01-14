#ifndef CONVERTISSEUR_H
# define CONVERTISSEUR_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

// Platform-specific includes
#ifdef _WIN32
    #include <direct.h>
    #include <io.h>
    #define mkdir(dir, mode) _mkdir(dir)
#else
    #include <dirent.h>
#endif

#include <zlib.h>
#include <iostream>
#include "vsfkey.h"

char * decode(char *, char*);
bool extraction_sons(char *, char *);
bool extraction_sprites(char *, char *);
bool extraction_maps(char *, char *);
unsigned int get_hash_val(unsigned int id_spr, unsigned int x, unsigned int y); //recherche le sprite correspondant a id_sprite et renvoie le hash du nom
bool load_index(char *src);

#endif
