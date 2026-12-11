// ColoredPyramid.js
// Based on the ColoredCube.js structure from the WebGL Programming Guide.

// Vertex shader program
var VSHADER_SOURCE =
'attribute vec4 a_Position;\n' +
'attribute vec4 a_Color;\n' +
'uniform mat4 u_MvpMatrix;\n' +
'attribute vec2 a_TexCoord;\n' +
'attribute float a_whichtex;\n' +
'uniform mat4 u_ModelMatrix;\n' +
'varying vec2 v_TexCoord;\n' +
'varying float v_whichtex;\n' +
'varying vec4 v_Color;\n' +
'void main() {\n' +
'  gl_Position = u_MvpMatrix * a_Position;\n' +
'  v_TexCoord = a_TexCoord;\n' +
'  v_whichtex = a_whichtex;\n' +
'  v_Color = a_Color;\n' +
'}\n';

// Fragment shader program
var FSHADER_SOURCE =
'#ifdef GL_ES\n' +
'precision mediump float;\n' +
'#endif\n' +
'varying vec4 v_Color;\n' +
'uniform sampler2D u_Sampler0;\n' +
'uniform sampler2D u_Sampler1;\n' +
'uniform sampler2D u_Sampler2;\n' +
'uniform sampler2D u_Sampler3;\n' +


'varying vec2 v_TexCoord;\n' +
'varying float v_whichtex;\n' +
'void main() {\n' +
//'  gl_FragColor = v_Color;\n' +
'  vec4 color0 = texture2D(u_Sampler0, v_TexCoord);\n' +
'  vec4 color1 = texture2D(u_Sampler1, v_TexCoord);\n' +
'  vec4 color2 = texture2D(u_Sampler2, v_TexCoord);\n' +
'  vec4 color3 = texture2D(u_Sampler3, v_TexCoord);\n' +

'  if (v_whichtex == 0.0) {\n' +
'    gl_FragColor = color0;\n' +
'  } else if (v_whichtex == 1.0) {\n' +
'    gl_FragColor = color1;\n' +
'  } else if (v_whichtex == 2.0) {\n' +
'    gl_FragColor = color2;\n' +
'  } else {\n' +
'    gl_FragColor = color3;\n' +
'  }\n' +
'}\n';


var g_texUnit0 = false;
var g_texUnit1 = false;
var g_texUnit2 = false;
var g_texUnit3 = false;

var currentAngle = 0.0;

var ANGLE_STEP = 45.0;

// Time of the previous angle update
var g_last = Date.now();

// Rotation starts turned on
var rotating = true;  //rotates continously partb



function main() {
  // Retrieve <canvas> element
  var canvas = document.getElementById('webgl');

  // Get the rendering context for WebGL
  var gl = getWebGLContext(canvas);
  if (!gl) {
    console.log('Failed to get the rendering context for WebGL');
    return;
  }

  // Initialize shaders
  if (!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
    console.log('Failed to intialize shaders.');
    return;
  }

  // Set the vertex information for the pyramid
  var n = initVertexBuffers(gl);
  if (n < 0) {
    console.log('Failed to set the vertex information');
    return;
  }

  if (!initTextures(gl)) {
    console.log('Failed to initialize the textures');
    return;
  }

  // Set background color and enable depth test
  gl.clearColor(0.0, 0.0, 0.0, 1.0);
  gl.enable(gl.DEPTH_TEST);

  // Get the storage location of u_MvpMatrix
  var u_MvpMatrix = gl.getUniformLocation(gl.program, 'u_MvpMatrix');
  if (!u_MvpMatrix) {
    console.log('Failed to get the storage location of u_MvpMatrix');
    return;
  }

  // Create Matrix4 object (assuming cuon-matrix.js is loaded)
  var mvpMatrix = new Matrix4();

  // --- Setup Model-View-Projection Matrix ---

  // 1. Projection Matrix: Perspective view
  mvpMatrix.setPerspective(30, canvas.width / canvas.height, 1, 100);

  // 2. View Matrix: Position the camera (Eye, At, Up)
  // Camera placed at (3, 3, 7) looking at the origin (0, 0, 0).
  mvpMatrix.lookAt(3, 3, 7, 0, 0, 0, 0, 1, 0);

  // 3. Model Matrix: Rotate the pyramid slightly for better visibility
  mvpMatrix.rotate((currentAngle), 0, 1, 0); // Rotate 45 degrees around the Y-axis // for part b

  // Pass the MVP matrix to the uniform variable
  gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);

  // Clear color and depth buffers
  gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

  // Draw the pyramid using indices (n is the number of indices)
  console.log(n);
  gl.drawElements(gl.TRIANGLES, 18, gl.UNSIGNED_BYTE, 0);
  // gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);
}

