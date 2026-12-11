//Lab2_1: 

//initialize shaders
var VSHADER_SOURCE =
	'attribute vec4 a_Position;\n' +
	'uniform mat4 u_ModelMatrix;\n' +
	'void main() {\n' +
	' gl_Position = u_ModelMatrix * a_Position;\n' +
	'}\n';

var FSHADER_SOURCE =
	'precision mediump float;\n' +
	'uniform vec4 u_FragColor;\n' +
	'void main() {\n' +
	' gl_FragColor = u_FragColor;\n' +
	'}\n';

var levels = 3; //one square and one diamond per level
var rotating = false; //rotation starts stopped
var ANGLE_STEP = 45.0; //rotation speed in degrees per second
var g_last = Date.now(); //store time for animation

function main(){
	var canvas = document.getElementById('webgl'); //get canvas from html
	var gl = getWebGLContext(canvas); //get webgl context

	if(!gl){
		console.log('Failed to get WebGL context');
		return;
	}

	if(!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)){
		console.log('Failed to initialize shaders');
		return;
	}

	var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
	var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');
	var u_ModelMatrix = gl.getUniformLocation(gl.program, 'u_ModelMatrix');

	if(a_Position < 0 || !u_FragColor || !u_ModelMatrix){
		console.log('Failed to get shader locations');
		return;
	}

	var vertexBuffer = gl.createBuffer(); //create buffer

	if(!vertexBuffer){
		console.log('Failed to create buffer');
		return;
	}

	gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer); //select the buffer
	gl.clearColor(1.0, 1.0, 1.0, 1.0); //set screen to white

	var currentAngle = 0.0; //starting rotation angle
	var modelMatrix = new Matrix4(); //create transformation matrix

	document.onkeydown = function(ev){
		keydown(ev); //handle keyboard input
	};

	//animation loop
	var tick = function(){
		currentAngle = animate(currentAngle); //update angle

		draw(gl, a_Position, u_FragColor, u_ModelMatrix,
			modelMatrix, currentAngle);

		requestAnimationFrame(tick); //request another frame
	};

	tick(); //start drawing
}

function keydown(ev){
	if(ev.keyCode == 38){ //Up arrow
		ev.preventDefault(); //stop the page from scrolling

		if(levels < 6){
			levels = levels + 1;
		}
	}
	else if(ev.keyCode == 40){ //Down arrow
		ev.preventDefault();

		if(levels > 1){
			levels = levels - 1;
		}
	}
	else if(ev.keyCode == 82){ //R
		if(rotating == false){
			rotating = true;
		}
		else{
			rotating = false;
		}
	}
}

function animate(angle){
	var now = Date.now(); //get current time
	var elapsed = now - g_last; //elapsed time in milliseconds
	g_last = now; //save time for next frame

	if(rotating == true){
		angle = angle + ANGLE_STEP * elapsed / 1000.0;
	}

	return angle % 360; //keep angle below 360 degrees
}

function draw(gl, a_Position, u_FragColor, u_ModelMatrix,
	modelMatrix, currentAngle){

	modelMatrix.setRotate(currentAngle, 0, 0, 1); //rotate around Z

	//send matrix to vertex shader
	gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);

	gl.clear(gl.COLOR_BUFFER_BIT); //clear previous frame

	drawSquares(gl, a_Position, u_FragColor);
}

function drawSquares(gl, a_Position, u_FragColor){
	var size = 0.65; //half the width of the outer square

	for(var i = 0; i < levels; i++){
		var squarePoints = [
			-size,  size, //A top left
			 size,  size, //B top right
			 size, -size, //C bottom right
			-size, -size  //D bottom left
		];

		drawShape(
			gl,
			a_Position,
			u_FragColor,
			gl.LINE_LOOP,
			squarePoints,
			0.0, 0.0, 0.0
		);

		var diamondPoints = [
			 0.0,   size, //A top midpoint
			 size,  0.0, //B right midpoint
			 0.0,  -size, //C bottom midpoint
			-size,  0.0  //D left midpoint
		];

		drawShape(
			gl,
			a_Position,
			u_FragColor,
			gl.LINE_LOOP,
			diamondPoints,
			0.1, 0.3, 0.8
		);

		size = size / 2; //next square fits inside this diamond
	}
}

//helper
function drawShape(gl, a_Position, u_FragColor, mode,
	points, red, green, blue){

	var vertices = new Float32Array(points); //array of floats
	var vertexCount = vertices.length / 2; //two numbers per vertex

	gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW); //copy points into buffer

	gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, 0, 0);
	gl.enableVertexAttribArray(a_Position); //activate a_Position

	gl.uniform4f(u_FragColor, red, green, blue, 1.0); //set colour
	gl.drawArrays(mode, 0, vertexCount); //draw
}