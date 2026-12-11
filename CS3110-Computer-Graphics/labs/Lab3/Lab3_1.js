// Program outline
// Shader sources
// Rotation variables
// main()
// initVertexBuffers(gl)
// initTextures(gl)
// loadTexture(gl, texture, u_Sampler, image)
// animate(angle)

// Vertex shader: rotate the vertices and pass texture coordinates
var VSHADER_SOURCE =
  'attribute vec4 a_Position;\n' +
  'attribute vec2 a_TexCoord;\n' +
  'uniform mat4 u_ModelMatrix;\n' +
  'varying vec2 v_TexCoord;\n' +
  'void main() {\n' +
  '  gl_Position = u_ModelMatrix * a_Position;\n' +
  '  v_TexCoord = a_TexCoord;\n' +
  '}\n';

// Fragment shader: get the colour from the texture
var FSHADER_SOURCE =
  '#ifdef GL_ES\n' +
  'precision mediump float;\n' +
  '#endif\n' +
  'uniform sampler2D u_Sampler;\n' +
  'varying vec2 v_TexCoord;\n' +
  'void main() {\n' +
  '  gl_FragColor = texture2D(u_Sampler, v_TexCoord);\n' +
  '}\n';

// Rotation speed in degrees per second
var ANGLE_STEP = 45.0;

// Time of the previous angle update
var g_last = Date.now();

// Rotation starts turned off
var rotating = false;

function main() {
  // Get the canvas and WebGL context
  var canvas = document.getElementById('webgl');

  var gl = getWebGLContext(canvas);

  if (!gl) {
    console.log('Failed to get the rendering context for WebGL');
    return;
  }

  // Initialize the vertex and fragment shaders
  if (!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
    console.log('Failed to initialize shaders');
    return;
  }

  // Set up the vertex data and check for failure
  var n = initVertexBuffers(gl);

  if (n < 0) {
    console.log('Failed to set the vertex information');
    return;
  }

  // White background
  gl.clearColor(1.0, 1.0, 1.0, 1.0);

  // Create the texture and start loading the image
  if (!initTextures(gl)) {
    console.log('Failed to initialize the texture');
    return;
  }
}

