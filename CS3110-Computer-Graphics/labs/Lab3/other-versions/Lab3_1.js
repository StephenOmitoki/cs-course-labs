// Program outline
// Shader sources
// Rotation variables
// main()
// initVertexBuffers(gl)
// initTextures(gl)
// loadTexture(gl, texture, u_Sampler, image)
// animate(angle)

var VSHADER_SOURCE =
  'attribute vec4 a_Position;\n' +
  'attribute vec2 a_TexCoord;\n' +
  'uniform mat4 u_ModelMatrix;\n' +
  'varying vec2 v_TexCoord;\n' +
  'void main() {\n' +
  '  gl_Position = u_ModelMatrix * a_Position;\n' +
  '  v_TexCoord = a_TexCoord;\n' +
  '}\n';

var FSHADER_SOURCE =
  '#ifdef GL_ES\n' +
  'precision mediump float;\n' +
  '#endif\n' +
  'uniform sampler2D u_Sampler;\n' +
  'varying vec2 v_TexCoord;\n' +
  'void main() {\n' +
  '  gl_FragColor = texture2D(u_Sampler, v_TexCoord);\n' +
  '}\n';

var ANGLE_STEP = 45.0;
var g_last = Date.now();
var rotating = false;

function main() {
  var canvas = document.getElementById('webgl');

  var gl = getWebGLContext(canvas);

  if (!gl) {
    console.log('Failed to get the rendering context for WebGL');
    return;
  }

  if (!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
    console.log('Failed to initialize shaders');
    return;
  }

  var n = initVertexBuffers(gl);

  if (n < 0) {
    console.log('Failed to set the vertex information');
    return;
  }

  gl.clearColor(1.0, 1.0, 1.0, 1.0);

  if (!initTextures(gl)) {
    console.log('Failed to initialize the texture');
    return;
  }
}

function initVertexBuffers(gl) {
  var verticesTexCoords = new Float32Array([
    // X,       Y,        S,     T

    // Top triangle
     0.0,      0.866,    0.5,   1.5,
    -0.375,    0.2165,  -0.5,  -0.5,
     0.375,    0.2165,   1.5,  -0.5,

    // Bottom-left triangle
    -0.375,    0.2165,   0.5,   1.5,
    -0.75,    -0.433,   -0.5,  -0.5,
     0.0,     -0.433,    1.5,  -0.5,

    // Bottom-right triangle
     0.375,    0.2165,   0.5,   1.5,
     0.0,     -0.433,   -0.5,  -0.5,
     0.75,    -0.433,    1.5,  -0.5
  ]);

  var n = 9;

  var vertexTexCoordBuffer = gl.createBuffer();

  if (!vertexTexCoordBuffer) {
    console.log('Failed to create the buffer');
    return -1;
  }

  gl.bindBuffer(gl.ARRAY_BUFFER, vertexTexCoordBuffer);

  gl.bufferData(
    gl.ARRAY_BUFFER,
    verticesTexCoords,
    gl.STATIC_DRAW
  );

  var FSIZE = verticesTexCoords.BYTES_PER_ELEMENT;

  var a_Position = gl.getAttribLocation(
    gl.program,
    'a_Position'
  );

  if (a_Position < 0) {
    console.log('Failed to get a_Position');
    return -1;
  }

  gl.vertexAttribPointer(
    a_Position,
    2,
    gl.FLOAT,
    false,
    FSIZE * 4,
    0
  );

  gl.enableVertexAttribArray(a_Position);

  var a_TexCoord = gl.getAttribLocation(
    gl.program,
    'a_TexCoord'
  );

  if (a_TexCoord < 0) {
    console.log('Failed to get a_TexCoord');
    return -1;
  }

  gl.vertexAttribPointer(
    a_TexCoord,
    2,
    gl.FLOAT,
    false,
    FSIZE * 4,
    FSIZE * 2
  );

  gl.enableVertexAttribArray(a_TexCoord);

  return n;
}

function initTextures(gl) {
  var texture = gl.createTexture();

  if (!texture) {
    console.log('Failed to create the texture');
    return false;
  }

  var u_Sampler = gl.getUniformLocation(
    gl.program,
    'u_Sampler'
  );

  if (u_Sampler === null) {
    console.log('Failed to get u_Sampler');
    return false;
  }

  var image = new Image();

  image.onload = function() {
    loadTexture(gl, texture, u_Sampler, image);
  };

  image.src = '7herbs.jpg';

  return true;
}

function loadTexture(gl, texture, u_Sampler, image) {
  gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, 1);

  gl.activeTexture(gl.TEXTURE0);

  gl.bindTexture(gl.TEXTURE_2D, texture);

  gl.texParameteri(
    gl.TEXTURE_2D,
    gl.TEXTURE_MIN_FILTER,
    gl.LINEAR
  );

  gl.texImage2D(
    gl.TEXTURE_2D,
    0,
    gl.RGB,
    gl.RGB,
    gl.UNSIGNED_BYTE,
    image
  );

  gl.uniform1i(u_Sampler, 0);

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

  g_last = Date.now();

  document.onkeydown = function(ev) {
    if (ev.keyCode === 82) {
      rotating = !rotating;
    }
  };

  var tick = function() {
    currentAngle = animate(currentAngle);

    modelMatrix.setRotate(currentAngle, 1, 0, 0);

    gl.uniformMatrix4fv(
      u_ModelMatrix,
      false,
      modelMatrix.elements
    );

    gl.clear(gl.COLOR_BUFFER_BIT);

    // Top triangle: clamp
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

    gl.drawArrays(gl.TRIANGLES, 0, 3);

    // Bottom-left triangle: repeat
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

    gl.drawArrays(gl.TRIANGLES, 3, 3);

    // Bottom-right triangle: mirror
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

    gl.drawArrays(gl.TRIANGLES, 6, 3);

    requestAnimationFrame(tick);
  };

  tick();
}

function animate(angle) {
  var now = Date.now();
  var elapsed = now - g_last;

  g_last = now;

  if (rotating) {
    angle = angle + ANGLE_STEP * elapsed / 1000.0;
  }

  return angle % 360;
}