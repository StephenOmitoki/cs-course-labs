// Lab 5 - Draw the ground, street, and two flat circles.
// Draw the red coat and blue belly.
// Add the head, eyes, and beak.
// Add the hat.
// Add the arms and feet.
// Add the hammer.
// Move the character and adjust the camera.

// RGB color reference
// Each color is (red, green, blue). Use 0.0 for none and 1.0 for full.
// gl.vertexAttrib3f(a_Color, r, g, b) sets the color until it changes.
// gl.clearColor(r, g, b, 1.0) sets the background color. The last value is alpha.

// Lab 5 colors                       Red   Green  Blue
// Sky                               0.02, 0.90, 0.96
// Ground                            0.06, 0.36, 0.05
// Street                            0.10, 0.45, 0.08
// Bushes                            0.15, 0.62, 0.11
// Red coat, crown, and hammer face  0.85, 0.05, 0.05
// Red sleeves                       0.76, 0.05, 0.05
// Blue belly and head               0.08, 0.16, 0.85
// White eyes, cuffs, and hat circle 1.00, 1.00, 1.00
// Dark pupils                       0.05, 0.05, 0.05
// Yellow hands, feet, beak, band,
// and hammer star                   1.00, 0.78, 0.05
// Gold hat circle                   1.00, 0.90, 0.15
// Brown hammer handle and head      0.55, 0.33, 0.14

// Basic RGB combinations            Red   Green  Blue
// Black                             0.00, 0.00, 0.00
// White                             1.00, 1.00, 1.00
// Gray                              0.50, 0.50, 0.50
// Red                               1.00, 0.00, 0.00
// Green                             0.00, 1.00, 0.00
// Blue                              0.00, 0.00, 1.00
// Yellow  = red + green             1.00, 1.00, 0.00
// Cyan    = green + blue            0.00, 1.00, 1.00
// Magenta = red + blue              1.00, 0.00, 1.00
// Orange                            1.00, 0.50, 0.00
// Purple                            0.50, 0.00, 0.50
// Pink                              1.00, 0.40, 0.70

// Equal RGB values give a shade of gray.
// To darken a color, multiply all three values by the same factor below 1.
// To convert RGB values from 0–255, divide each value by 255.
// Example: RGB(255, 128, 0) becomes about (1.0, 0.5, 0.0).

//Translation = (lower edge + upper edge) / 2
//Scale       = (upper edge - lower edge) / 2