function initVertexBuffers(gl) {
  // Each vertex contains a position followed by texture coordinates
  // Texture coordinates outside 0 to 1 show the wrapping effects
  
  
  // X and Y give the position of each vertex on the canvas.
// The canvas centre is (0, 0).
// Negative X is left; positive X is right.
// Negative Y is down; positive Y is up.

// The original large triangle has these three corners:
// A = (0.0, 0.866)     Top
// B = (-0.75, -0.433)  Bottom left
// C = (0.75, -0.433)   Bottom right
// These positions form an approximately equilateral triangle.

// Find each side's midpoint by averaging its endpoint coordinates:
// AB: X = (0.0 + -0.75) / 2 = -0.375
//     Y = (0.866 + -0.433) / 2 = 0.2165
// AC: X = (0.0 + 0.75) / 2 = 0.375
//     Y = (0.866 + -0.433) / 2 = 0.2165
// BC: X = (-0.75 + 0.75) / 2 = 0.0
//     Y = (-0.433 + -0.433) / 2 = -0.433

// Connect each original corner to its two neighbouring midpoints.
// This makes three smaller triangles and leaves the middle empty.

// S and T are texture coordinates, separate from the X and Y positions.
// S moves horizontally across the image; T moves vertically.
// The image normally occupies S and T coordinates from 0 to 1.
// Each triangle uses the same three texture coordinates:
// Top vertex:          (0.5, 1.5)
// Bottom-left vertex:  (-0.5, -0.5)
// Bottom-right vertex: (1.5, -0.5)
// S = 0.5 is halfway across the image.
// -0.5 extends half an image below or left of the normal range.
// 1.5 extends half an image above or right of the normal range.
// Going outside 0 to 1 makes clamp, repeat and mirror visibly different.

//var verticesTexCoords = new Float32Array([
  // X,       Y,        S,     T

  // Top triangle: A, midpoint AB, midpoint AC

  // Original top corner; texture coordinate is centred above the image
  // 0.0,      0.866,    0.5,   1.5,

  // Left-side midpoint; texture coordinate is below and left of the image
 // -0.375,    0.2165,  -0.5,  -0.5,

  // Right-side midpoint; texture coordinate is below and right of the image
  // 0.375,    0.2165,   1.5,  -0.5,


  // Bottom-left triangle: midpoint AB, B, midpoint BC

  // Left-side midpoint becomes the top of this smaller triangle
 // -0.375,    0.2165,   0.5,   1.5,

  // Original bottom-left corner
 // -0.75,    -0.433,   -0.5,  -0.5,

  // Bottom-side midpoint becomes this triangle's bottom-right corner
  // 0.0,     -0.433,    1.5,  -0.5,


  // Bottom-right triangle: midpoint AC, midpoint BC, C

  // Right-side midpoint becomes the top of this smaller triangle
 //  0.375,    0.2165,   0.5,   1.5,

  // Bottom-side midpoint becomes this triangle's bottom-left corner
  // 0.0,     -0.433,   -0.5,  -0.5,

  // Original bottom-right corner
  // 0.75,    -0.433,    1.5,  -0.5,
//]);
  
  var verticesTexCoords = new Float32Array([

    // Original large triangle corners
    // A = (0.0, 0.866)     Top
    // B = (-0.75, -0.433)  Bottom left
    // C = (0.75, -0.433)   Bottom right
    // The bottom edge connects B to C

    // X,       Y,        S,     T

    // Top triangle
     0.0,      0.866,    0.5,   1.5, // Original top corner A
    -0.375,    0.2165,  -0.5,  -0.5, // Midpoint of side AB
     0.375,    0.2165,   1.5,  -0.5, // Midpoint of side AC

    // Bottom-left triangle
    -0.375,    0.2165,   0.5,   1.5, // Midpoint of AB becomes the top corner
    -0.75,    -0.433,   -0.5,  -0.5, // Original bottom-left corner B
     0.0,     -0.433,    1.5,  -0.5, // Midpoint of BC becomes the bottom-right corner

    // Bottom-right triangle
     0.375,    0.2165,   0.5,   1.5, // Midpoint of AC becomes the top corner
     0.0,     -0.433,   -0.5,  -0.5, // Midpoint of BC becomes the bottom-left corner
     0.75,    -0.433,    1.5,  -0.5  // Original bottom-right corner C
  ]);
  
  
  
  // Three triangles with three vertices each
  var n = 9;

  // One buffer holds both positions and texture coordinates
  var vertexTexCoordBuffer = gl.createBuffer();

  if (!vertexTexCoordBuffer) {
    console.log('Failed to create the buffer');
    return -1;
  }

  // Select the buffer
  gl.bindBuffer(gl.ARRAY_BUFFER, vertexTexCoordBuffer);

  // Copy the vertex data into the buffer
  // The stored data stays the same during rotation
  gl.bufferData(
    gl.ARRAY_BUFFER,
    verticesTexCoords,
    gl.STATIC_DRAW
  );

  // Each Float32Array element uses 4 bytes
  var FSIZE = verticesTexCoords.BYTES_PER_ELEMENT;

  // Find the position attribute in the vertex shader
  var a_Position = gl.getAttribLocation(
    gl.program,
    'a_Position'
  );

  if (a_Position < 0) {
    console.log('Failed to get a_Position');
    return -1;
  }

  // Read X and Y from each group of four numbers
  gl.vertexAttribPointer(
    a_Position,
    2,
    gl.FLOAT,
    false,
    FSIZE * 4, // 16 bytes between the start of each vertex , Each vertex contains four numbers: X, Y, S and T
    0          // Start at X
  );

  // Allow a_Position to read from the buffer
  gl.enableVertexAttribArray(a_Position);

  // Find the texture coordinate attribute in the vertex shader
  var a_TexCoord = gl.getAttribLocation(
    gl.program,
    'a_TexCoord'
  );

  if (a_TexCoord < 0) {
    console.log('Failed to get a_TexCoord');
    return -1;
  }

  // Read S and T, skipping the position values
  gl.vertexAttribPointer(
    a_TexCoord,
    2,
    gl.FLOAT,
    false,
    FSIZE * 4, // 16 bytes between the start of each vertex
    FSIZE * 2  // Skip X and Y to start at S
  );

  // Allow a_TexCoord to read from the buffer
  gl.enableVertexAttribArray(a_TexCoord);

  // Return the vertex count after successful setup
  return n;
}

