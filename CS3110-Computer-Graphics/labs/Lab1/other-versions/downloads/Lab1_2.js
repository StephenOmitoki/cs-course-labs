// Vertex shader program
var VSHADER_SOURCE = `
    attribute vec4 a_Position;
    void main() {
        gl_Position = a_Position;
        gl_PointSize = 4.0;  // Slightly smaller point size
    }
`;

// Fragment shader program
var FSHADER_SOURCE = `
    precision mediump float;
    uniform vec4 u_FragColor;
    void main() {
        gl_FragColor = u_FragColor;
    }
`;

// Adjusted line points for smaller size
const point1 = { x: 0.1, y: 0.5 };
const point2 = { x: 0.6, y: 0.5 };

function main() {
    var canvas = document.getElementById('webgl');
    var gl = getWebGLContext(canvas);
    if (!gl) {
        console.log('Failed to get the rendering context for WebGL');
        return;
    }

    if (!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
        console.log('Failed to initialize shaders.');
        return;
    }

    gl.clearColor(1.0, 1.0, 1.0, 1.0);
    gl.clear(gl.COLOR_BUFFER_BIT);

    drawbox(gl);
    drawZ(gl);
    drawLines(gl);
    drawTriangles(gl);
    drawTriangles2(gl);
    drawCircle(gl);
}

function drawbox(gl) {
    var vertices = new Float32Array([
        // Smaller box margins
        -0.6, 0.6,  
        0.6, 0.6,
        0.6, -0.6,
        -0.6, -0.6
    ]);

    var n = 4;  // Number of vertices

    var vertex_Buffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertex_Buffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 0.0, 0.0, 0.0, 1.0);  

    gl.drawArrays(gl.LINE_LOOP, 0, n);
}

function drawZ(gl) {
    var vertices = new Float32Array([
        // Smaller Z shape
        -0.5, 0.5,
        -0.2, 0.5,
        -0.5, 0.2,
        -0.2, 0.2
    ]);

    var n = 4;  // Number of vertices

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 1.0, 0.0, 1.0, 1.0);  

    gl.drawArrays(gl.LINE_STRIP, 0, n);
}

function drawLines(gl) {
    var vertices = new Float32Array([
       
       // point1.x, point1.y,
       // point2.x, point2.y,
        point1.x, - 0.04 + point1.y,
        point2.x, - 0.04 + point2.y,
        point1.x, - 0.08 + point1.y,
        point2.x, - 0.08 + point2.y,
        point1.x, - 0.12 + point1.y,
        point2.x, - 0.12 + point2.y,
        point1.x, - 0.16 + point1.y,
        point2.x, - 0.16 + point2.y
    ]);

    var n = 10;  // Number of vertices

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 0.0, 0.0, 1.0, 1.0);  

    gl.drawArrays(gl.LINES, 0, n);
}

function drawTriangles(gl) {
    var vertices = new Float32Array([
        0.08 + point1.x, -0.16 + point1.y,  // Adjusted smaller triangle vertices
        0.04 + point1.x, -0.25 + point1.y,
        0.13 + point1.x, -0.25 + point1.y,
        -0.08 + point2.x, -0.16 + point2.y,
        -0.04 + point2.x, -0.25 + point2.y,
        -0.13 + point2.x, -0.25 + point2.y
    ]);

    var n = 6;  // Number of vertices

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 1.0, 1.0, 0.0, 1.0);

    gl.drawArrays(gl.TRIANGLES, 0, n);
}

function drawTriangles2(gl) {
    var vertices = new Float32Array([
        // Smaller second set of triangles
        0.04 + point1.x, -0.6 + point1.y,
        -0.04 + point2.x, -0.6 + point2.y,
        0.2 + point1.x, -0.75 + point1.y,
        0.04 + point1.x, -0.6 + point1.y,
        0.2 + point1.x, -0.75 + point1.y,
        0.04 + point1.x, -0.9 + point1.y,
        -0.04 + point2.x, -0.6 + point2.y,
        0.2 + point1.x, -0.75 + point1.y,
        -0.04 + point2.x, -0.9 + point2.y
    ]);

    var n = 9;  // Number of vertices

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 0.0, 0.5, 0.0, 1.0);

    gl.drawArrays(gl.TRIANGLE_STRIP, 0, n);
}

function drawCircle(gl) {
    function makeCircleVertices(centerX, centerY, radius, vertexCount) {
        var circleData = [];
        for (var i = 0; i <= vertexCount; i++) {
            var angle = i / vertexCount * 2 * Math.PI;
            circleData.push(centerX + radius * Math.cos(angle));
            circleData.push(centerY + radius * Math.sin(angle));
        }
        return new Float32Array(circleData);
    }

    // Smaller circle radius and adjusted position
    var vertices = makeCircleVertices(-0.3, -0.3, 0.2, 32);

    var vertexBuffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer);
    gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW);

    var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
    gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
    gl.enableVertexAttribArray(a_Position);

    var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
    gl.uniform4f(u_FragColor, 0.0, 0.0, 0.0, 1.0);  // Black color

    gl.drawArrays(gl.TRIANGLE_FAN, 0, vertices.length / 2);
}