var VSHADER_SOURCE =
  'attribute vec4 a_Position;\n' +
  'attribute vec4 a_Color;\n' +
  'uniform mat4 u_MvpMatrix;\n' +
  'varying vec4 v_Color;\n' +
  'void main() {\n' +
  '  gl_Position = u_MvpMatrix * a_Position;\n' +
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
  if (!gl || !initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) return;

  var circleSegments = 52;
  var n = initVertexBuffers(gl, circleSegments);
  if (n < 0) return;

  var circleStart = 8;
  var circleCount = circleSegments + 2;
  var beakStart = circleStart + circleCount;
  var starStart = beakStart + 3;
  var characterX = 0;
  var characterZ = 0;

  var a_Color = gl.getAttribLocation(gl.program, 'a_Color');
  var u_MvpMatrix = gl.getUniformLocation(gl.program, 'u_MvpMatrix');
  if (a_Color < 0 || !u_MvpMatrix) return;

  var viewMatrix = new Matrix4();
  var projMatrix = new Matrix4();
  var modelMatrix = new Matrix4();
  var mvpMatrix = new Matrix4();

  var controls = document.getElementById('controls');
  var inputs = controls.elements;
  var cameraValues = document.getElementById('cameraValues');

  gl.clearColor(0.02, 0.90, 0.96, 1.0);
  gl.enable(gl.DEPTH_TEST);

  document.onkeydown = keydown;
  controls.oninput = draw;

  // Restore the starting camera settings.
  document.getElementById('resetView').onclick = function() {
    controls.reset();
    draw();
  };

  draw();

  function keydown(ev) {

    switch (ev.keyCode) {
      case 37: characterX = Math.max(-2, characterX - 0.25); break; // Left
      case 39: characterX = Math.min(2, characterX + 0.25); break;  // Right
      case 38: characterZ = Math.max(-24, characterZ - 0.25); break; // Away
      case 40: characterZ = Math.min(3, characterZ + 0.25); break;   // Toward
      default: return;
    }

    ev.preventDefault();
    draw();
  }

  function draw() {
    var far = Number(inputs.far.value);
    // Keep the near plane at least 1 unit closer than the far plane.
    var near = Math.min(Number(inputs.near.value), far - 1);
    inputs.near.value = near;
    var fov = Number(inputs.fov.value);
    var eyeX = Number(inputs.eyeX.value); //-2
    var eyeY = Number(inputs.eyeY.value); //4
    var eyeZ = Number(inputs.eyeZ.value); //10

    //street x = -3.7 to x = +3.7, character target starts on 0 
    viewMatrix.setLookAt(eyeX, eyeY, eyeZ, 0, 1.5, -0.25, 0, 1, 0);  //eye, //target, //y
    projMatrix.setPerspective(fov, canvas.width / canvas.height, near, far);

    cameraValues.textContent = 'Near ' + near + ' | Far ' + far + ' | FOV ' + fov +
      ' | Eye (' + eyeX + ', ' + eyeY + ', ' + eyeZ + ')';

    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    // Ground
    gl.vertexAttrib3f(a_Color, 0.06, 0.36, 0.05);
    modelMatrix.setTranslate(0, -0.2, -5);
    modelMatrix.scale(45, 0.15, 45);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Street
    gl.vertexAttrib3f(a_Color, 0.10, 0.45, 0.08);
    modelMatrix.setTranslate(0, -0.05, -5);
    modelMatrix.scale(3.7, 0.05, 44);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // One pair of bushes at each Z position along the street.
    for (var bushZ = 6; bushZ >= -30; bushZ -= 6) {
      // Left bush
      //gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
      gl.vertexAttrib3f(a_Color, 0.15, 0.62, 0.11);
      modelMatrix.setTranslate(-4.5, 0.75, bushZ);
      //modelMatrix.scale(1,1,1);
      // modelMatrix.setIdentity();
      modelMatrix.scale(0.80, 0.80, 0.80);
      mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
      gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
      gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);
      //return;

      // Right bush
      modelMatrix.setTranslate(4.5, 0.75, bushZ);
      modelMatrix.scale(0.80, 0.80, 0.80);
      mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
      gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
      gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);
    }

    // Red coat
    gl.vertexAttrib3f(a_Color, 0.85, 0.05, 0.05);
    modelMatrix.setTranslate(characterX, 1.10, characterZ);
    modelMatrix.scale(0.80, 0.90, 0.45);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Blue belly just in front of the coat.
    gl.vertexAttrib3f(a_Color, 0.08, 0.16, 0.85);
    modelMatrix.setTranslate(characterX, 1.10, characterZ + 0.46);
    modelMatrix.scale(0.58, 0.70, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Left sleeve
    gl.vertexAttrib3f(a_Color, 0.76, 0.05, 0.05);
    modelMatrix.setTranslate(characterX - 0.98, 1.55, characterZ + 0.05);
    modelMatrix.scale(0.29, 0.19, 0.24);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Right sleeve
    modelMatrix.setTranslate(characterX + 0.98, 1.55, characterZ + 0.05);
    modelMatrix.scale(0.29, 0.19, 0.24);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Left cuff
    gl.vertexAttrib3f(a_Color, 1.0, 1.0, 1.0);
    modelMatrix.setTranslate(characterX - 1.25, 1.55, characterZ + 0.05);
    modelMatrix.scale(0.12, 0.20, 0.25);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Right cuff
    modelMatrix.setTranslate(characterX + 1.25, 1.55, characterZ + 0.05);
    modelMatrix.scale(0.12, 0.20, 0.25);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Left hand
    gl.vertexAttrib3f(a_Color, 1.0, 0.78, 0.05);
    modelMatrix.setTranslate(characterX - 1.48, 1.55, characterZ + 0.31);
    modelMatrix.scale(0.16, 0.16, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Right hand
    modelMatrix.setTranslate(characterX + 1.48, 1.55, characterZ + 0.31);
    modelMatrix.scale(0.16, 0.16, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Left foot. Center height equals Y scale, so the bottom is at y = 0.
    modelMatrix.setTranslate(characterX - 0.40, 0.14, characterZ + 0.47);
    modelMatrix.scale(0.24, 0.14, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Right foot
    modelMatrix.setTranslate(characterX + 0.40, 0.14, characterZ + 0.47);
    modelMatrix.scale(0.24, 0.14, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Character from the front. Each row shows a Y position.
    //
    // 2.81          +---------+           Head top    = 2.38 + 0.43
    // 2.38          |    o    |           Head center
    // 2.00    +-----+         +-----+     Coat top    = 1.10 + 0.90
    // 1.95    |     +---------+     |     Head bottom = 2.38 - 0.43
    // 1.80    |      .-------.      |     Belly top   = 1.10 + 0.70
    // 1.10    |     (    o    )     |     Coat and belly center
    // 0.40    |      '-------'      |     Belly bottom = 1.10 - 0.70
    // 0.28                               Feet top    = 0.14 + 0.14
    // 0.20    +---------------------+     Coat bottom = 1.10 - 0.90
    // 0.14           (o)   (o)           Feet centers
    // 0.00    -----------------------     Feet bottom = street level
    //
    // The head starts at 1.95 and the coat reaches 2.00.
    // They overlap by 0.05, so there's no gap.

    // Blue head
    gl.vertexAttrib3f(a_Color, 0.08, 0.16, 0.85);
    modelMatrix.setTranslate(characterX, 2.38, characterZ);
    modelMatrix.scale(0.49, 0.43, 0.37);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Left eye
    gl.vertexAttrib3f(a_Color, 1.0, 1.0, 1.0);
    modelMatrix.setTranslate(characterX - 0.19, 2.49, characterZ + 0.38);
    modelMatrix.scale(0.095, 0.14, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Right eye
    modelMatrix.setTranslate(characterX + 0.19, 2.49, characterZ + 0.38);
    modelMatrix.scale(0.095, 0.14, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Left pupil
    gl.vertexAttrib3f(a_Color, 0.05, 0.05, 0.05);
    modelMatrix.setTranslate(characterX - 0.19, 2.49, characterZ + 0.39);
    modelMatrix.scale(0.04, 0.065, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Right pupil
    modelMatrix.setTranslate(characterX + 0.19, 2.49, characterZ + 0.39);
    modelMatrix.scale(0.04, 0.065, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Yellow beak
    gl.vertexAttrib3f(a_Color, 1.0, 0.78, 0.05);
    modelMatrix.setTranslate(characterX, 2.24, characterZ + 0.38);
    modelMatrix.scale(0.20, 0.13, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLES, beakStart, 3);

    // Hat heights along Y
    //
    // 3.260  Crown top     = 3.02 + 0.24
    // 3.020  Crown center  = Y in the crown's setTranslate
    // 2.875  Yellow circle top    = 2.81 + 0.065
    // 2.810  Yellow circle center and top of the head
    // 2.780  Crown bottom  = 3.02 - 0.24
    // 2.745  Yellow circle bottom = 2.81 - 0.065
    //
    // The crown bottom is inside the yellow circle, so the pieces overlap.

    // Red crown
    gl.vertexAttrib3f(a_Color, 0.85, 0.05, 0.05);
    modelMatrix.setTranslate(characterX, 3.02, characterZ);
    modelMatrix.scale(0.42, 0.24, 0.32);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Yellow circle centered at the top of the head.
    gl.vertexAttrib3f(a_Color, 1.0, 0.78, 0.05);
    modelMatrix.setTranslate(characterX, 2.81, characterZ);
    modelMatrix.scale(0.56, 0.065, 0.43);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Gold and yellow circle heights along Y
    //
    // 2.960  Gold circle top      = 2.85 + 0.11
    // 2.875  Yellow circle top    = 2.81 + 0.065
    // 2.850  Gold circle center   = Y in the gold circle's setTranslate
    // 2.810  Yellow circle center
    // 2.745  Yellow circle bottom = 2.81 - 0.065
    // 2.740  Gold circle bottom   = 2.85 - 0.11
    //
    // The gold circle covers the middle of the yellow circle and extends above it.
    // Yellow circle front: characterZ + 0.43
    // Gold circle:         characterZ + 0.44 (0.01 in front of the yellow circle)

    // Gold circle just in front of the yellow circle.

    gl.vertexAttrib3f(a_Color, 1.0, 0.90, 0.15);
    modelMatrix.setTranslate(characterX, 2.85, characterZ + 0.44);
    modelMatrix.scale(0.10, 0.11, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // White circle and red crown heights along Y
    // 3.43  White circle top    = 3.33 + 0.10
    // 3.33  White circle center
    // 3.26  Red crown top       = 3.02 + 0.24
    // 3.23  White circle bottom = 3.33 - 0.10
    // From the front, the white circle overlaps the crown by 0.03 in Y.
    // Crown front  = characterZ + 0.32
    // White circle = characterZ + 0.33, so it sits 0.01 in front.

    // White circle at the top of the hat.
    gl.vertexAttrib3f(a_Color, 1.0, 1.0, 1.0);
    modelMatrix.setTranslate(characterX, 3.33, characterZ + 0.33);
    modelMatrix.scale(0.10, 0.10, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Hammer handle.
    gl.vertexAttrib3f(a_Color, 0.55, 0.33, 0.14);
    modelMatrix.setTranslate(characterX - 1.48, 1.70, characterZ + 0.22);
    modelMatrix.scale(0.08, 0.96, 0.08);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Brown hammer head
    modelMatrix.setTranslate(characterX - 1.48, 2.72, characterZ + 0.22);
    modelMatrix.scale(0.37, 0.37, 0.25);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, n, gl.UNSIGNED_BYTE, 0);

    // Red circle on the hammer head. The cube's front is at +0.47.
    gl.vertexAttrib3f(a_Color, 0.85, 0.05, 0.05);
    modelMatrix.setTranslate(characterX - 1.48, 2.72, characterZ + 0.48);
    modelMatrix.scale(0.35, 0.35, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, circleStart, circleCount);

    // Yellow star just in front of the red circle.
    gl.vertexAttrib3f(a_Color, 1.0, 0.78, 0.05);
    modelMatrix.setTranslate(characterX - 1.48, 2.72, characterZ + 0.49);
    modelMatrix.scale(0.27, 0.27, 1.0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.TRIANGLE_FAN, starStart, 12);
  }
}

function initVertexBuffers(gl, circleSegments) {
  var vertices = [
    // Create a cube
    //    v6----- v5
    //   /|      /|
    //  v1------v0|
    //  | |     | |
    //  | |v7---|-|v4
    //  |/      |/
    //  v2------v3

    // Eight cube corners from HelloCube.js.
     1,  1,  1,  // v0
    -1,  1,  1,  // v1
    -1, -1,  1,  // v2
     1, -1,  1,  // v3
     1, -1, -1,  // v4
     1,  1, -1,  // v5
    -1,  1, -1,  // v6
    -1, -1, -1   // v7
  ];

  // Circle from Lab 1, with a center vertex and z = 0.
  //            .-------.
  //          /           \
  //         |      o------o First rim point
  //          \   Center  /
  //            '-------'
  vertices.push(0, 0, 0);
  for (var i = 0; i <= circleSegments; i++) {
    var angle = i / circleSegments * 2 * Math.PI;
    vertices.push(Math.cos(angle), Math.sin(angle), 0);
  }

  // Beak triangle in the XY plane.
  //   Left ------- Right
  //       \       /
  //        \     /
  //          Tip
  vertices.push(
    -1,  0.6, 0,  // Left
     0, -1.0, 0,  // Tip
     1,  0.6, 0   // Right
  );

  // Star in the XY plane. All points have z = 0.
  //
  //                     1
  //                   /   \
  //                 /       \
  // 9-------------10         2-------------3
  //    \                                /
  //       \             C            /
  //          8                     4
  //         /                       \
  //        /           6             \
  //       /      _____/ \_____        \
  //      7______/             \________5
  //
  // C = center. Points 1 to 10 go clockwise around the outline.

 // C is the center. Each triangle uses C and two neighboring outline points.
 // Triangle  1: (C,  1,  2)
 // Triangle  2: (C,  2,  3)
 // Triangle  3: (C,  3,  4)
 // Triangle  4: (C,  4,  5)
 // Triangle  5: (C,  5,  6)
 // Triangle  6: (C,  6,  7)
 // Triangle  7: (C,  7,  8)
 // Triangle  8: (C,  8,  9)
 // Triangle  9: (C,  9, 10)
 // Triangle 10: (C, 10,  1)  // Uses the repeated top tip to close the star.

  // Star fan: center, 10 outline points, then the first outline point again.

  vertices.push(
     0.00,  0.00, 0,  // Center (C)
     0.00,  1.00, 0,  // Top tip (1)
     0.25,  0.35, 0,  // Inner corner (2)
     0.95,  0.31, 0,  // Right tip (3)
     0.41, -0.13, 0,  // Inner corner (4)
     0.59, -0.81, 0,  // Lower right tip (5)
     0.00, -0.43, 0,  // Inner corner (6)
    -0.59, -0.81, 0,  // Lower left tip (7)
    -0.41, -0.13, 0,  // Inner corner (8)
    -0.95,  0.31, 0,  // Left tip (9)
    -0.25,  0.35, 0,  // Inner corner (10)
     0.00,  1.00, 0   // Close the fan at the top tip (1 again)
  );

  var indices = new Uint8Array([
    0, 3, 4,  0, 4, 5,  // Right
    0, 5, 6,  0, 6, 1,  // Top
    1, 6, 7,  1, 7, 2,  // Left
    7, 4, 3,  7, 3, 2,  // Bottom
    4, 7, 6,  4, 6, 5,  // Back
    0, 1, 2,  0, 2, 3   // Front
  ]);

  var vertexBuffer = gl.createBuffer();
  var indexBuffer = gl.createBuffer();
  if (!vertexBuffer || !indexBuffer) return -1;

  gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(vertices), gl.STATIC_DRAW);

  var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
  if (a_Position < 0) return -1;
  gl.vertexAttribPointer(a_Position, 3, gl.FLOAT, false, 0, 0);
  gl.enableVertexAttribArray(a_Position);

  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, indexBuffer);
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, indices, gl.STATIC_DRAW);

  return indices.length;
}