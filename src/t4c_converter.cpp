#include <stdio.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "vsfinterface.h"
#include "convertisseur.h"

bool directoryExists(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0 && (info.st_mode & S_IFDIR);
}

std::string grab_name(std::string full_line) {    
    size_t first_space = full_line.find(' ');
    if (first_space == std::string::npos) {
        std::cout << "Less than two spaces found.\n";
        return NULL;
    }

    size_t second_space = full_line.find(' ', first_space + 1);
    if (second_space == std::string::npos) {
        std::cout << "Less than two spaces found.\n";
        return NULL;
    }

    // Extract substring after second space
    std::string sub_str = full_line.substr(second_space + 1);
    sub_str.pop_back(); // remove '\n'
    return sub_str;
}

int main(int argc, char** argv) {
    if(argc < 3) {
        printf("Usage: %s [DATA_FOLDER] [OUTPUT_FOLDER]\n", argv[0]);
        return 1;
    }

    char sprites_dest_dir[255];
    sprintf(sprites_dest_dir, "%s/sprites", argv[2]);

    char t4c_game_files[255];
    sprintf(t4c_game_files, "%s/Game Files/", argv[1]);

    /*if (!extraction_sprites(t4c_game_files, sprites_dest_dir)) {
        printf("Echec lors de l'extraction des sprites !\n");
        return 1;
    }

    if (!extraction_sons(t4c_game_files, argv[2])) {
        printf("Echec lors de l'extraction des sons !\n");
        return 1;
    }

    if (!extraction_maps(t4c_game_files, argv[2])) {
        printf("Echec lors de l'extraction des maps !\n");
        return 1;
    }*/

    VSFInterface vsf = VSFInterface(sprites_dest_dir, argv[1]);

    char sprites_data_file[255];
    sprintf(sprites_data_file, "%s/SPRITES_LIST.txt", argv[1]);

    printf("Extracting sprites from %s using file: %s\n", sprites_dest_dir, sprites_data_file);

    std::ifstream file(sprites_data_file); // Open the file
    if (!file.is_open()) {
        std::cerr << "Failed to open file." << std::endl;
        return 1;
    }


    char png_output_dir[255];
    sprintf(png_output_dir, "%s/png/", argv[2]);

    if (!directoryExists(png_output_dir) && mkdir(png_output_dir, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH) == -1) {
        printf("Unable to create png export dir: %s\n", png_output_dir);
    }

    std::string line;
    unsigned int fault_counter = 0;
    unsigned int success_counter = 0;
    while (std::getline(file, line)) { // Read each line
        bool result = vsf.save_png((char*)(grab_name(line).c_str()), png_output_dir);

        if(!result) {
            fault_counter++;
        } else {
            success_counter++;
        }
    }

    printf("Exported %u/%u (%u) sprites.\n", success_counter, (success_counter + fault_counter), fault_counter);

    file.close(); // Close the file when done

    return 0;
}