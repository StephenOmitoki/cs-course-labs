//Lab1_1: 

//initialize shaders
var VSHADER_SOURCE =
	'attribute vec4 a_Position;\n' +
	'void main() {\n' +
	' gl_Position = a_Position; \n' +
	' gl_PointSize = 3.3;\n' +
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
	
	//var points = [
    //-0.7,  0.5,  // V0 //upper left
   // -0.9,  0.0,  // V1 //far left, vertically centered
  //  -0.7, -0.5,  // V2 //lower left
 //    0.3, -0.5,  // V3 //lower right
  ////   0.7,  0.0,  // V4 //farther right, vertically centered
    // 0.3,  0.5   // V5 //upper right*
//];

    drawPoints(gl, a_Position, u_FragColor);

	drawLines(gl, a_Position, u_FragColor);

	drawLineStrip(gl, a_Position, u_FragColor);

	drawLineLoop(gl, a_Position, u_FragColor);

	drawTriangles(gl, a_Position, u_FragColor);

	drawTriangleStrip(gl, a_Position, u_FragColor);

	drawTriangleFan(gl, a_Position, u_FragColor);
		
	
}	

function drawPoints(gl, a_Position, u_FragColor){
var points = [
	-0.10, 0.90, //V0
	-0.25, 0.72, //V1
	-0.10, 0.55, //V2
	0.15, 0.45,  //V3
	0.25, 0.72,  //V4
	0.15, 0.80   //V5
	
];

drawShape(gl, a_Position, u_FragColor, gl.POINTS, points, 0.0,0.0,0.0)


}

function drawLines(gl, a_Position, u_FragColor){
	var points = [
		-0.80, 0.25,  //V0
		-0.90, 0.05,  //V1
		
		-0.80, -0.15, //V2
		-0.60, -0.28, //V3
		
		-0.45, 0.20, //V4
		-0.35, 0.00  //V5
			
	];
	
	drawShape(gl, a_Position, u_FragColor, gl.POINTS, points, 0.0,0.0,0.0)
	drawShape(gl, a_Position, u_FragColor, gl.LINES, points, 0.0,0.0,0.0)
}

function drawLineStrip(gl, a_Position, u_FragColor){
		var points = [
			-0.10, 0.25, //V0
			-0.20, 0.05, //V1
			-0.10, -0.15, //V2
			0.10, -0.28, //V3
			0.20, 0.00, //V4
			0.10, 0.20 //V5
			
		];
		
		drawShape(gl, a_Position, u_FragColor, gl.POINTS, points, 0.0,0.0,0.0)
	    drawShape(gl, a_Position, u_FragColor, gl.LINE_STRIP, points, 0.0,0.0,0.0)
	
}

function drawLineLoop(gl, a_Position, u_FragColor){
		var points = [
			0.55, 0.25, //V0
			0.45, 0.05, //V1
			0.55, -0.15, //V2
			0.75, -0.28, //V3
			0.85, 0.00, //V4
			0.75, 0.20 //V5
			
		];
		
		drawShape(gl, a_Position, u_FragColor, gl.POINTS, points, 0.0,0.0,0.0)
	    drawShape(gl, a_Position, u_FragColor, gl.LINE_LOOP, points, 0.0,0.0,0.0)
	
}

function drawTriangles(gl, a_Position, u_FragColor){
	var points = [
		-0.80, -0.45,  //V0
		-0.90, -0.65,  //V1
		-0.75, -0.85, //V2
		
		
		-0.45, -0.85, //V3
		-0.35, -0.65, //V4
		-0.45, -0.45  //V5
			
	];
	
	drawShape(gl, a_Position, u_FragColor, gl.POINTS, points, 0.0,0.0,0.0)
	drawShape(gl, a_Position, u_FragColor, gl.TRIANGLES, points, 0.0,1.0,0.0) //green
}


function drawTriangleStrip(gl, a_Position, u_FragColor){

	var points = [
		-0.10, -0.60, //V0
		-0.05, -0.85, //V1
		 0.05, -0.40, //V2
		 0.25, -0.85, //V3
		 0.25, -0.45, //V4
		 0.35, -0.60  //V5
	];


	//draw green triangle strip
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.TRIANGLE_STRIP,
		points,
		0.0, 1.0, 0.0
	);


	//outside edge order
	//V0 -> V2 -> V4 -> V5 -> V3 -> V1 -> V0
	var outsideLines = [
		-0.10, -0.60, //V0
		 0.05, -0.40, //V2
		 0.25, -0.45, //V4
		 0.35, -0.60, //V5
		 0.25, -0.85, //V3
		-0.05, -0.85  //V1
	];


	//draw outside border
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.LINE_LOOP,
		outsideLines,
		0.0, 0.0, 0.0
	);


	//inside connected line
	//V1 -> V2 -> V3 -> V4
	var insideLines = [
		-0.05, -0.85, //V1
		 0.05, -0.40, //V2
		 0.25, -0.85, //V3
		 0.25, -0.45  //V4
	];


	//draw inside connected edges
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.LINE_STRIP,
		insideLines,
		0.0, 0.0, 0.0
	);


	//draw black vertex points
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.POINTS,
		points,
		0.0, 0.0, 0.0
	);
}


function drawTriangleFan(gl, a_Position, u_FragColor){

	var points = [
		 0.55, -0.40, //V0
		 0.45, -0.60, //V1
		 0.55, -0.80, //V2
		 0.75, -0.85, //V3
		 0.85, -0.60, //V4
		 0.75, -0.45  //V5
	];


	//draw green triangle fan
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.TRIANGLE_FAN,
		points,
		0.0, 1.0, 0.0
	);


	//draw outside border
	//V0 -> V1 -> V2 -> V3 -> V4 -> V5 -> V0
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.LINE_LOOP,
		points,
		0.0, 0.0, 0.0
	);


	//inside lines
	//V0 is the common point of the triangle fan
	var insideLines = [
		 0.55, -0.40,    0.55, -0.80, //V0 to V2
		 0.55, -0.40,    0.75, -0.85, //V0 to V3
		 0.55, -0.40,    0.85, -0.60  //V0 to V4
	];


	//draw internal fan lines
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.LINES,
		insideLines,
		0.0, 0.0, 0.0
	);


	//draw black vertex points
	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.POINTS,
		points,
		0.0, 0.0, 0.0
	);
}











//helper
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
