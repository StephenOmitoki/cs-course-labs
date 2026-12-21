# CS3110 · Introduction to Computer Graphics

WebGL in HTML and JavaScript.

```
labs/
  Lab1/       First WebGL drawings (other-versions/ holds two earlier copies)
  Lab2/       Squares and diamonds, a parametric spiral, a Sierpinski triangle
  Lab3/       Texture mapping
  Lab5/       A 3D character on a street, plus the TexturedQuad sample
project/      Gallery project with 12 textures
examples/     Practice pages: HelloCanvas (clears the canvas to a colour), HelloPoint and HelloPoint2
              (a point drawn with a constant and with an attribute variable), DrawRectangle (a 2D
              canvas rectangle), ColoredTriangle, RotatingTranslatedTriangle, Pyramid, SpecularCube
lib/          Textbook helper scripts (cuon-matrix.js, cuon-utils.js, webgl-utils.js, webgl-debug.js)
resources/    Shared textures and 3D models
```

## Running

Pages that load textures need a local web server, since browsers block images opened straight from disk. From this folder run `python3 -m http.server`, then open `http://localhost:8000/project/gallery.html` or any other page.
