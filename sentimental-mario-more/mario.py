while True:
    try:
        height = int(input("Height: "))
        if height < 1:
            print("please enter a positive integer")
        elif height > 8:
            print("please enter a positive integer less than 9")
        else:
            break
    except ValueError:
        print("Invalid input, please enter a positive integer")

for i in range(height):
    space = " " * (height - i - 1)
    wall = "#" * (i + 1)
    print(space + wall + "  " + wall)