function initVertexBuffers(gl) {
  // Vertices for a 4-sided pyramid with a square base (5 unique points)
  var vertices = new Float32Array([
    // Coordinates (x, y, z)
    // 0: Apex
    0.0,  1.0,  0.0,
    // 1-4: Base corners (on y=-0.5 plane)
    0.5, -0.5,  0.5,   // 1: Front-Right
    -0.5, -0.5,  0.5,   // 2: Front-Left
    -0.5, -0.5, -0.5,   // 3: Back-Left
    0.5, -0.5, -0.5    // 4: Back-Right
  ]);



  // Colors (one color per vertex)
  var colors = new Float32Array([
    1.0, 1.0, 1.0,  // v0 White (Apex)
  1.0, 0.0, 0.0,  // v1 Red
  0.0, 1.0, 0.0,  // v2 Green
  0.0, 0.0, 1.0,  // v3 Blue
  1.0, 1.0, 0.0   // v4 Yellow
  ]);

  var texCoords = new Float32Array([
    0.0, 1.0,
    0.0, 0.0,
    1.0, 1.0,
    1.0, 0.0,
  ]);

  var whichtex = new Float32Array([
    0,0,0,0,
    1,1,1,1,
    2,2,2,2,
    3,3,3,3
  ]);






  // Indices to draw 6 triangles (4 sides + 2 base triangles)
  var indices = new Uint8Array([
    // Sides
    0, 1, 2,   // Front (v0, v1, v2)
  0, 2, 3,   // Left (v0, v2, v3)
  0, 3, 4,   // Back (v0, v3, v4)
  0, 4, 1,   // Right (v0, v4, v1)

  // Base (Two triangles forming the square base)
  1, 3, 2,   // Base Triangle 1 (v1, v3, v2)
  1, 4, 3    // Base Triangle 2 (v1, v4, v3)
  ]);



  // Create a buffer object for indices
  var indexBuffer = gl.createBuffer();
  if (!indexBuffer)
    return -1;

  // Write the vertex coordinates and color to the buffer object (using initArrayBuffer helper)
  if (!initArrayBuffer(gl, vertices, 3, gl.FLOAT, 'a_Position')) return -1;
  if (!initArrayBuffer(gl, colors, 3, gl.FLOAT, 'a_Color')) return -1;
  if (!initArrayBuffer(gl, texCoords, 2, gl.FLOAT, 'a_TexCoord')) return -1;
  if (!initArrayBuffer(gl, whichtex, 1, gl.FLOAT, 'a_whichtex')) return -1;

  // Write the indices to the buffer object
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, indexBuffer);
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, indices, gl.STATIC_DRAW);

  return indices.length;
}

// Helper function to create, bind, and set attribute pointers for an array buffer
// (Assumed to be part of the original project structure, if not, copy from the book)
function initArrayBuffer(gl, data, num, type, attribute) {
  var buffer = gl.createBuffer();   // Create a buffer object
  if (!buffer) {
    console.log('Failed to create the buffer object');
    return false;
  }
  // Write date into the buffer object
  gl.bindBuffer(gl.ARRAY_BUFFER, buffer);
  gl.bufferData(gl.ARRAY_BUFFER, data, gl.STATIC_DRAW);

  // Assign the buffer object to the attribute variable
  var a_Attribute = gl.getAttribLocation(gl.program, attribute);
  if (a_Attribute < 0) {
    console.log('Failed to get the storage location of ' + attribute);
    return false;
  }
  gl.vertexAttribPointer(a_Attribute, num, type, false, 0, 0);
  // Enable the assignment of the buffer object to the attribute variable
  gl.enableVertexAttribArray(a_Attribute);

  return true;
}

function initTextures(gl) {
  // Create a separate texture object for each image
  var texture0 = gl.createTexture();
  var texture1 = gl.createTexture();
  var texture2 = gl.createTexture();
  var texture3 = gl.createTexture();



  if (!texture0 || !texture1 || !texture2 ||
    !texture3 ) {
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

    var u_Sampler3 = gl.getUniformLocation(
      gl.program,
      'u_Sampler3'
    );


    if (
      u_Sampler0 === null ||
      u_Sampler1 === null ||
      u_Sampler2 === null ||
      u_Sampler3 === null ) {
      console.log('Failed to get the sampler locations');
    return false;
      }

      // Create the image objects
      var image0 = new Image();
      var image1 = new Image();
      var image2 = new Image();
      var image3 = new Image();



      image0.onload = function() {
        loadTexture(gl, texture0, u_Sampler0, image0, 0);
      };


      image1.onload = function() {
        loadTexture(gl, texture1, u_Sampler1, image1, 1);
      };


      image2.onload = function() {
        loadTexture(gl, texture2, u_Sampler2, image2, 2);
      };


      image3.onload = function() {
        loadTexture(gl, texture3, u_Sampler3, image3, 3);
      };




      // images
      image0.src = 'sky.jpg';
      image1.src = 'redflower.jpg';
      image2.src = 'orange.jpg';
      image3.src = 'blueflower.jpg';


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
  }  else if (texUnit === 2) {
    gl.activeTexture(gl.TEXTURE2);
  }   else {
    gl.activeTexture(gl.TEXTURE3);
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
  }  else if (texUnit === 2) {
    g_texUnit2 = true;
  }


  else {
    g_texUnit3 = true;
  }
}


//b animation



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
