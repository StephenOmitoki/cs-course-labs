var VSHADER_SOURCE =
  'attribute vec4 a_Position;\n' +
  'attribute vec4 a_Normal;\n' +
  'attribute vec3 a_Color;\n' +
  'attribute vec2 a_TexCoord;\n' +
  'uniform mat4 u_MvpMatrix;\n' +
  'uniform mat4 u_ModelMatrix;\n' +
  'uniform mat4 u_NormalMatrix;\n' +
  'varying vec3 v_Color;\n' +
  'varying vec2 v_TexCoord;\n' +
  'varying vec3 v_Position;\n' +
  'varying vec3 v_Normal;\n' +
  'void main() {\n' +
  '  gl_Position = u_MvpMatrix * a_Position;\n' +
  '  v_Position = vec3(u_ModelMatrix * a_Position);\n' +
  '  v_Normal = normalize(vec3(u_NormalMatrix * a_Normal));\n' +
  '  v_Color = a_Color;\n' +
  '  v_TexCoord = a_TexCoord;\n' +
  '}\n';

var FSHADER_SOURCE =
  'precision mediump float;\n' +

  'uniform sampler2D u_Sampler0;\n' +
  'uniform sampler2D u_Sampler1;\n' +
  'uniform sampler2D u_Sampler2;\n' +
  'uniform sampler2D u_Sampler3;\n' +
  'uniform sampler2D u_Sampler4;\n' +
  'uniform sampler2D u_Sampler5;\n' +
  'uniform sampler2D u_Sampler6;\n' +
  'uniform sampler2D u_Sampler7;\n' +
  'uniform sampler2D u_Sampler8;\n' +
  'uniform sampler2D u_Sampler9;\n' +
  'uniform sampler2D u_Sampler10;\n' +
  'uniform sampler2D u_Sampler11;\n' +

  'uniform float u_whichtex;\n' +
  'uniform vec3 u_SurfaceColor;\n' +

  // Lighting variables
  'uniform vec3 u_LightColor;\n' +
  'uniform vec3 u_LightPosition;\n' +
  'uniform vec3 u_AmbientLight;\n' +

  // Variables received from the vertex shader
  'varying vec3 v_Color;\n' +
  'varying vec2 v_TexCoord;\n' +
  'varying vec3 v_Position;\n' +
  'varying vec3 v_Normal;\n' +

  'void main() {\n' +

  '  vec4 pictureColor;\n' +

  // Select the picture texture
  '  if (u_whichtex == 0.0) {\n' +
  '    pictureColor = texture2D(u_Sampler0, v_TexCoord);\n' +

  '  } else if (u_whichtex == 1.0) {\n' +
  '    pictureColor = texture2D(u_Sampler1, v_TexCoord);\n' +

  '  } else if (u_whichtex == 2.0) {\n' +
  '    pictureColor = texture2D(u_Sampler2, v_TexCoord);\n' +

  '  } else if (u_whichtex == 3.0) {\n' +
  '    pictureColor = texture2D(u_Sampler3, v_TexCoord);\n' +

  '  } else if (u_whichtex == 4.0) {\n' +
  '    pictureColor = texture2D(u_Sampler4, v_TexCoord);\n' +

  '  } else if (u_whichtex == 5.0) {\n' +
  '    pictureColor = texture2D(u_Sampler5, v_TexCoord);\n' +

  '  } else if (u_whichtex == 6.0) {\n' +
  '    pictureColor = texture2D(u_Sampler6, v_TexCoord);\n' +

  '  } else if (u_whichtex == 7.0) {\n' +
  '    pictureColor = texture2D(u_Sampler7, v_TexCoord);\n' +

  '  } else if (u_whichtex == 8.0) {\n' +
  '    pictureColor = texture2D(u_Sampler8, v_TexCoord);\n' +

  '  } else if (u_whichtex == 9.0) {\n' +
  '    pictureColor = texture2D(u_Sampler9, v_TexCoord);\n' +

  '  } else if (u_whichtex == 10.0) {\n' +
  '    pictureColor = texture2D(u_Sampler10, v_TexCoord);\n' +

  '  } else if (u_whichtex == 11.0) {\n' +
  '    pictureColor = texture2D(u_Sampler11, v_TexCoord);\n' +

  // Use vertex colours for the pyramid and picture frames
  '  } else if (u_whichtex == -2.0) {\n' +
  '    gl_FragColor = vec4(v_Color, 1.0);\n' +
  '    return;\n' +

  // Use uniform colour for the floor, walls 
  '  } else {\n' +
  '    gl_FragColor = vec4(u_SurfaceColor, 1.0);\n' +
  '    return;\n' +
  '  }\n' +

  // Normalize the normal vector
  '  vec3 normal = normalize(v_Normal);\n' +

  // Calculate the direction of the point light
  '  vec3 lightDirection = normalize(u_LightPosition - v_Position);\n' +

  // Calculate the dot product
  '  float nDotL = max(dot(lightDirection, normal), 0.0);\n' +

  // Calculate diffuse lighting
  '  vec3 diffuse = u_LightColor * pictureColor.rgb * nDotL;\n' +

  // Calculate ambient lighting
  '  vec3 ambient = u_AmbientLight * pictureColor.rgb;\n' +

  // Combine diffuse and ambient lighting
  '  gl_FragColor = vec4(diffuse + ambient, pictureColor.a);\n' +

  '}\n';

