# Introduction

    This work is based on [TnC tools](http://tnc.sourceforge.net/) from Roh.

    The objective is to transform The Fourth Coming MMORPG (T4C) game files into usable data (rmap, wav and png).
    Those are then used to create Godot files in order to create a portable T4C client (work in progress).

    So you will find :
        - tools to decode and extract/convert the original game datas (decode sprites packages, decode and convert maps, decode and extract sounds)
        - tools to extract sounds and music as .wav files

# Folder structure

    - src/include : cpp sources files for converters.
    - data : config files for the converter. But also data game files for testing purpose, you can use your own data files if you another version.
    - scripts : python scripts to create godot resrouces.

# Process
## First Step : Reencoding the datas

    A simple application is provided to reencode all the game's datas : "convertisseur" (see "Download Section" to get it).
    You need to convert your data this way : "convertisseur original_path new_path".
    Example : convertisseur "C:\games\T4c\Game Files" "C:\TnC\data\"
    Note : The destination path must be a valid directory (create it manually).

    For your information, the reencoder will :

        - Decrypt the sprites files (Every .vsf file will be decrypted and written as a .dec file)
        - Decrypt the sound file (T4CGameFile.VSB) and rewrite every sound and music as a stand-alone .wav file.
        - Decrypt the maps files (*.map files).
        - Reencode the decrypted maps files (to .rmap files) using the "id_list.txt" index file. This file creates a link between the sprite's ID from the map file to the sprite's name (this file is very incomplete). 

## Second Step : Compiling sources

    Windows : Initially, the programs have been written with Dev-Cpp under windows. Open one of the projects "MAPInterface.dev" (demo application, using the MAPInterface class) or "test_NPCManager.dev" (demo application displaying several NPC).
    The projects should compile without errors.

    Linux : To compile the MAPInterface demo application, type : make -f Makefile_map
    To compile the NPCManager demo application, type : make -f Makefile_npc

# State of development :

| Module | State | TODO |
| Sprites pack extraction | Finished | Every sprite is associated to several offsets. Some of them are incorrect... so there's a "modification file" loaded at startup to update the incorrect sprites. This file is incomplete. |
| Music and sound extraction | Finished | Nothing. |
| Maps extraction | Incomplete | A map is composed of sprites pick up in the sprites packages. The map is defined as a matrix of sprites ID. Unfortunately, I didn't found the link between the "sprite's ID" and the "sprite's name" (this is probably something like hash("sprite_name") = sprite_id...) So I've written an index file (yes, one again..) with those associations. This index is very incomplete ! |
Voir les sprites t4c avec la SDL:

**Répertoire decode:**

[1] source path_SDL.sh

[2] make

[3] ./convert2 Game\ Files/ data/

**Répertoire TnC_dev:**

[1] make -f Makefile_npc

[2] ./test_NPCManager

![ Alt text](SDL_monsters.gif) 

[1] make -f Makefile_map

[2] ./MAPI 1000 2000 2


![ Alt text](SDL_maps.gif) 



(au passage vcXsrv server x excellent pour wsl)