function initTextures(gl) {
  // Create a texture object for the image data
  var texture = gl.createTexture();

  if (!texture) {
    console.log('Failed to create the texture');
    return false;
  }

  // Find the sampler uniform in the fragment shader
  var u_Sampler = gl.getUniformLocation(
    gl.program,
    'u_Sampler'
  );

  if (u_Sampler === null) {
    console.log('Failed to get u_Sampler');
    return false;
  }

  var image = new Image();

  // Upload the image only after it finishes loading
  image.onload = function() {
    loadTexture(gl, texture, u_Sampler, image);
  };

  // image
  image.src = '../../resources/7herbs.jpg';

  // Setup succeeded
  return true;
}

function loadTexture(gl, texture, u_Sampler, image) {
  // Flip the image vertically when uploading it
  gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, 1);

  // Select texture unit 0 and bind the texture to it
  gl.activeTexture(gl.TEXTURE0);

  gl.bindTexture(gl.TEXTURE_2D, texture);

  // Blend nearby texels when the image is displayed smaller
  // All three triangles use this filtering setting
  gl.texParameteri(
    gl.TEXTURE_2D,
    gl.TEXTURE_MIN_FILTER,
    gl.LINEAR
  );

  // Upload the image into the bound texture
  gl.texImage2D(
    gl.TEXTURE_2D,
    0,
    gl.RGB,
    gl.RGB,
    gl.UNSIGNED_BYTE,
    image
  );

  // Tell the sampler to use texture unit 0
  gl.uniform1i(u_Sampler, 0);

  // Find the matrix uniform used to rotate the vertices
  var u_ModelMatrix = gl.getUniformLocation(
    gl.program,
    'u_ModelMatrix'
  );

  if (u_ModelMatrix === null) {
    console.log('Failed to get u_ModelMatrix');
    return;
  }

  var currentAngle = 0.0;
  var modelMatrix = new Matrix4();

  // Do not count image loading time as animation time
  g_last = Date.now();

  // Press R to start or stop rotation
  document.onkeydown = function(ev) {
    if (ev.keyCode === 82) {
      rotating = !rotating;
    }
  };

  var tick = function() {
    // Update the angle and create an X-axis rotation matrix
    currentAngle = animate(currentAngle);

    modelMatrix.setRotate(currentAngle, 1, 0, 0);

    // Send the matrix to the vertex shader
    gl.uniformMatrix4fv(
      u_ModelMatrix,
      false,
      modelMatrix.elements
    );

    // Clear the previous frame
    gl.clear(gl.COLOR_BUFFER_BIT);

    // Top triangle: clamp horizontally and vertically
    // Coordinates outside 0 to 1 use the nearest edge colour
    gl.texParameteri(
      gl.TEXTURE_2D,
      gl.TEXTURE_WRAP_S,
      gl.CLAMP_TO_EDGE
    );

    gl.texParameteri(
      gl.TEXTURE_2D,
      gl.TEXTURE_WRAP_T,
      gl.CLAMP_TO_EDGE
    );

    // Draw vertices 0, 1 and 2
    gl.drawArrays(gl.TRIANGLES, 0, 3);

    // Bottom-left triangle: repeat horizontally and vertically
    gl.texParameteri(
      gl.TEXTURE_2D,
      gl.TEXTURE_WRAP_S,
      gl.REPEAT
    );

    gl.texParameteri(
      gl.TEXTURE_2D,
      gl.TEXTURE_WRAP_T,
      gl.REPEAT
    );

    // Draw vertices 3, 4 and 5
    gl.drawArrays(gl.TRIANGLES, 3, 3);

    // Bottom-right triangle: alternate the direction of repetitions
    gl.texParameteri(
      gl.TEXTURE_2D,
      gl.TEXTURE_WRAP_S,
      gl.MIRRORED_REPEAT
    );

    gl.texParameteri(
      gl.TEXTURE_2D,
      gl.TEXTURE_WRAP_T,
      gl.MIRRORED_REPEAT
    );

    // Draw vertices 6, 7 and 8
    gl.drawArrays(gl.TRIANGLES, 6, 3);

    // Request the next animation frame
    requestAnimationFrame(tick);
  };

  // Start drawing
  tick();
}

function animate(angle) {
  // Find the time passed since the previous update
  var now = Date.now();
  var elapsed = now - g_last;

  // Update the time even when rotation is stopped
  g_last = now;

  if (rotating) {
    // New angle = previous angle + rotation during the elapsed time
    // Divide by 1000 to convert milliseconds to seconds
    angle = angle + ANGLE_STEP * elapsed / 1000.0;
  }

  // Keep the angle within one full revolution
  return angle % 360;
}