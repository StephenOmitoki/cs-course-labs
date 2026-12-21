import requests

def fetch(url):
    response = requests.get(url)
    if response.status_code == 200:
       return response.text
    else:
       raise Exception("Failed to retrieve data.")

def parse(data):
    grid = {}
    lines = data.splitlines()
    for line in lines:
        parts = line.split()
        if len(parts) == 3:
          x,y, char = int(parts[0]), int (parts[1]), parts[2]
          grid [(x,y)] = char
    return grid

def print_grid(grid):
    if not grid:
         return
    max_x = max(key[0] for key in grid)
    max_y = max(key[1] for key in grid)

    for y in  range (max_y + 1 ):
        line = []
        for x in range (max_x + 1):
             line.append(grid.get((x,y), ' '))
        print(''.join(line))

def display(url):
   data = fetch(url)
   grid = parse(data)
   print_grid(grid)
   
url = input('Address of the published text file: ')
display(url)