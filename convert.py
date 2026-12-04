from PIL import Image
import os

input_folder = "Photos"
output_folder = "converted"

os.makedirs(output_folder, exist_ok=True)

count = 0

for filename in os.listdir(input_folder):

    if filename.lower().endswith((".ppm", ".pnm", ".pgm", ".pbm")):

        input_path = os.path.join(input_folder, filename)

        img = Image.open(input_path)

        output_name = os.path.splitext(filename)[0] + ".png"
        output_path = os.path.join(output_folder, output_name)

        img.save(output_path)

        print(f"Converted: {filename}")

        count += 1

print(f"\nDone! Converted {count} images.")