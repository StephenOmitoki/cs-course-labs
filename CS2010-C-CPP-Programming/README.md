# CS2010 · C and C++ Programming

```
labs/
  Assignment1/              C and C++ versions of three programs (File1, File2, Program1, Program3)
    other-versions/         Earlier Visual Studio and Ubuntu copies of the same programs
  Lab2/                     Programs 1 to 3, including the coin counter; other-versions/ holds
                            an earlier copy of all three
  Lab3/                     Pointer basics: addresses of variables, pointers to pointers, coins
  Lab5-Functional-Vectors/  map, filter, reduce and zip on nested vectors using templates
  Lab7-Text-Analysis/       Reads data.txt and reports letter, word and line counts, word and
                            letter frequencies, the longest words and histograms (set, map,
                            multimap, tuple, priority_queue)
  Dictionary/               Word-frequency dictionary with horizontal and vertical histograms,
                            sorted alphabetically or by frequency (main.cpp, dictionary.cpp,
                            dictionary.h, sample data.dat); other-versions/ holds version 3
  Knights-Tour/             Knight's Tour on an n x n board using Warnsdorff's heuristic
practice/                   Smaller programs written along the way (listed below)
class-examples/             Instructor examples I forked and ran in class, kept for reference.
                            These are not my own work.
```

## Practice programs

```
practice/
  pointers/             Pointer arithmetic, arrays through pointers, const casts, references,
                        swap, sizeof, a linked-list node, a pointer worksheet
  stl-containers/       vector, set, map, multimap, queue, pair, tuple, iterators, structured
                        bindings, a 3x4 matrix, character and word counters, student grades
  functions-templates/  Function pointers, map and filter with function pointers (map-filter/),
                        templates, vector zip, operator overloading, exceptions, the
                        preprocessor, GCD, a truth table, matrix row sums (matrix-sum/)
  classes-structs/      Constructors, a point class, a pair class, inheritance with a private
                        base class, the this pointer, structs, and a box, letter and package
                        class hierarchy (box-letter-package/)
  programs/             Bubble sort, craps (a dice game split across two files, with a
                        single-file CrapsTest.cpp in craps/other-versions/), temperature
                        conversion, a substitution cipher, an adjacency-matrix graph, string
                        handling, star patterns, loops
  game-of-life/         Conway's Game of Life: a plain vector version, an ncurses version
                        (gol-ncurses.cpp) and one that stores live cells in a std::set
  coordinate.cpp        Coordinate practice
  curse.cpp, mousecurse.cpp   ncurses cursor and mouse demos
  hash.cpp              Password hashing with crypt()
```

## Class examples

`class-examples/` holds the instructor's sample code: 2D arrays, class hierarchies (letter, box,
package), STL map, multiset, set and priority queue samples, a word-frequency `diction` program,
function pointers, a Knight's Tour, pair and tuple, robot paths on a grid, and a pointer exercise.

## Building

Build with `gcc file.c -o prog` or `g++ -std=c++17 main.cpp -o prog`. For folders with several
files, compile them together, for example `g++ -std=c++17 main.cpp dictionary.cpp -o dictionary`.
The ncurses programs need `-lncurses`.