var rotating = true;

function main() {
  var canvas = document.getElementById('webgl');
  var gl = getWebGLContext(canvas);
  if (!gl) return;

  if (!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
    console.log('Could not initialize WebGL shaders.');
    return;
  }

  var n = initVertexBuffers(gl);
  if (n < 0) return;

  var cubeCount = 36;
  var pyramidCount = 18;

  var a_Normal = gl.getAttribLocation(gl.program, 'a_Normal');
  var u_whichtex = gl.getUniformLocation(gl.program, 'u_whichtex');
  var u_MvpMatrix = gl.getUniformLocation(gl.program, 'u_MvpMatrix');
  var u_ModelMatrix = gl.getUniformLocation(gl.program, 'u_ModelMatrix');
  var u_NormalMatrix = gl.getUniformLocation(gl.program, 'u_NormalMatrix');
  var u_SurfaceColor = gl.getUniformLocation(gl.program, 'u_SurfaceColor');
  var u_LightColor = gl.getUniformLocation(gl.program, 'u_LightColor');
  var u_LightPosition = gl.getUniformLocation(gl.program, 'u_LightPosition');
  var u_AmbientLight = gl.getUniformLocation(gl.program, 'u_AmbientLight');

  if (a_Normal < 0 || !u_whichtex || !u_MvpMatrix || !u_ModelMatrix ||
      !u_NormalMatrix || !u_SurfaceColor || !u_LightColor ||
      !u_LightPosition || !u_AmbientLight) {
    console.log('Could not get the shader variable locations.');
    return;
  }

  // The original picture lies in the XY plane. Its front faces +Z.
  // All four corners share this normal. 0 marks it as a direction.
  gl.vertexAttrib4f(a_Normal, 0.0, 0.0, 1.0, 0.0);

  // White point light in world coordinates and ambient light from Chapter 8.
  gl.uniform3f(u_LightColor, 1.0, 1.0, 1.0);
  gl.uniform3f(u_LightPosition, 2.3, 4.0, 3.5);
  gl.uniform3f(u_AmbientLight, 0.2, 0.2, 0.2);

  gl.clearColor(0.0, 0.0, 0.0, 1.0);
  gl.enable(gl.DEPTH_TEST);

  var modelMatrix = new Matrix4();
  var viewMatrix = new Matrix4();
  var projMatrix = new Matrix4();
  var mvpMatrix = new Matrix4();
  var normalMatrix = new Matrix4();

  var cameraForm = document.getElementById('camera');
  var inputs = cameraForm.elements;
  var projectionMode = document.getElementById('projectionMode');
  var useOrtho = false;

  var currentAngle = 30;
  var g_last = Date.now();
  var ANGLE_STEP = 45.0;

  if (!initTextures(gl)) {
    console.log('Failed to initialize the textures.');
    return;
  }

  cameraForm.onreset = function() {
    useOrtho = false;
  };

  document.onkeydown = keydown;

  function tick() {
    currentAngle = animate(currentAngle);
    draw();
    requestAnimationFrame(tick);
  }

  tick();

  function keydown(ev) {
    if (ev.keyCode == 82) { //press R
      rotating = !rotating;
    } else if (ev.keyCode == 79) { //press O
      useOrtho = true;
    } else if (ev.keyCode == 80) {
      useOrtho = false;              //press P
    } else if (ev.target.tagName === 'INPUT') { //stop inference with slider and keys
      return;
    } else if (ev.keyCode == 37) {
      inputs.eyeX.value = Math.max(-4, Number(inputs.eyeX.value) - 0.25); //on left press,get eyeX from html, convert the string to number, decrease coord by 0.25, don't go below -4
    } else if (ev.keyCode == 39) {
      inputs.eyeX.value = Math.min(4, Number(inputs.eyeX.value) + 0.25); //on right press,get eyeX from html, convert the string to number, increase coord by 0.25, don't go above +4
    } else {
      return; //ignore other keys
    }

    ev.preventDefault(); //prevent default browser behavour for the meantime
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

 function draw() {
    // Retrieve the projection values from the HTML sliders
    var far = Number(inputs.far.value); // access form, access far, retrieve "30" and convert to 30
    var near = Number(inputs.near.value); // access form, access near, retrieve "1" and convert to 1
    var fov = Number(inputs.fov.value); //43 // access form, access fov, retrieve "43" and convert to 43

    // Make sure near is less than far
    if (near >= far) {
        near = far - 1;
        inputs.near.value = near;
    }

    // Retrieve the camera position
    var eyeX = Number(inputs.eyeX.value); //0
    //eyeY is a fixed camera height of 1.65
    var eyeZ = Number(inputs.eyeZ.value); //11

    // Set the eye position, look-at point and up direction. Both Y values are equal so the camera looks horizontally.
    viewMatrix.setLookAt(eyeX, 1.65, eyeZ, 0, 1.65, -2, 0, 1, 0); //eyeX, eyeY, eyeZ, atX, atY, atZ, upX, upY, upZ

    if (useOrtho) {
        // Canvas aspect ratio = 1000 / 500 = 2
        // Viewing volume ratio = 20 / 10 = 2
        projMatrix.setOrtho(-10, 10, -5, 5, near, far); //left, right, bottom, top, near, far
        projectionMode.textContent = 'Orthographic';
    } else {
        projMatrix.setPerspective(fov, canvas.width / canvas.height, near, far); //from html (43, 2, 1, 30)
        projectionMode.textContent = 'Perspective';
    }


    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);

    // Use uniform surface colours for solid objects
    gl.uniform1f(u_whichtex, -1.0);

    //Original cube is -1 to +1. 2x2x2 for width, height and depth
    // Floor. The cube extends from -1 to +1, so a scale of 6 gives width 12.
    gl.uniform3f(u_SurfaceColor, 0.64, 0.51, 0.39); //brown
    modelMatrix.setTranslate(0, -0.1, -2); // + scale = center of floor (6, 0, 2)
    modelMatrix.scale(6, 0.1, 4); //after scaling //12, 0.2, 8 becomes a rectangle floor, flattened along y
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0); //cubeCount = 36;


    // Tile joints. Their vertices already contain their positions in the room.
    gl.uniform3f(u_SurfaceColor, 0.33, 0.27, 0.21); //dark brown
    modelMatrix.setIdentity(); //reset model matrix
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawArrays(gl.LINES, 25, 16); //draw 16 consecutive lines  from vertices 25 - 40


    // Bronze floor inlay. Turn the frame into a diamond, then lay it flat. read code from bottom to top
    gl.uniform3f(u_SurfaceColor, 0.85, 0.70, 0.45); //bronze colour
    modelMatrix.setTranslate(0, 0.018, -2); //center of gallery 
    modelMatrix.rotate(-90, 1, 0, 0); //rotate -90 degrees on x axis to make it lie on the floor
    modelMatrix.rotate(45, 0, 0, 1); //rotate 45 degrees on z to make it diamond shaped.
    modelMatrix.scale(1.55, 1.55, 1); //scale first
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54); //read 24 indices from byte 54 to 77

    //floor to wall is 2 to -6. wall total height is 3.6. //Original cube is -1 to +1. 2x2x2 for width, height and depth
    // Back wall
    gl.uniform3f(u_SurfaceColor, 0.22, 0.35, 0.32); //dark green
    modelMatrix.setTranslate(0, 1.8, -6); //center wall horizontaly, above the floor, -6 is at the back of the gallery
    modelMatrix.scale(6, 1.8, 0.1); //12 x 3.6 x 0.2, flattened along z
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0); //cubeCount = 36;


    // Left wall
    gl.uniform3f(u_SurfaceColor, 0.26, 0.40, 0.36); //slightly dark green
    modelMatrix.setTranslate(-5.9, 1.8, -1.95); //position wall to left, above the floor, gallery entrance is +2, ball wall is -5.9. (-5.9+2)/2 = -1.95 gives midpoint to place both walls
    modelMatrix.scale(0.1, 1.8, 3.95); //0.2 x 3.6 x 7.9 
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Right wall
    gl.uniform3f(u_SurfaceColor, 0.24, 0.36, 0.33);
    modelMatrix.setTranslate(5.9, 1.8, -1.95); // position wall to right
    modelMatrix.scale(0.1, 1.8, 3.95);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Brown trim along the bottom of the back wall
    gl.uniform3f(u_SurfaceColor, 0.40, 0.30, 0.22); //brown
    modelMatrix.setTranslate(0, 0.15, -5.85); //center horizontally, above the floor, position just against the back wall
    modelMatrix.scale(5.7, 0.15, 0.05); //11.4 x 0.3 x 0.1
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Left wall trim
    modelMatrix.setTranslate(-5.75, 0.15, -1.95); //position against the left wall, rest on floor, center of length
    modelMatrix.scale(0.05, 0.15, 3.95); //0.1 x 0.3 x 7.9
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Right wall trim
    modelMatrix.setTranslate(5.75, 0.15, -1.95);  //position against the left wall, rest on floor, center of length
    modelMatrix.scale(0.05, 0.15, 3.95); //0.1 x 0.3 x 7.9
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Roof. Its underside is at 3.7 - 0.1 = 3.6, the top of the walls.
    gl.uniform3f(u_SurfaceColor, 0.37, 0.36, 0.32); //grey brown
    modelMatrix.setTranslate(0, 3.7, -2); //center horozontally, position just above walls(3.6), center along gallery's depth
    modelMatrix.scale(6, 0.1, 4); //12 x 0.2 x 8, same as floor
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);

    
    //u_whichtex is still -1.0. Hence, gl_FragColor = vec4(u_SurfaceColor, 1.0);
    // Left ceiling light fixture
    gl.uniform3f(u_SurfaceColor, 1.0, 0.90, 0.70); //warm light
    modelMatrix.setTranslate(-3.5, 3.57, -1.95); //position on the left side, just below the ceiling, along interior depth
    modelMatrix.scale(0.045, 0.015, 3.05); //0.09 x 0.03 x 6.1. z is longer to make light strip
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Right ceiling light fixture
    modelMatrix.setTranslate(3.5, 3.57, -1.95); //position to the right side
    modelMatrix.scale(0.045, 0.015, 3.05);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Pedestal base. It rests on the floor and reaches Y = 0.18.
    gl.uniform3f(u_SurfaceColor, 0.48, 0.36, 0.24); //brown
    modelMatrix.setTranslate(0, 0.09, -2); //center horizontally, make base rest on floor, position at center of gallery on the z axis
    modelMatrix.scale(0.87, 0.09, 0.87); //1.74, 0.18, 1.74
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Pedestal body. Its bottom is 0.77 - 0.59 = 0.18. Top is 1.36 = (0.77 + 0.59)
    gl.uniform3f(u_SurfaceColor, 0.75, 0.73, 0.68); //stone
    modelMatrix.setTranslate(0, 0.77, -2); //center horizontally, above pedestal base, position at center of gallery
    modelMatrix.scale(0.67, 0.59, 0.67); //1.34 x 1.18 x 1.34
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Bronze cap. Cap Midpoint is 1.36 + 0.06 = 1.42. Its top is 1.42 + 0.06 = 1.48.
    gl.uniform3f(u_SurfaceColor, 0.84, 0.64, 0.40); //bronze
    modelMatrix.setTranslate(0, 1.42, -2); //center horizontally, on top of the pedestal body, at the center of gallery
    modelMatrix.scale(0.76, 0.06, 0.76); //1.52 x 0.12 x 1.52
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, cubeCount, gl.UNSIGNED_BYTE, 0);


    // Pyramid. The original base is at Y = -0.5, so 1.98 - 0.5 = 1.48.
    // -2.0 to obtain the pyramid colours directly from the vertex buffer(v_color).
    gl.uniform1f(u_whichtex, -2.0);
    modelMatrix.setTranslate(0, 1.98, -2);
    modelMatrix.rotate(currentAngle, 0, 1, 0);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    gl.drawElements(gl.TRIANGLES, pyramidCount, gl.UNSIGNED_BYTE, cubeCount); //read 18 indices, start at byte 36


    // Back wall. Each picture and its frame share one model matrix.


    // 0: blueflower.jpg
    modelMatrix.setTranslate(-4.56, 1.95, -5.88); //position picture towards left end of back wall, above the floor, in front of back wall
    modelMatrix.scale(1.04, 0.78, 1); //2.08 x 1.56 x 0 . 4:3 aspect ratio . remains flat because z = 0
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);

    // Send the picture's position and facing direction for the point light.
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);  //Transformed normal, 0 degrees= 0,0,1

    gl.uniform1f(u_whichtex, 0.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);                  // Image
    gl.uniform1f(u_whichtex, -2.0);          //switch to frame colours after drawing textured picture
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);  // Frame. read 24 indices, start at byte 54


    // 1: redflower.jpg
    modelMatrix.setTranslate(-2.12, 1.95, -5.88); //position on opposite sides
    modelMatrix.scale(1.04, 0.78, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 1.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 2: pinkflower.jpg
    modelMatrix.setTranslate(2.12, 1.95, -5.88); //position on opposite sides
    modelMatrix.scale(1.04, 0.78, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 2.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 3: yellowflower.jpg
    modelMatrix.setTranslate(4.56, 1.95, -5.88); //position towards far right
    modelMatrix.scale(1.04, 0.78, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 3.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // Left wall. A +90 degree turn points each picture toward +X.


    // 4: sky.jpg
    modelMatrix.setTranslate(-5.78, 1.95, -4.9); //position slightly in front of left wall to prevent z fighting
    modelMatrix.rotate(90, 0, 1, 0); //90degrees to face right wall
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 4.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 5: sky_cloud.jpg
    modelMatrix.setTranslate(-5.78, 1.95, -3.15); //z changes because the wall extends along the z axis
    modelMatrix.rotate(90, 0, 1, 0);
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 5.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 6: sky_roof.jpg
    modelMatrix.setTranslate(-5.78, 1.95, -1.4); //z changes more
    modelMatrix.rotate(90, 0, 1, 0);
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 6.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 7: parasol.jpg
    modelMatrix.setTranslate(-5.78, 1.95, 0.35); //parasol closest to entrance
    modelMatrix.rotate(90, 0, 1, 0);
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 7.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // Right wall. A -90 degree turn points each picture toward -X.


    // 8: orange.jpg
    modelMatrix.setTranslate(5.78, 1.95, -4.9); //turn right
    modelMatrix.rotate(-90, 0, 1, 0);  //rotate to face left
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 8.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 9: 7herbs.jpg
    modelMatrix.setTranslate(5.78, 1.95, -3.15); //z changes
    modelMatrix.rotate(-90, 0, 1, 0);
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 9.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 10: blueflower2.jpg
    modelMatrix.setTranslate(5.78, 1.95, -1.4); //z changes more
    modelMatrix.rotate(-90, 0, 1, 0);
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 10.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);


    // 11: lightblueflower.jpg
    modelMatrix.setTranslate(5.78, 1.95, 0.35); //closest to entrance 
    modelMatrix.rotate(-90, 0, 1, 0);
    modelMatrix.scale(0.74, 0.63, 1);
    mvpMatrix.set(projMatrix).multiply(viewMatrix).multiply(modelMatrix);
    gl.uniformMatrix4fv(u_MvpMatrix, false, mvpMatrix.elements);
    normalMatrix.setInverseOf(modelMatrix);
    normalMatrix.transpose();
    gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);
    gl.uniformMatrix4fv(u_NormalMatrix, false, normalMatrix.elements);
    gl.uniform1f(u_whichtex, 11.0);
    gl.drawArrays(gl.TRIANGLE_STRIP, 13, 4);
    gl.uniform1f(u_whichtex, -2.0);
    gl.drawElements(gl.TRIANGLES, 24, gl.UNSIGNED_BYTE, 54);
}
}

