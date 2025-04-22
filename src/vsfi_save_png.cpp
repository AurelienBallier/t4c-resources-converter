/***********************************************************************
* This file is a part of TnC The Next Coming (The 4th Coming rebuild)
* Copyright (C) 2005  Noth
*
* This program is free software; you can redistribute it and/or
* modify it under the terms of the GNU General Public License
* as published by the Free Software Foundation; either version 2
* of the License, or (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License
* aint with this program; if not, write to the Free Software
* Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/
#include "vsfinterface.h"

/**
 * \fn VSFInterface::save_png(struct _sprite *, char *)
 * \return bool : r�ussite ou non
 * \param struct _sprite * : pointeur vers la structure du sprite � enregistrer
 * \param char * : nom du png a cr�er
 * \brief Cette fonction enregistre le sprite pass� en argument dans un fichier png.
 */
bool VSFInterface::save_png(struct _sprite *spr, char *out_name)
{
  if (!spr) 
     return false;
  if (!spr->pixels)
    read_sprite(spr);
    
  char fname[255];
  sprintf(fname, "%s\\%s.png", out_name, spr->nom);
  write_png(fname, spr->largeur, spr->hauteur, spr->pixels, spr->palette, spr->transparence);
  unload_sprite(spr);

    return true;
}

/**
 * \fn VSFInterface::save_png(char *, char *)
 * \return bool : r�ussite ou non
 * \param char * : nom du sprite � enregistrer
 * \param char * : nom du png a cr�er
 * \brief Cette fonction enregistre le sprite pass� en argument dans un fichier png.
 */
bool VSFInterface::save_png(char *sprite_name, char *out_name, bool all_palettes)
{
  struct _sprite *spr = get_sprite_by_name(sprite_name);
  if (!spr) {
    printf("Unable to get sprite: '%s'\n", sprite_name);
    return false;
  }

  if (!spr->pixels)
    read_sprite(spr);
    
  char fname[255];
  sprintf(fname, "%s/%s.png", out_name, sprite_name);
  //printf("hello");

  if(spr->largeur <= 0) {
    printf("Invalid width for: %s (%d)\n", fname, spr->largeur);
    return false;
  } else if(spr->hauteur <= 0) {
    printf("Invalid height for: %s (%d)\n", fname, spr->hauteur);
    return false;
  } else if(spr->palette == NULL) {
    printf("Invalid palette: %s (%p)\n", fname, spr->palette);
    return false;
  }

  //printf("Write file %s: (%d, %d) - %s %p\n", fname, spr->largeur, spr->hauteur, spr->palette->nom, spr->pixels);

  if(!all_palettes) {
    if(palettes_exception.find(spr->nom) != palettes_exception.end()) {     
      
      struct _palette *pal = liste_palettes;
      while (pal) {
        if (strcmp(pal->nom, (char*)(palettes_exception[spr->nom].c_str())) == 0) {
          write_png(fname, spr->largeur, spr->hauteur, spr->pixels, pal, spr->transparence);
          break;
        }
        pal = pal->next;
      }
      
    } else {
      write_png(fname, spr->largeur, spr->hauteur, spr->pixels, spr->palette, spr->transparence);
    }

    unload_sprite(spr);
  } else  {
    //Sauvegarde avec ttes les palettes
    struct _palette *pal = liste_palettes;
    while (pal)
    {
    char fname[255];
    sprintf(fname, "%s/%s %s.png", out_name, sprite_name, pal->nom);
    write_png(fname, spr->largeur, spr->hauteur, spr->pixels, pal, spr->transparence);
    pal = pal->next;
    }
  }

  return true;
}

/**
 * \fn VSFInterface::write_png(char *, int, int, unsigned char *, struct _palette *)
 * \param char * : Name of the file to create
 * \param int : width
 * \param int : height
 * \param unsigned char * :  data
 * \param struct _palette * : palette to use
 * \brief This create a png file on the filesystem.
 */
void VSFInterface::write_png(const char *f_name, int width, int height, const unsigned char *matrix, struct _palette *pal, unsigned char transparence) {
    std::vector<unsigned char> image;
    image.resize(width * height * 4); // RGBA format

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int idx = y * width + x;
            unsigned char pixel_index = matrix[idx];

            image[4 * idx + 0] = pal->rgb[pixel_index].r; // R
            image[4 * idx + 1] = pal->rgb[pixel_index].g; // G
            image[4 * idx + 2] = pal->rgb[pixel_index].b; // B
            image[4 * idx + 3] = (pixel_index == transparence) ? 0 : 255; // A (transparent if matches)
        }
    }

    unsigned error = lodepng::encode(f_name, image, width, height);

    if (error) {
        fprintf(stderr, "PNG encoding error (%s) %u: %s\n", f_name, error, lodepng_error_text(error));
    }
}