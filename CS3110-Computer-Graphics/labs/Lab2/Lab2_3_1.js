//Lab2_3_1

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

var levels = 2; //0 draws the base triangle
var rotating = false;
var ANGLE_STEP = 45.0; //degrees per second
var g_last = Date.now(); //time for animation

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

	//animation loop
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

		if(levels < 6){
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

	drawSierpinski(gl, a_Position, u_FragColor);
}

function drawSierpinski(gl, a_Position, u_FragColor){
	//equilateral triangle with side length 1.5
	var height = Math.sqrt(3) * 1.5 / 2;

	var a = [0.0, 2 * height / 3]; //A top
	var b = [-0.75, -height / 3];  //B bottom left
	var c = [0.75, -height / 3];   //C bottom right

	var points = [];

	divideTriangle(a, b, c, levels, points);

	var colours;

	if(levels == 0){
		colours = [
			[0.32, 0.34, 0.36] //base triangle: grey
		];
	}
	else if(levels == 1){
		colours = [
			[0.17, 0.30, 0.50], //top: blue
			[0.48, 0.12, 0.04], //bottom left: red
			[0.17, 0.34, 0.12]  //bottom right: green
		];
	}
	else{
		colours = [
			//top group
			[0.17, 0.30, 0.50], //top: dark blue
			[0.18, 0.38, 0.74], //bottom left: medium blue
			[0.40, 0.63, 0.94], //bottom right: light blue

			//bottom left group
			[0.86, 0.38, 0.34], //top: light red
			[0.48, 0.12, 0.04], //bottom left: dark red
			[0.72, 0.20, 0.10], //bottom right: medium red

			//bottom right group
			[0.25, 0.52, 0.20], //top: medium green
			[0.50, 0.74, 0.31], //bottom left: light green
			[0.17, 0.34, 0.12]  //bottom right: dark green
		];
	}

	//each triangle contains six numbers: three x,y pairs
	for(var i = 0; i < points.length; i = i + 6){
		var trianglePoints = [
			points[i],     points[i + 1], //A
			points[i + 2], points[i + 3], //B
			points[i + 4], points[i + 5]  //C
		];

		var triangleNumber = i / 6;

		//repeat colours for iterations above 2
		var colourNumber = triangleNumber % colours.length;
		var colour = colours[colourNumber];

		drawShape(
			gl,
			a_Position,
			u_FragColor,
			gl.TRIANGLES,
			trianglePoints,
			colour[0], colour[1], colour[2]
		);
	}
}

function divideTriangle(a, b, c, level, points){
	if(level == 0){ //stop subdividing and store this triangle
		points.push(
			a[0], a[1],
			b[0], b[1],
			c[0], c[1]
		);

		return;
	}

	//find midpoint of each side
	var ab = [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2];
	var ac = [(a[0] + c[0]) / 2, (a[1] + c[1]) / 2];
	var bc = [(b[0] + c[0]) / 2, (b[1] + c[1]) / 2];

	divideTriangle(a, ab, ac, level - 1, points); //top
	divideTriangle(ab, b, bc, level - 1, points); //bottom left
	divideTriangle(ac, bc, c, level - 1, points); //bottom right

	//leave middle triangle empty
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