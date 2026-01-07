#!/usr/bin/env python3
from PIL import Image
import os
import sys

# Define category mappings based on filename prefixes
CATEGORIES = {
    'ground': ['gnd'],
    'pipes': ['pipe'],
    'bricks': ['brick'],
    'blocks': ['blockq', 'block_debris'],
    'enemies': ['goomba', 'koopa', 'beetle', 'bowser', 'cheep', 'lakito', 'plant', 'spikey', 'squid', 'hammerbro', 'hammer_', 'bulletbill'],
    'items': ['mushroom', 'flower', 'star_', 'coin', '1up'],
    'mario': ['mario'],
    'scenery': ['bush', 'cloud', 'grass', 'tree', 'fence', 'water', 'lava'],
    'castle': ['castle', 'axe', 'bridge', 'fire'],
    'ui': ['font', 'ico', 'active_option', 'super_mario'],
    'misc': []
}

def get_category(filename):
    name = filename.lower()
    for category, prefixes in CATEGORIES.items():
        for prefix in prefixes:
            if name.startswith(prefix):
                return category
    return 'misc'

def convert_bmp_to_png(input_path, output_path):
    img = Image.open(input_path).convert("RGBA")
    pixels = img.load()
    
    for y in range(img.height):
        for x in range(img.width):
            r, g, b, a = pixels[x, y]
            if r == 255 and g == 0 and b == 255:
                pixels[x, y] = (0, 0, 0, 0)
    
    img.save(output_path, "PNG")

def main():
    if len(sys.argv) < 3:
        print("Usage: convert_bmp.py <input_dir> <output_dir>")
        sys.exit(1)
    
    input_dir = sys.argv[1]
    output_dir = sys.argv[2]
    
    # Track PNGs per category
    categories = {}
    
    for root, dirs, files in os.walk(input_dir):
        for filename in files:
            if filename.lower().endswith(".bmp"):
                input_path = os.path.join(root, filename)
                
                rel_path = os.path.relpath(root, input_dir)
                if rel_path == "mario":
                    category = "mario"
                else:
                    category = get_category(filename)
                
                final_output_dir = os.path.join(output_dir, category)
                os.makedirs(final_output_dir, exist_ok=True)
                
                output_filename = os.path.splitext(filename)[0] + ".png"
                output_path = os.path.join(final_output_dir, output_filename)
                
                convert_bmp_to_png(input_path, output_path)
                
                if category not in categories:
                    categories[category] = []
                categories[category].append(output_filename)
                
                print(f"{filename} -> {category}/{output_filename}")
    
    # Generate t3s per category
    for category, pngs in categories.items():
        category_dir = os.path.join(output_dir, category)
        t3s_path = os.path.join(category_dir, f"{category}.t3s")
        pngs.sort()
        
        with open(t3s_path, "w") as f:
            f.write("--atlas -f rgba8888 -z auto\n")
            for png in pngs:
                f.write(png + "\n")
        
        print(f"\nCreated: {t3s_path} ({len(pngs)} sprites)")
    
    # Generate sprite_indices.hpp
    generate_sprite_indices(output_dir, categories)

def generate_sprite_indices(output_dir, categories):
    hpp_path = os.path.join(output_dir, "sprite_indices.hpp")
    
    with open(hpp_path, "w") as f:
        f.write("#pragma once\n\n")
        f.write("// Auto-generated sprite indices\n")
        f.write("// Modify the category structs below as needed\n\n")
        
        for category in sorted(categories.keys()):
            pngs = sorted(categories[category])
            struct_name = category.capitalize()
            
            f.write(f"namespace Spr{struct_name} {{\n")
            
            for i, png in enumerate(pngs):
                # Convert filename to constant name
                name = os.path.splitext(png)[0].upper()
                # Replace invalid characters
                name = name.replace("-", "_").replace(" ", "_")
                # Ensure it doesn't start with a number
                if name[0].isdigit():
                    name = "_" + name
                
                f.write(f"    constexpr int {name} = {i};\n")
            
            f.write(f"    constexpr int COUNT = {len(pngs)};\n")
            f.write("}\n\n")
    
    print(f"\nCreated: {hpp_path}")

if __name__ == "__main__":
    main()