function initTextures(gl) {
  var texture0 = gl.createTexture();
  var texture1 = gl.createTexture();
  var texture2 = gl.createTexture();
  var texture3 = gl.createTexture();
  var texture4 = gl.createTexture();
  var texture5 = gl.createTexture();
  var texture6 = gl.createTexture();
  var texture7 = gl.createTexture();
  var texture8 = gl.createTexture();
  var texture9 = gl.createTexture();
  var texture10 = gl.createTexture();
  var texture11 = gl.createTexture();

  if (!texture0 || !texture1 || !texture2 || !texture3 ||
      !texture4 || !texture5 || !texture6 || !texture7 ||
      !texture8 || !texture9 || !texture10 || !texture11) {
    console.log('Failed to create the textures.');
    return false;
  }

  var u_Sampler0 = gl.getUniformLocation(gl.program, 'u_Sampler0');
  var u_Sampler1 = gl.getUniformLocation(gl.program, 'u_Sampler1');
  var u_Sampler2 = gl.getUniformLocation(gl.program, 'u_Sampler2');
  var u_Sampler3 = gl.getUniformLocation(gl.program, 'u_Sampler3');
  var u_Sampler4 = gl.getUniformLocation(gl.program, 'u_Sampler4');
  var u_Sampler5 = gl.getUniformLocation(gl.program, 'u_Sampler5');
  var u_Sampler6 = gl.getUniformLocation(gl.program, 'u_Sampler6');
  var u_Sampler7 = gl.getUniformLocation(gl.program, 'u_Sampler7');
  var u_Sampler8 = gl.getUniformLocation(gl.program, 'u_Sampler8');
  var u_Sampler9 = gl.getUniformLocation(gl.program, 'u_Sampler9');
  var u_Sampler10 = gl.getUniformLocation(gl.program, 'u_Sampler10');
  var u_Sampler11 = gl.getUniformLocation(gl.program, 'u_Sampler11');

  if (u_Sampler0 === null || u_Sampler1 === null ||
      u_Sampler2 === null || u_Sampler3 === null ||
      u_Sampler4 === null || u_Sampler5 === null ||
      u_Sampler6 === null || u_Sampler7 === null ||
      u_Sampler8 === null || u_Sampler9 === null ||
      u_Sampler10 === null || u_Sampler11 === null) {
    console.log('Failed to get the sampler locations.');
    return false;
  }

  var image0 = new Image();
  var image1 = new Image();
  var image2 = new Image();
  var image3 = new Image();
  var image4 = new Image();
  var image5 = new Image();
  var image6 = new Image();
  var image7 = new Image();
  var image8 = new Image();
  var image9 = new Image();
  var image10 = new Image();
  var image11 = new Image();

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
  image4.onload = function() {
    loadTexture(gl, texture4, u_Sampler4, image4, 4);
  };
  image5.onload = function() {
    loadTexture(gl, texture5, u_Sampler5, image5, 5);
  };
  image6.onload = function() {
    loadTexture(gl, texture6, u_Sampler6, image6, 6);
  };
  image7.onload = function() {
    loadTexture(gl, texture7, u_Sampler7, image7, 7);
  };
  image8.onload = function() {
    loadTexture(gl, texture8, u_Sampler8, image8, 8);
  };
  image9.onload = function() {
    loadTexture(gl, texture9, u_Sampler9, image9, 9);
  };
  image10.onload = function() {
    loadTexture(gl, texture10, u_Sampler10, image10, 10);
  };
  image11.onload = function() {
    loadTexture(gl, texture11, u_Sampler11, image11, 11);
  };

  image0.src = '../resources/blueflower.jpg';
  image1.src = '../resources/redflower.jpg';
  image2.src = '../resources/pinkflower.jpg';
  image3.src = '../resources/yellowflower.jpg';
  image4.src = '../resources/sky.jpg';
  image5.src = '../resources/sky_cloud.jpg';
  image6.src = '../resources/sky_roof.jpg';
  image7.src = '../resources/parasol.jpg';
  image8.src = '../resources/orange.jpg';
  image9.src = '../resources/7herbs.jpg';
  image10.src = '../resources/blueflower2.jpg';
  image11.src = '../resources/lightblueflower.jpg';

  return true;
}

