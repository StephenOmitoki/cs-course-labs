/* Note for inbuilt functions like drawarray this is the format 
gl.drawArrays(mode, first, count);

Parameters:
mode: Specifies the kind of primitives to render. Common values include:

gl.POINTS: Renders points.
gl.LINES: Renders lines (pairs of vertices form a line).
gl.LINE_STRIP: Renders a continuous line through the vertices.
gl.TRIANGLES: Renders triangles (groups of 3 vertices form a triangle).
gl.TRIANGLE_STRIP or gl.TRIANGLE_FAN: Renders connected triangles.
first: The starting index in the array of vertices. Usually 0 unless you want to skip some vertices.

count: The number of vertices to process.
*/

// Vertex shader program
var VSHADER_SOURCE = 
  'attribute vec4 a_Position;\n' + 
  'void main() {\n' +
  '  gl_Position = a_Position;\n' +
  '  gl_PointSize = 10.0;\n' +  // Set point size to 10.0
  '}\n'; 

// Fragment shader program
var FSHADER_SOURCE = 
  'precision mediump float;\n' +  // Add precision for WebGL
  'uniform vec4 u_FragColor;\n' + // Declare uniform color
  'void main() {\n' +
  '  gl_FragColor = u_FragColor;\n' +  // Use the uniform color
  '}\n';

function main() {
  // Retrieve <canvas> element
  var canvas = document.getElementById('webgl');

  // Get the rendering context for WebGL
  var gl = canvas.getContext('webgl');
  if (!gl) {
    console.log('Failed to get the rendering context for WebGL');
    return;
  }

  // Initialize shaders
  if (!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
    console.log('Failed to initialize shaders.');
    return;
  }

  // Set the color of the canvas to black
  gl.clearColor(0.0, 0.0, 0.0, 1.0);  // Black canvas, Step 2 change color th canvas is invisible by default
  gl.clear(gl.COLOR_BUFFER_BIT);      // Clear canvas with the specified color

  // Draw points, lines, line strips, and line loops
  drawPoints(gl);       
  drawLines(gl);         
  drawLineStrip(gl);     
  drawLineLoop(gl);      
  drawTriangles(gl);
  drawTriangleStrip(gl);
    drawTriangleFan(gl);
    
}

// Function to draw points
function drawPoints(gl) {
  /* if we were asked to do it with mouse click inputs 
    // Create an array to store clicked points
  var points = [];
  
  // Add mouse click event listener to canvas
  canvas.onmousedown = function(ev) { 
    // Get canvas bounds
    var rect = canvas.getBoundingClientRect();
    
    // Convert mouse coordinates to WebGL coordinates:
    // x = ((x - rect.left) - canvas.width/2)/(canvas.width/2);
    // y = (canvas.height/2 - (y - rect.top))/(canvas.height/2);
    var x = ((ev.clientX - rect.left) - canvas.width/2)/(canvas.width/2);
    var y = (canvas.height/2 - (ev.clientY - rect.top))/(canvas.height/2);
    
    // Add the point to our array
    points.push(x);
    points.push(y);

    // Create Float32Array from points
    var vertices = new Float32Array(points);
    
    // Number of points (2 coordinates per point)
    var n = points.length/2;  

    // Create and bind buffer
    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    // Get and enable attribute
    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    // Set color
    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 1.0, 0.0, 0.0, 1.0);  // Red color

    // Clear canvas and redraw all points
    gl.clear(gl.COLOR_BUFFER_BIT);
    gl.drawArrays(gl.POINTS, 0, n);
  };*/
  var vertices = new Float32Array([
    -0.2,  0.9,   // Point 0 (top)
    -0.3,  0.74,  // Point 1 (left top)
    -0.2,  0.58,  // Point 2 (left middle)
    0.02,  0.52,  // Point 3 (center)
    0.15,  0.68,  // Point 4 (right top)
    0.05,  0.85   // Point 5 (right bottom)
  ]);

  var n = 6;  // The number of vertices
/*Initialize Buffers: Create and bind a vertex buffer to hold 
your vertex data (like positions).
*/
  var vertexBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

  /*Specify Shader Attributes: Link the vertex buffer to the \
  a_Position attribute in the vertex shader.
  */
  var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
  gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
  gl.enableVertexAttribArray(a_Position);

  // Set the color to red for points
  var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
  gl.uniform4f(u_FragColor, 1.0, 0.0, 0.0, 1.0);  // Red color

  // Draw the points
  gl.drawArrays(gl.POINTS, 0, n);
}

// Function to draw lines
function drawLines(gl) {
  var vertices = new Float32Array([
    -0.79, 0.20,   // V0 (left)
    -0.89, 0.04,   // V1 (left-bottom)
    -0.79, -0.12,  // V2 (bottom-left)
    -0.60, -0.19,  // V3 (bottom-right)
    -0.50, 0.03,   // V4 (right-bottom)
    -0.60, 0.17    // V5 (right)
  ]);

  var n = 6;  // The number of vertices

  var vertexBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

  var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
  gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
  gl.enableVertexAttribArray(a_Position);

  // Set the color to red for lines
  var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
  gl.uniform4f(u_FragColor, 1.0, 0.0, 0.0, 1.0);  // Red color

  // Draw the lines
  gl.drawArrays(gl.LINES, 0, n);
}

