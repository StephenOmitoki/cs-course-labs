//Lab2_3_2: coloured two-dimensional Menger sponge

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

var levels = 2; //0 draws the base square
var rotating = false;
var ANGLE_STEP = 45.0; //degrees per second
var g_last = Date.now(); //time for textbook animation

//colours for a 3 by 3 arrangement
var colours = [
	[0.22, 0.12, 0.29], //top left: purple
	[0.32, 0.34, 0.36], //top middle: grey
	[0.06, 0.14, 0.29], //top right: blue

	[0.32, 0.34, 0.36], //middle left: grey
	[1.00, 1.00, 1.00], //centre: unused
	[0.32, 0.34, 0.36], //middle right: grey

	[0.30, 0.07, 0.04], //bottom left: red
	[0.32, 0.34, 0.36], //bottom middle: grey
	[0.10, 0.24, 0.07]  //bottom right: green
];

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

	gl.bindBuffer(gl.ARRAY_BUFFER, vertexBuffer); //select buffer
	gl.clearColor(1.0, 1.0, 1.0, 1.0); //set screen to white

	var currentAngle = 0.0;
	var modelMatrix = new Matrix4(); //create transformation matrix

	document.onkeydown = function(ev){
		keydown(ev);
	};

	//textbook animation loop
	var tick = function(){
		currentAngle = animate(currentAngle);

		draw(
			gl,
			a_Position,
			u_FragColor,
			u_ModelMatrix,
			modelMatrix,
			currentAngle
		);

		requestAnimationFrame(tick); //request another frame
	};

	tick();
}

function keydown(ev){
	if(ev.keyCode == 38){ //Up arrow
		ev.preventDefault(); //stop page from scrolling

		if(levels < 3){
			levels = levels + 1;
		}
	}
	else if(ev.keyCode == 40){ //Down arrow
		ev.preventDefault();

		if(levels > 0){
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
	var now = Date.now(); //current time
	var elapsed = now - g_last; //elapsed milliseconds
	g_last = now;

	if(rotating == true){
		angle = angle + ANGLE_STEP * elapsed / 1000.0;
	}

	return angle % 360;
}

function draw(gl, a_Position, u_FragColor, u_ModelMatrix,
	modelMatrix, currentAngle){

	modelMatrix.setRotate(currentAngle, 1, 0, 0); //rotate around X

	//send matrix to vertex shader
	gl.uniformMatrix4fv(u_ModelMatrix, false, modelMatrix.elements);

	gl.clear(gl.COLOR_BUFFER_BIT); //clear previous frame

	drawMenger(gl, a_Position, u_FragColor);
}

function drawMenger(gl, a_Position, u_FragColor){
	divideSquare(
		gl,
		a_Position,
		u_FragColor,
		-0.75, //left edge
		 0.75, //top edge
		 1.50, //side length
		levels,
		0.32, 0.34, 0.36 //base square: grey
	);
}

function divideSquare(gl, a_Position, u_FragColor,
	x, y, size, level, red, green, blue){

	if(level == 0){ //stop subdividing and draw this square
		var points = [
			x,        y,        //A top left
			x,        y - size, //B bottom left
			x + size, y,        //C top right
			x + size, y - size  //D bottom right
		];

		drawShape(
			gl,
			a_Position,
			u_FragColor,
			gl.TRIANGLE_STRIP,
			points,
			red, green, blue
		);

		return;
	}

	var smallSize = size / 3; //each smaller square has one-third side length

	for(var row = 0; row < 3; row++){
		for(var column = 0; column < 3; column++){

			//skip centre square
			if(row != 1 || column != 1){
				var smallX = x + column * smallSize;
				var smallY = y - row * smallSize;

				var colourNumber = row * 3 + column;
				var colour = colours[colourNumber];

				divideSquare(
					gl,
					a_Position,
					u_FragColor,
					smallX,
					smallY,
					smallSize,
					level - 1,
					colour[0], colour[1], colour[2]
				);
			}
		}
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