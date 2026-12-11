//Lab2_2

//initialize shaders
var VSHADER_SOURCE =
	'attribute vec4 a_Position;\n' +
	'attribute vec4 a_Color;\n' +
	'uniform mat4 u_ModelMatrix;\n' +
	'varying vec4 v_Color;\n' +
	'void main() {\n' +
	' gl_Position = u_ModelMatrix * a_Position;\n' +
	' v_Color = a_Color;\n' + //pass colour to fragment shader
	'}\n';

var FSHADER_SOURCE =
	'precision mediump float;\n' +
	'varying vec4 v_Color;\n' +
	'void main() {\n' +
	' gl_FragColor = v_Color;\n' +
	'}\n';

var revolutions = 3; //number of complete spiral turns
var rotating = false; //rotation starts stopped
var ANGLE_STEP = 45.0; //rotation speed in degrees per second
var g_last = Date.now(); //store time for textbook animation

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
	var a_Color = gl.getAttribLocation(gl.program, 'a_Color');
	var u_ModelMatrix = gl.getUniformLocation(gl.program, 'u_ModelMatrix');

	if(a_Position < 0 || a_Color < 0 || !u_ModelMatrix){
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

		draw(gl, a_Position, a_Color, u_ModelMatrix,
			modelMatrix, currentAngle);

		requestAnimationFrame(tick); //request another frame
	};

	tick(); //start drawing
}

function keydown(ev){
	if(ev.keyCode == 38){ //Up arrow
		ev.preventDefault(); //stop the page from scrolling

		if(revolutions < 10){
			revolutions = revolutions + 1;
		}
	}
	else if(ev.keyCode == 40){ //Down arrow
		ev.preventDefault();

		if(revolutions > 1){
			revolutions = revolutions - 1;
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

function draw(gl, a_Position, a_Color, u_ModelMatrix,
	modelMatrix, currentAngle){

	modelMatrix.setRotate(currentAngle, 0, 1, 0); //rotate around Y

	//send matrix to vertex shader
	gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);

	gl.clear(gl.COLOR_BUFFER_BIT); //clear previous frame

	drawSpiral(gl, a_Position, a_Color);
}

function drawSpiral(gl, a_Position, a_Color){
	var verticesColors = [];
	var steps = revolutions * 100; //100 line segments per revolution

	for(var i = 0; i <= steps; i++){
		var t = i / steps; //0 at centre, 1 at edge

		var angle = t * revolutions * 2 * Math.PI; //angle in radians
		var radius = t * 0.85; //radius increases towards edge

		var x = radius * Math.cos(angle);
		var y = radius * Math.sin(angle);

		var red = 0.05 + t * 0.05;
		var green = 0.10 + t * 0.25;
		var blue = 0.15 + t * 0.70; //gradually change from dark to blue

		verticesColors.push(x, y, red, green, blue);
	}

	drawShape(
		gl,
		a_Position,
		a_Color,
		gl.LINE_STRIP,
		verticesColors
	);
}

//helper: each vertex contains x, y, red, green and blue
function drawShape(gl, a_Position, a_Color, mode, verticesColors){
	var vertices = new Float32Array(verticesColors); //array of floats
	var vertexCount = vertices.length / 5; //five numbers per vertex
	var FSIZE = vertices.BYTES_PER_ELEMENT; //bytes used by one float

	gl.bufferData(gl.ARRAY_BUFFER, vertices, gl.STATIC_DRAW); //copy data into buffer

	//read x and y from each vertex
	gl.vertexAttribPointer(a_Position, 2, gl.FLOAT, false, FSIZE * 5, 0);
	gl.enableVertexAttribArray(a_Position);

	//skip x and y, then read red, green and blue
	gl.vertexAttribPointer(a_Color, 3, gl.FLOAT, false, FSIZE * 5, FSIZE * 2);
	gl.enableVertexAttribArray(a_Color);

	gl.drawArrays(mode, 0, vertexCount); //draw
}