function loadTexture(gl, texture, u_Sampler, image, texUnit) {
  gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL, 1);

  if (texUnit === 0) {
    gl.activeTexture(gl.TEXTURE0);
  } else if (texUnit === 1) {
    gl.activeTexture(gl.TEXTURE1);
  } else if (texUnit === 2) {
    gl.activeTexture(gl.TEXTURE2);
  } else if (texUnit === 3) {
    gl.activeTexture(gl.TEXTURE3);
  } else if (texUnit === 4) {
    gl.activeTexture(gl.TEXTURE4);
  } else if (texUnit === 5) {
    gl.activeTexture(gl.TEXTURE5);
  } else if (texUnit === 6) {
    gl.activeTexture(gl.TEXTURE6);
  } else if (texUnit === 7) {
    gl.activeTexture(gl.TEXTURE7);
  } else if (texUnit === 8) {
    gl.activeTexture(gl.TEXTURE8);
  } else if (texUnit === 9) {
    gl.activeTexture(gl.TEXTURE9);
  } else if (texUnit === 10) {
    gl.activeTexture(gl.TEXTURE10);
  } else if (texUnit === 11) {
    gl.activeTexture(gl.TEXTURE11);
  }

  gl.bindTexture(gl.TEXTURE_2D, texture);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
  gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
  gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGB, gl.RGB, gl.UNSIGNED_BYTE, image);
  gl.uniform1i(u_Sampler, texUnit);
}

