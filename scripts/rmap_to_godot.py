#! /usr/bin/env python
import os, re
import struct
from pathlib import Path

# === CONFIGURATION ===
RMAP_FILE = "../data/maps/worldmap.rmap"
SPRITES_LIST_FILE = "SPRITES_LIST.txt"
OUTPUT_SCENE = "output/worldmap.tscn"
OUTPUT_RES = "output/tileset.tres"
TILE_SIZE = (32, 16)
TEXTURE_FOLDER = "build/export"
MAP_WIDTH = 64  # ⚠️ change si tu connais la largeur exacte
# =====================

def parse_sprite_list(filename):
    sprite_dict = {}
    with open(filename, "r", encoding="utf-8") as f:
        for line in f:
            # Match pattern: [hash] name
            match = re.search(r'\[([0-9a-fA-F]{8})\]\s+(.+)', line)
            if match:
                hash_str = match.group(1)
                name = match.group(2).strip()
                #hash_bytes = bytes.fromhex(hash_str)
                hash_bytes = int(hash_str, 16)
                sprite_dict[hash_bytes] = name
    return sprite_dict

def read_rmap(filename):
    with open(filename, "rb") as f:
        data = f.read()
    if len(data) % 4 != 0:
        raise ValueError("RMAP size is not divisible by 4")
    #return [data[i:i+4] for i in range(0, len(data), 4)]
    return [int.from_bytes(data[i:i+4], byteorder='little') for i in range(0, len(data), 4)]

def write_tileset_tres(sprite_dict, used_ids, output_path):    
    # Calculate load_steps = 1 (main resource) + 2 per used sprite (one ext_resource and one sub_resource)
    n = len(used_ids)
    load_steps = 1 + 2 * n

    lines = []
    lines.append(f'[gd_resource type="TileSet" load_steps={load_steps} format=3]')
    lines.append("")

    # Write ext_resource blocks for each used texture.
    for id in used_ids:
        ext_id = f"tex_{id}"
        lines.append(f'[ext_resource type="Texture2D" path="res://export/{sprite_dict.get(used_ids[id], f"missing_{used_ids[id]}")}.png" id="{ext_id}"]')
    lines.append("")

    # Write sub_resource blocks for each TileSetAtlasSource referencing the corresponding ext_resource.
    for id  in used_ids:
        sub_id = f"TileSetAtlasSource_{id}"
        ext_id = f"tex_{id}"
        lines.append(f'[sub_resource type="TileSetAtlasSource" id="{sub_id}"]')
        lines.append(f'texture = ExtResource("{ext_id}")')
        # Mimic the default tile mapping (adjust if needed).
        lines.append("0:0/0 = 0")
        lines.append("1:0/0 = 0")
        lines.append("")
    
    # Write the main resource block that references each atlas source.
    lines.append("[resource]")
    for id  in used_ids:
        sub_id = f"TileSetAtlasSource_{id}"
        lines.append(f'sources/{id} = SubResource("{sub_id}")')
    lines.append("")
    
    with open(output_path, 'w', encoding='utf-8') as f:
        f.write("\n".join(lines))
    print(f"✅ Tileset exported to {output_path}")

def write_godot_scene(tile_list, sprite_dict, output_path):
    os.makedirs(os.path.dirname(output_path), exist_ok=True)

    unique_sprites = sorted(set(tile_list))
    sprite_names = {h: sprite_dict.get(h, f"missing_{h}") for h in unique_sprites}
    tile_id_map = {h: idx for idx, h in enumerate(unique_sprites)}

    ids_map = {}

    tileset_section = []
    for h, idx in tile_id_map.items():
        name = sprite_names[h]
        path = f"res://{TEXTURE_FOLDER}/{name}.png"
        tileset_section.append(f'''
[resource]
resource_name = "{name}"
texture = ExtResource( "{path}" )
''')

    with open(output_path, "w") as f:
        f.write(f"""[gd_scene load_steps=3 format=3]
[ext_resource path="res://output/tileset.tres" type="TileSet" id=1]

[node name="TileMap" type="TileMap"]
tile_set = ExtResource( 1 )
cell_size = Vector2i({TILE_SIZE[0]}, {TILE_SIZE[1]})
""")
        for idx, sprite_hash in enumerate(tile_list):
            name = sprite_names[sprite_hash]
            tile_id = tile_id_map[sprite_hash]
            x = idx % MAP_WIDTH
            y = idx // MAP_WIDTH
            f.write(f"set_cell(0, Vector2i({x}, {y}), {tile_id})\n")
            ids_map[tile_id] = sprite_hash

    print(f"✅ Scene exported to {output_path}")
    return ids_map

if __name__ == "__main__":
    sprite_dict = parse_sprite_list(SPRITES_LIST_FILE)
    tile_data = read_rmap(RMAP_FILE)
    used_ids = write_godot_scene(tile_data, sprite_dict, OUTPUT_SCENE)
    write_tileset_tres(sprite_dict, used_ids, OUTPUT_RES)

    with open("output/raw_dict.txt", 'w', encoding='utf-8') as f:
        f.write(str(sprite_dict))
        f.write(str(used_ids))
