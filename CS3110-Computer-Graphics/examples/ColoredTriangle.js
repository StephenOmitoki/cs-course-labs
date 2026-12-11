// ColoredTriangle.js (c) 2012 matsuda

var VSHADER_SOURCE =
  'attribute vec4 a_Position;\n' +
  'attribute vec4 a_Color;\n' +
  'uniform mat4 u_ModelMatrix;\n' +
  'varying vec4 v_Color;\n' +
  'void main() {\n' +
  '  gl_Position = u_ModelMatrix * a_Position;\n' +
  '  v_Color = a_Color;\n' +
  '}\n';

var FSHADER_SOURCE =
  'precision mediump float;\n' +
  'varying vec4 v_Color;\n' +
  'void main() {\n' +
  '  gl_FragColor = v_Color;\n' +
  '}\n';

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
    return;
  }

  var u_ModelMatrix = gl.getUniformLocation(gl.program, 'u_ModelMatrix');
  if (u_ModelMatrix === null) {
    console.log('Failed to get u_ModelMatrix');
    return;
  }

  var modelMatrix = new Matrix4();
  var currentAngle = 0;
  var rotating = false;
  var lastTime = null;

  document.onkeydown = function (event) {
    if ((event.key === 'r' || event.key === 'R') && !event.repeat) {
      rotating = !rotating;
      lastTime = null;
    }
  };

  gl.clearColor(0.0, 0.0, 0.0, 1.0);

  function tick(now) {
    if (rotating && lastTime !== null) {
      currentAngle = (currentAngle + 45 * (now - lastTime) / 1000) % 360;
    }
    lastTime = now;

    gl.clear(gl.COLOR_BUFFER_BIT);

    // 1
    modelMatrix.setTranslate(-0.75, 0.75, 0);
    modelMatrix.rotate(currentAngle, 1, 0, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 2
    modelMatrix.setTranslate(-0.25, 0.75, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 3
    modelMatrix.setTranslate(0.25, 0.75, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 4
    modelMatrix.setTranslate(0.75, 0.75, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 5
    modelMatrix.setTranslate(-0.75, 0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 6
    modelMatrix.setTranslate(-0.25, 0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 7
    modelMatrix.setTranslate(0.25, 0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 8
    modelMatrix.setTranslate(0.75, 0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 9
    modelMatrix.setTranslate(-0.75, -0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 10
    modelMatrix.setTranslate(-0.25, -0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 11
    modelMatrix.setTranslate(0.25, -0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 12
    modelMatrix.setTranslate(0.75, -0.25, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 13
    modelMatrix.setTranslate(-0.75, -0.75, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 14
    modelMatrix.setTranslate(-0.25, -0.75, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 15
    modelMatrix.setTranslate(0.25, -0.75, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    // 16
    modelMatrix.setTranslate(0.75, -0.75, 0);
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);

    requestAnimationFrame(tick);
  }

  requestAnimationFrame(tick);
}

function initVertexBuffers(gl) {
  var verticesColors = new Float32Array([
    // x,     y,    red, green, blue
    -0.25,  0.25,  1.0, 0.0,   0.0,
    -0.25, -0.25,  0.0, 1.0,   0.0,
     0.25,  0.25,  0.0, 0.0,   1.0,
     0.25, -0.25,  1.3, 1.5,   1.7,
  ]);
  var n = 4;

  var vertexColorBuffer = gl.createBuffer();
  if (!vertexColorBuffer) {
    console.log('Failed to create the buffer object');
    return -1;
  }

  gl.bindBuffer(gl.ARRAY_BUFFER, vertexColorBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, verticesColors, gl.STATIC_DRAW);

  var FSIZE = verticesColors.BYTES_PER_ELEMENT;

  var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
  if (a_Position < 0) {
    console.log('Failed to get a_Position');
    return -1;
  }
  gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, FSIZE * 5, 0);
  gl.enableVertexAttribArray(a_Position);

  var a_Color = gl.getAttribLocation(gl.program, 'a_Color');
  if (a_Color < 0) {
    console.log('Failed to get a_Color');
    return -1;
  }
  gl.vertexAttribPointer(a_Color, 3, gl.FLOAT, false, FSIZE * 5, FSIZE * 2);
  gl.enableVertexAttribArray(a_Color);

  gl.bindBuffer(gl.ARRAY_BUFFER, null);
  return n;
}