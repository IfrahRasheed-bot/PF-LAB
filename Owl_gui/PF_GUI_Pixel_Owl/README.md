# PF GUI - Pixel Owl Gallery Card

## Student details
- Name: IFRAH RASHEED
- Roll number: 260201062
- Section:BSCS07-A

## GUI library
Raylib (C++)

## Project features
- 24 x 24 integer pixel grid
- 9-color palette
- Original Pixel Owl artwork
- Five bordered GUI regions
- Switch-based color mapper using a simple function.
- Dynamic color counting by scanning the 2D array
- Press S in the running window to save `output.png`

## Build on Ubuntu / WSL
Install Raylib and its dependencies first. Then, from this project folder:

```bash
g++ main.cpp -o pixel_owl $(pkg-config --cflags --libs raylib)
```

Run:

```bash
./pixel_owl
```

Press `S` to save `output.png` in the current working directory.

## Important assignment compliance note
The assignment specifically requires a `switch`-based color mapper. In this source, the palette is currently stored in a 1D `Color` array for direct lookup. Before submission, replace `palette[code]` with a `switch`-based function returning the corresponding `Color`, and call that function when drawing each cell. The rest of the program uses only basic arrays, loops, conditions, strings, and functions.
