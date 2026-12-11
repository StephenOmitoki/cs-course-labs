//Lab1_1: 

//initialize shaders
var VSHADER_SOURCE =
	'attribute vec4 a_Position;\n' +
	'void main() {\n' +
	' gl_Position = a_Position; \n' +
	' gl_PointSize = 8.0;\n' +
	'}\n';
var FSHADER_SOURCE =
	'precision mediump float;\n' +
	'uniform vec4 u_FragColor;\n' +
	'void main() {\n' +
	' gl_FragColor = u_FragColor;\n' +
	'}\n';
	
function main(){
	var canvas = document.getElementById('webgl'); //get canvas from html
	var gl = getWebGLContext(canvas);              //get webgl context from canvas
	
	if(!gl) {
		console.log('Failed to get WebGL context');  //initialize context
		return;
	}
	
	if(!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
		console.log('Failed to initialize shaders');              //initialize shadeers
		return;
		
	}
	
	var a_Position = gl.getAttribLocation(gl.program, 'a_Position');        //get vertex location and store it in gl program
	var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');     //get color location and store it in gl program
	
	gl.clearColor(1.0, 1.0, 1.0, 1.0); //set screen to white
	gl.clear(gl.COLOR_BUFFER_BIT); //do the clear
	
	drawGrid(gl, a_Position, u_FragColor);
	
	var points = [
    -0.7,  0.5,  // V0 //upper left
    -0.9,  0.0,  // V1 //far left, vertically centered
    -0.7, -0.5,  // V2 //lower left
     0.3, -0.5,  // V3 //lower right
     0.7,  0.0,  // V4 //farther right, vertically centered
     0.3,  0.5   // V5 //upper right*
];

drawShape(gl, a_Position, u_FragColor,
          gl.LINE_LOOP, points, 0.0, 0.0, 0.0); //black lines
	
}	

function drawShape(gl, a_Position, u_FragColor, mode, points, red, green, blue){
	var vertices = new Float32Array(points); //parse points as an array of floats
	var vertexCount = vertices.length / 2; //Two numbers (x,y) per vertex.
	
	var vertexBuffer = gl.createBuffer(); //create buffer
	gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer); //select the buffer
	gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW); //copy points into buffer
	
	gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0,0);  //read points from a position, size==2, floats,0stride,0offset
	gl.enableVertexAttribArray(a_Position); //activate a_Position
	
	gl.uniform4f(u_FragColor, red, green, blue, 1.0); //uniform colour in shader
	gl.drawArrays(mode, 0, vertexCount); //draw
}


function drawGrid(gl, a_Position, u_FragColor){

	var gridPoints = [];

	//vertical lines
	for(var x = -1.0; x <= 1.0; x += 0.2){

		gridPoints.push(x);
		gridPoints.push(-1.0);

		gridPoints.push(x);
		gridPoints.push(1.0);
	}


	//horizontal lines
	for(var y = -1.0; y <= 1.0; y += 0.2){

		gridPoints.push(-1.0);
		gridPoints.push(y);

		gridPoints.push(1.0);
		gridPoints.push(y);
	}


	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.LINES,
		gridPoints,
		0.8, 0.8, 0.8
	);
}
