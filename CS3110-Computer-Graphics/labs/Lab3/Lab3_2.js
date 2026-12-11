// Program outline
// Shader sources
// Rotation variables and texture readiness flags
// main()
// initVertexBuffers(gl)
// initTextures(gl)
// loadTexture(gl, texture, u_Sampler, image, texUnit)
// animate(angle)

// Vertex shader: rotate the vertices and pass texture information
var VSHADER_SOURCE =
  'attribute vec4 a_Position;\n' +
  'attribute vec2 a_TexCoord;\n' +
  'attribute float a_whichtex;\n' +
  'uniform mat4 u_ModelMatrix;\n' +
  'varying vec2 v_TexCoord;\n' +
  'varying float v_whichtex;\n' +
  'void main() {\n' +
  '  gl_Position = u_ModelMatrix * a_Position;\n' +
  '  v_TexCoord = a_TexCoord;\n' +
  '  v_whichtex = a_whichtex;\n' +
  '}\n';

// Fragment shader: sample the images and select the required colour
// Texture choices: 0 = sky, 1 = red flower, 2 = orange
var FSHADER_SOURCE =
  '#ifdef GL_ES\n' +
  'precision mediump float;\n' +
  '#endif\n' +
  'uniform sampler2D u_Sampler0;\n' +
  'uniform sampler2D u_Sampler1;\n' +
  'uniform sampler2D u_Sampler2;\n' +
  'varying vec2 v_TexCoord;\n' +
  'varying float v_whichtex;\n' +
  'void main() {\n' +
  '  vec4 color0 = texture2D(u_Sampler0, v_TexCoord);\n' +
  '  vec4 color1 = texture2D(u_Sampler1, v_TexCoord);\n' +
  '  vec4 color2 = texture2D(u_Sampler2, v_TexCoord);\n' +
  '  if (v_whichtex == 0.0) {\n' +
  '    gl_FragColor = color0;\n' +
  '  } else if (v_whichtex == 1.0) {\n' +
  '    gl_FragColor = color1;\n' +
  '  } else {\n' +
  '    gl_FragColor = color2;\n' +
  '  }\n' +
  '}\n';

// Rotation speed in degrees per second
var ANGLE_STEP = 45.0;

// Time of the previous angle update
var g_last = Date.now();

// Rotation starts turned off
var rotating = false;

// Track which textures are ready between image loading callbacks
var g_texUnit0 = false;
var g_texUnit1 = false;
var g_texUnit2 = false;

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

  // Create the textures and start loading the images
  if (!initTextures(gl)) {
    console.log('Failed to initialize the textures');
    return;
  }
}

