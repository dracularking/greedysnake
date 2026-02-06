from PIL import Image, ImageDraw

def create_snake_icon():
    size = 256
    img = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    
    for y in range(size):
        green_val = int(20 + (y / size) * 40)
        draw.line([(0, y), (size, y)], fill=(0, green_val, 0, 255))
    
    segment_size = 35
    margin = 40
    
    head_x, head_y = margin + 120, margin + 40
    draw.rounded_rectangle([head_x, head_y, head_x + segment_size, head_y + segment_size], 
                          radius=10, fill=(0, 200, 0, 255), outline=(0, 150, 0, 255), width=3)
    
    draw.ellipse([head_x + 20, head_y + 8, head_x + 28, head_y + 16], fill=(255, 255, 255, 255))
    draw.ellipse([head_x + 22, head_y + 10, head_x + 26, head_y + 14], fill=(0, 0, 0, 255))
    
    body_positions = [
        (margin + 85, margin + 40),
        (margin + 50, margin + 40),
        (margin + 50, margin + 75),
        (margin + 50, margin + 110),
        (margin + 85, margin + 110),
    ]
    
    for x, y in body_positions:
        draw.rounded_rectangle([x, y, x + segment_size, y + segment_size], 
                              radius=8, fill=(0, 255, 0, 255), outline=(0, 200, 0, 255), width=2)
    
    food_x, food_y = margin + 140, margin + 130
    draw.ellipse([food_x, food_y, food_x + 30, food_y + 30], fill=(255, 0, 0, 255), outline=(200, 0, 0, 255), width=2)
    draw.line([(food_x + 15, food_y), (food_x + 15, food_y - 8)], fill=(139, 69, 19, 255), width=3)
    draw.ellipse([food_x + 15, food_y - 12, food_x + 25, food_y - 4], fill=(0, 150, 0, 255))
    
    sizes = [16, 32, 48, 64, 128, 256]
    images = []
    
    for s in sizes:
        resized = img.resize((s, s), Image.Resampling.LANCZOS)
        images.append(resized)
    
    images[0].save('snake.ico', format='ICO', sizes=[(s, s) for s in sizes], 
                   append_images=images[1:])
    
    print("Icon created: snake.ico")
    return True

if __name__ == "__main__":
    create_snake_icon()