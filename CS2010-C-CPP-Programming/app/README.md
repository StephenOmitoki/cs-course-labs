# CS2010 C and C++ Programming app

A Streamlit app that compiles my C++ programs from this course with g++ and runs them with
input you choose. The C++ files are used unchanged from `labs/` and `practice/`; the app only
sends input to each program and shows what it prints.

## Tabs

- Knight's Tour: `labs/Knights-Tour/main.cpp` and `knights_tour.cpp`. Choose the board size and
  starting square; the board is drawn with the move numbers and the knight's path.
- Word Dictionary: `labs/Dictionary/main.cpp`, `dictionary.cpp` (with `dictionary.h`). Paste text;
  shows word counts, horizontal and vertical histograms and the sorted lists.
- Text Analysis: `labs/Lab7-Text-Analysis/main.cpp`. Your text is saved as `data.txt` and analysed
  (letters, words, lines, letter and word frequencies, histogram).
- Game of Life: `practice/game-of-life/main.cpp` and `gameoflife.cpp`. Pick a pattern or enter
  live cells; step through the generations.
- Functional Vectors: `labs/Lab5-Functional-Vectors/main.cpp`. Map, filter, reduce, zip and
  generate written as templates.
- Coin Change: `labs/Lab3/Lab3_1.cpp` and `labs/Lab3/coins.cpp`. Change from a dollar in
  quarters, dimes, nickels and pennies.
- Adjacency Matrix: `practice/programs/adjacency-matrix.cpp`. Enter edges of a 3-vertex directed
  graph; shows the matrix and the graph.

Only the open tab runs. A link can open one program directly with `?program=` and one of
`knights-tour`, `dictionary`, `text-analysis`, `game-of-life`, `vectors`, `coins` or
`adjacency-matrix`, for example `https://cpp-programs.streamlit.app/?program=game-of-life`.

## Run locally

Needs Python 3 and g++.

```
cd CS2010-C-CPP-Programming/app
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
streamlit run app.py
```

`packages.txt` installs g++ when the app is deployed on Streamlit Community Cloud.