function initVertexBuffers(gl) {
  // Each vertex contains a position followed by texture coordinates
  // All three triangles use the same texture coordinate pattern
  var verticesTexCoords = new Float32Array([

    // Original large triangle corners
    // A = (0.0, 0.866)     Top
    // B = (-0.75, -0.433)  Bottom left
    // C = (0.75, -0.433)   Bottom right
    // The bottom edge connects B to C

    // Texture coordinates stay within 0 to 1
    // (0.5, 1.0) = Image's top middle
    // (0.0, 0.0) = Image's bottom-left corner
    // (1.0, 0.0) = Image's bottom-right corner

    // X,       Y,        S,    T

    // Top triangle
     0.0,      0.866,    0.5,  1.0, // Original top corner A
    -0.375,    0.2165,   0.0,  0.0, // Midpoint of side AB
     0.375,    0.2165,   1.0,  0.0, // Midpoint of side AC

    // Bottom-left triangle
    -0.375,    0.2165,   0.5,  1.0, // Midpoint of AB becomes the top corner
    -0.75,    -0.433,    0.0,  0.0, // Original bottom-left corner B
     0.0,     -0.433,    1.0,  0.0, // Midpoint of BC becomes the bottom-right corner

    // Bottom-right triangle
     0.375,    0.2165,   0.5,  1.0, // Midpoint of AC becomes the top corner
     0.0,     -0.433,    0.0,  0.0, // Midpoint of BC becomes the bottom-left corner
     0.75,    -0.433,    1.0,  0.0  // Original bottom-right corner C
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
    FSIZE * 4, // 16 bytes between the start of each vertex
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
  // Create a separate texture object for each image
  var texture0 = gl.createTexture();
  var texture1 = gl.createTexture();
  var texture2 = gl.createTexture();

  if (!texture0 || !texture1 || !texture2) {
    console.log('Failed to create the textures');
    return false;
  }

  // Find the three sampler uniforms in the fragment shader
  var u_Sampler0 = gl.getUniformLocation(
    gl.program,
    'u_Sampler0'
  );

  var u_Sampler1 = gl.getUniformLocation(
    gl.program,
    'u_Sampler1'
  );

  var u_Sampler2 = gl.getUniformLocation(
    gl.program,
    'u_Sampler2'
  );

  if (
    u_Sampler0 === null ||
    u_Sampler1 === null ||
    u_Sampler2 === null
  ) {
    console.log('Failed to get the sampler locations');
    return false;
  }

  // Create the image objects
  var image0 = new Image();
  var image1 = new Image();
  var image2 = new Image();

  // Upload the sky image using texture unit 0
  image0.onload = function() {
    loadTexture(gl, texture0, u_Sampler0, image0, 0);
  };

  // Upload the flower image using texture unit 1
  image1.onload = function() {
    loadTexture(gl, texture1, u_Sampler1, image1, 1);
  };

  // Upload the orange image using texture unit 2
  image2.onload = function() {
    loadTexture(gl, texture2, u_Sampler2, image2, 2);
  };

  // images
  image0.src = '../../resources/sky.jpg';
  image1.src = '../../resources/redflower.jpg';
  image2.src = '../../resources/orange.jpg';

  // Setup succeeded
  return true;
}

function loadTexture(gl, texture, u_Sampler, image, texUnit) {
  // Flip the image vertically when uploading it
  gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, 1);

  // Select the texture unit passed by the image loading callback
  if (texUnit === 0) {
    gl.activeTexture(gl.TEXTURE0);
  } else if (texUnit === 1) {
    gl.activeTexture(gl.TEXTURE1);
  } else {
    gl.activeTexture(gl.TEXTURE2);
  }

  // Bind this image's texture to the selected unit
  gl.bindTexture(gl.TEXTURE_2D, texture);

  // Blend nearby texels when the image is displayed smaller
  gl.texParameteri(
    gl.TEXTURE_2D,
    gl.TEXTURE_MIN_FILTER,
    gl.LINEAR
  );

  // Clamp the bound texture horizontally
  gl.texParameteri(
    gl.TEXTURE_2D,
    gl.TEXTURE_WRAP_S,
    gl.CLAMP_TO_EDGE
  );

  // Clamp the bound texture vertically
  gl.texParameteri(
    gl.TEXTURE_2D,
    gl.TEXTURE_WRAP_T,
    gl.CLAMP_TO_EDGE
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

  // Connect this sampler to its texture unit
  gl.uniform1i(u_Sampler, texUnit);

  // Record which texture has been prepared
  if (texUnit === 0) {
    g_texUnit0 = true;
  } else if (texUnit === 1) {
    g_texUnit1 = true;
  } else {
    g_texUnit2 = true;
  }

  // Wait until all three textures are ready before starting to draw
  if (!g_texUnit0 || !g_texUnit1 || !g_texUnit2) {
    return;
  }

  // Find the attribute used to select an image
  var a_whichtex = gl.getAttribLocation(
    gl.program,
    'a_whichtex'
  );

  if (a_whichtex < 0) {
    console.log('Failed to get a_whichtex');
    return;
  }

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

    // Give all vertices in this drawing call the sky selection
    gl.vertexAttrib1f(a_whichtex, 0.0);

    // Draw the top triangle using vertices 0, 1 and 2
    gl.drawArrays(gl.TRIANGLES, 0, 3);

    // Select the red flower for the next drawing call
    gl.vertexAttrib1f(a_whichtex, 1.0);

    // Draw the bottom-left triangle using vertices 3, 4 and 5
    gl.drawArrays(gl.TRIANGLES, 3, 3);

    // Select the orange for the next drawing call
    gl.vertexAttrib1f(a_whichtex, 2.0);

    // Draw the bottom-right triangle using vertices 6, 7 and 8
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