function initVertexBuffers(gl) {
  var vertices = new Float32Array([
    // Each vertex takes eight numbers.
    // Position: x, y, z       Colour: r, g, b       Image coordinates: s, t

    // Cube. The front is the +Z side.
     1,  1,  1,   0.79, 0.84, 0.93,   0, 0, // 0: front top right
    -1,  1,  1,   0.76, 0.83, 0.91,   0, 0, // 1: front top left
    -1, -1,  1,   0.37, 0.47, 0.61,   0, 0, // 2: front bottom left
     1, -1,  1,   0.43, 0.53, 0.67,   0, 0, // 3: front bottom right
     1, -1, -1,   0.51, 0.59, 0.70,   0, 0, // 4: back bottom right
     1,  1, -1,   0.88, 0.88, 0.94,   0, 0, // 5: back top right
    -1,  1, -1,   0.82, 0.88, 0.95,   0, 0, // 6: back top left
    -1, -1, -1,   0.42, 0.52, 0.64,   0, 0, // 7: back bottom left

    // Pyramid
     0,    1,    0,     1.0, 0.95, 0.6,   0, 0, // 8: tip
     0.5, -0.5,  0.5,   1.0, 0.3,  0.2,   0, 0, // 9: base front right
    -0.5, -0.5,  0.5,   0.6, 0.2,  0.5,   0, 0, // 10: base front left
    -0.5, -0.5, -0.5,   0.3, 0.4,  0.9,   0, 0, // 11: base back left
     0.5, -0.5, -0.5,   1.0, 0.6,  0.2,   0, 0, // 12: base back right

    // Picture rectangle
    -1, -1, 0,   1, 1, 1,   0, 0, // 13: bottom left
     1, -1, 0,   1, 1, 1,   1, 0, // 14: bottom right
    -1,  1, 0,   1, 1, 1,   0, 1, // 15: top left
     1,  1, 0,   1, 1, 1,   1, 1, // 16: top right

    // Frame outer corners. The brown changes slightly from bottom to top.
    -1.10, -1.15, 0,   0.34, 0.19, 0.10,   0, 0, // 17: bottom left
     1.10, -1.15, 0,   0.36, 0.21, 0.12,   0, 0, // 18: bottom right
    -1.10,  1.15, 0,   0.58, 0.36, 0.19,   0, 0, // 19: top left
     1.10,  1.15, 0,   0.53, 0.32, 0.16,   0, 0, // 20: top right

    // Frame inner corners. Their positions match the four picture corners.
    -1, -1, 0,   0.70, 0.47, 0.27,   0, 0, // 21: bottom left
     1, -1, 0,   0.68, 0.44, 0.25,   0, 0, // 22: bottom right
    -1,  1, 0,   0.74, 0.51, 0.30,   0, 0, // 23: top left
     1,  1, 0,   0.70, 0.47, 0.27,   0, 0, // 24: top right

    // Tile joints. Each pair gives the endpoints of one line.
    // Five lines running from back to front. x = -6 to +6, z = -6 to +2, y = 0.008 to avoid z fighting
    -4, 0.008, -5.9,   1, 1, 1,   0, 0, // 25
    -4, 0.008,  2.0,   1, 1, 1,   0, 0, // 26
    
    -2, 0.008, -5.9,   1, 1, 1,   0, 0, // 27
    -2, 0.008,  2.0,   1, 1, 1,   0, 0, // 28
    
     0, 0.008, -5.9,   1, 1, 1,   0, 0, // 29
     0, 0.008,  2.0,   1, 1, 1,   0, 0, // 30
     
     2, 0.008, -5.9,   1, 1, 1,   0, 0, // 31
     2, 0.008,  2.0,   1, 1, 1,   0, 0, // 32
     
     4, 0.008, -5.9,   1, 1, 1,   0, 0, // 33
     4, 0.008,  2.0,   1, 1, 1,   0, 0, // 34

    // Three lines running from left to right.
    -5.8, 0.008, -4,   1, 1, 1,   0, 0, // 35
     5.8, 0.008, -4,   1, 1, 1,   0, 0, // 36
     
    -5.8, 0.008, -2,   1, 1, 1,   0, 0, // 37
     5.8, 0.008, -2,   1, 1, 1,   0, 0, // 38
     
    -5.8, 0.008,  0,   1, 1, 1,   0, 0, // 39
     5.8, 0.008,  0,   1, 1, 1,   0, 0  // 40
  ]);

  var indices = new Uint8Array([
    // Cube: 36 one-byte indices, bytes 0 through 35.
    0, 1, 2,  0, 2, 3, // Front
    0, 3, 4,  0, 4, 5, // Right
    0, 5, 6,  0, 6, 1, // Top
    1, 6, 7,  1, 7, 2, // Left
    7, 4, 3,  7, 3, 2, // Bottom
    4, 7, 6,  4, 6, 5, // Back

    // Pyramid: 18 one-byte indices, bytes 36 through 53.
    8, 9, 10,   // Front
    8, 10, 11,  // Left
    8, 11, 12,  // Back
    8, 12, 9,   // Right
    9, 11, 10,  // Base: first triangle
    9, 12, 11,  // Base: second triangle

    // Frame: 24 one-byte indices, bytes 54 through 77.
    // Each rail is a rectangle made from two triangles.
    17, 18, 22,  17, 22, 21, // Bottom rail
    18, 20, 24,  18, 24, 22, // Right rail
    19, 23, 24,  19, 24, 20, // Top rail
    17, 21, 23,  17, 23, 19  // Left rail
  ]);

  var vertexBuffer = gl.createBuffer();
  var indexBuffer = gl.createBuffer();
  if (!vertexBuffer || !indexBuffer) return -1;

  gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

  var FSIZE = vertices.BYTES_PER_ELEMENT;
  var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
  var a_Color = gl.getAttribLocation(gl.program, 'a_Color');
  var a_TexCoord = gl.getAttribLocation(gl.program, 'a_TexCoord');

  if (a_Position < 0 || a_Color < 0 || a_TexCoord < 0) return -1;

  gl.vertexAttribPointer(a_Position, 3, gl.FLOAT, false, FSIZE * 8, 0);
  gl.enableVertexAttribArray(a_Position);

  gl.vertexAttribPointer(a_Color, 3, gl.FLOAT, false, FSIZE * 8, FSIZE * 3);
  gl.enableVertexAttribArray(a_Color);

  gl.vertexAttribPointer(a_TexCoord, 2, gl.FLOAT, false, FSIZE * 8, FSIZE * 6);
  gl.enableVertexAttribArray(a_TexCoord);

  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, indexBuffer);
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, indices, gl.STATIC_DRAW);

  return indices.length;
}


//scale = desired dimension / original dimension. mostly 2
//center = (minimum + maximum)/ 2