// Function to draw a line strip
function drawLineStrip(gl) {
  var middle = { x: 0.6, y: 0.0 }; // Adjusted coordinates to move further to the right
  
  var vertices = new Float32Array([
    -0.79 + middle.x, 0.20 + middle.y,   // V0 (start from where lines are but further right)
    -0.89 + middle.x, 0.04 + middle.y,   // V1
    -0.79 + middle.x, -0.12 + middle.y,  // V2
    -0.60 + middle.x, -0.19 + middle.y,  // V3
    -0.50 + middle.x, 0.03 + middle.y,   // V4
    -0.60 + middle.x, 0.17 + middle.y    // V5
  ]);

  var n = 6;

  var vertexBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

  var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
  gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
  gl.enableVertexAttribArray(a_Position);

  var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
  gl.uniform4f(u_FragColor, 1.0, 0.0, 0.0, 1.0);  // White color for the line strip

  gl.drawArrays(gl.LINE_STRIP, 0, n);
}

// Function to draw a line loop
function drawLineLoop(gl) {
  var middle = { x: 1.2, y: 0.0 }; // Further right with same gap as between lines and line strip
  
  var vertices = new Float32Array([
    -0.79 + middle.x, 0.20 + middle.y,   // V0
    -0.89 + middle.x, 0.04 + middle.y,   // V1
    -0.79 + middle.x, -0.12 + middle.y,  // V2
    -0.60 + middle.x, -0.19 + middle.y,  // V3
    -0.50 + middle.x, 0.03 + middle.y,   // V4
    -0.60 + middle.x, 0.17 + middle.y    // V5
  ]);

  var n = 6;

  var vertexBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

  var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
  gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
  gl.enableVertexAttribArray(a_Position);

  var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
  gl.uniform4f(u_FragColor, 1.0, 0.0, 0.0, 1.0);  // Yellow color for the line loop

  gl.drawArrays(gl.LINE_LOOP, 0, n);
}

function drawTriangles(gl) {
    var bottomLeft = { x: -0.7, y: -1.2};  // Adjust y value to move triangles lower
    var vertices = new Float32Array([
        -0.13 + bottomLeft.x, 0.86 + bottomLeft.y,  // V0
        -0.23 + bottomLeft.x, 0.7 + bottomLeft.y,   // V1
        -0.13 + bottomLeft.x, 0.54 + bottomLeft.y,  // V2
        0.06 + bottomLeft.x, 0.47 + bottomLeft.y,   // V3
        0.16 + bottomLeft.x, 0.69 + bottomLeft.y,   // V4
        0.06 + bottomLeft.x, 0.83 + bottomLeft.y    // V5
    ]);
    var n = 6;  // The number of vertices

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 0.0, 1.0, 0.0, 1.0);  // Green color

    gl.drawArrays(gl.TRIANGLES, 0, n);
}
function drawTriangleStrip(gl) {
    var bottomMiddle = { x: -0.0, y: -1.2 };  // Move further down the y-axis

    var vertices = new Float32Array([
        -0.13 + bottomMiddle.x, 0.86 + bottomMiddle.y,  // V0
        -0.23 + bottomMiddle.x, 0.7 + bottomMiddle.y,   // V1
        0.06 + bottomMiddle.x, 0.83 + bottomMiddle.y,   // V2
        -0.13 + bottomMiddle.x, 0.54 + bottomMiddle.y,  // V3
        0.16 + bottomMiddle.x, 0.69 + bottomMiddle.y,   // V4
        0.06 + bottomMiddle.x, 0.47 + bottomMiddle.y    // V5
    ]);

    var n = 6;  // The number of vertices

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 0.0, 1.0, 0.0, 1.0);  // Green color

    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);
}



function drawTriangleFan(gl) {
    var bottomRight = { x: 0.6, y: -1.2 };  // Move the triangle fan to the right and down the y-axis

    var vertices = new Float32Array([
        -0.13 + bottomRight.x, 0.86 + bottomRight.y,  // V0 (Center of the fan)
        -0.23 + bottomRight.x, 0.7 + bottomRight.y,   // V1
        -0.13 + bottomRight.x, 0.54 + bottomRight.y,  // V2
        0.06 + bottomRight.x, 0.47 + bottomRight.y,   // V3
        0.16 + bottomRight.x, 0.69 + bottomRight.y,   // V4
        0.06 + bottomRight.x, 0.83 + bottomRight.y    // V5
    ]);

    var n = 6;  // The number of vertices

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 0.0, 1.0, 0.0, 1.0);  // Green color

    gl.drawArrays(gl.TRIANGLE_FAN, 0, n);
}


// Initialize shaders function
function initShaders(gl, vshader, fshader) {
  var program = gl.createProgram();
  var vertexShader = loadShader(gl, gl.VERTEX_SHADER, vshader);
  var fragmentShader = loadShader(gl, gl.FRAGMENT_SHADER, fshader);

  if (!vertexShader || !fragmentShader) return false;

  gl.attachShader(program, vertexShader);
  gl.attachShader(program, fragmentShader);
  gl.linkProgram(program);

  if (!gl.getProgramParameter(program, gl.LINK_STATUS)) {
    console.log('Failed to link program: ' + gl.getProgramInfoLog(program));
    return false;
  }

  gl.useProgram(program);
  gl.program = program;

  return true;
}


// Load shader utility function
function loadShader(gl, type, source) {
  var shader = gl.createShader(type);
  gl.shaderSource(shader, source);
  gl.compileShader(shader);

  if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) {
    console.log('Failed to compile shader: ' + gl.getShaderInfoLog(shader));
    gl.deleteShader(shader);
    return null;
  }

  return shader;
}
