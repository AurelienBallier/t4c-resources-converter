#! /usr/bin/env python

import os

def extract_sprite_name(line):
    """Extracts the sprite name from the given line."""
    parts = line.split('] ')
    if len(parts) > 1:
        return parts[1].strip()
    return None


def find_closest_match(sprite_name, palette_names):
    """Finds the closest match in the palette names based on longest common prefix (at least 5 characters)."""
    best_match = None
    max_prefix_length = 0

    for palette in palette_names:
        common_prefix_length = 0
        for i in range(min(len(sprite_name), len(palette))):
            if sprite_name[i] == palette[i]:
                common_prefix_length += 1
            else:
                break

        if common_prefix_length >= 5 and common_prefix_length > max_prefix_length:
            max_prefix_length = common_prefix_length
            best_match = palette

    return best_match if best_match else "Bright1"

def process_files(input_file, palette_file, output_file):
    """Processes the input file and finds the closest match from the palette file."""
    if not os.path.exists(input_file) or not os.path.exists(palette_file):
        print("One or more input files do not exist.")
        return

    with open(palette_file, 'r', encoding='utf-8') as pf:
        palette_names = [line.strip() for line in pf if line.strip()]

    with open(input_file, 'r', encoding='utf-8') as infile, open(output_file, 'w', encoding='utf-8') as outfile:
        for line in infile:
            sprite_name = extract_sprite_name(line)
            if sprite_name:
                closest_match = find_closest_match(sprite_name, palette_names)
                outfile.write(f"{sprite_name} {closest_match}\n")

    print(f"Processing completed. Output saved to {output_file}")

# Example usage
process_files('SPRITES_LIST.txt', 'PALETTES_LIST.txt', 'output.txt')
