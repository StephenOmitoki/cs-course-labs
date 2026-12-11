//Lab1_2: 

//initialize shaders
var VSHADER_SOURCE =
	'attribute vec4 a_Position;\n' +
	'void main() {\n' +
	
function main(){
	var canvas = document.getElementById('webgl'); //get canvas from html
	var gl = getWebGLContext(canvas);              //get webgl context from canvas
	
	if(!gl) {
		console.log('Failed to get WebGL context');  //initialize context
		return;
	}
	
	' gl_Position = a_Position; \n' +
	' gl_PointSize = 3.3;\n' +
	'}\n';
var FSHADER_SOURCE =
	'precision mediump float;\n' +
	'uniform vec4 u_FragColor;\n' +
	'void main() {\n' +
	' gl_FragColor = u_FragColor;\n' +
	'}\n';
	if(!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
		console.log('Failed to initialize shaders');              //initialize shadeers
		return;
		
	}
	
	var a_Position = gl.getAttribLocation(gl.program, 'a_Position');        //get vertex location and store it in gl program
	var u_FragColor = gl.getUniformLocation(gl.program, 'u_FragColor');     //get color location and store it in gl program
	
	gl.clearColor(1.0, 1.0, 1.0, 1.0); //set screen to white
	gl.clear(gl.COLOR_BUFFER_BIT); //do the clear
	
	//var points = [
    //-0.7,  0.5,  // V0 //upper left
   // -0.9,  0.0,  // V1 //far left, vertically centered
  //  -0.7, -0.5,  // V2 //lower left
 //    0.3, -0.5,  // V3 //lower right
  ////   0.7,  0.0,  // V4 //farther right, vertically centered
    // 0.3,  0.5   // V5 //upper right*
//];
    //drawGrid(gl, a_Position, u_FragColor);
	
    drawRedShape(gl, a_Position, u_FragColor);

	drawBlueLines(gl, a_Position, u_FragColor);

	//drawYellowTriangles(gl, a_Position, u_FragColor);

	drawOval(gl, a_Position, u_FragColor);

	drawGreenShape(gl, a_Position, u_FragColor);
	
	
	
}	

function drawRedShape(gl, a_Position, u_FragColor){
	
	var points = [
		-0.80, 0.75, //A top left       A and B, same y axis
		-0.25, 0.75, //B top right      B and D, same x axis
		-0.80, 0.35, //C bottom left    A and C, same x axis
		-0.25, 0.35  //D bottom right   C and D, same y axis   
	];
	
	drawShape(gl, a_Position, u_FragColor, gl.LINE_STRIP, points, 1.0, 0.0, 0.0); //line strip connects them
}

function drawBlueLines(gl, a_Position, u_FragColor){

	var points = [                                                        //top to bottom
		 0.20, 0.80,    0.80, 0.80, // A --------- B  same y = horizontal y = 0.80
		 0.20, 0.72,    0.80, 0.72, // C --------- D  same y = horizontal y = 0.72
		 0.20, 0.64,    0.80, 0.64, // E --------- F  same y = horizontal y = 0.64
		 0.20, 0.56,    0.80, 0.56, // G --------- H  same y = horizontal y = 0.56
		 0.20, 0.48,    0.80, 0.48  // I --------- J  same y = horizontal y = 0.48
		 
		  //x runs from 0.20 to 0.80 for each line
		 
	];

	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.LINES,
		points,
		0.0, 0.0, 1.0
	);
	
	//two yellow traingles
	var trianglePoints = [

		//left triangle
		 0.20, 0.35, //A left botom  //A and C have the same y 
		 0.30, 0.48, //B top  //B has a higher y value, so triangle is formed. B is top
		 0.40, 0.35, //C right bottom //A and C have the same y 
		 
		 // 0.20 0.30 0.40 -> A B C for x axis

		//right triangle
		 0.60, 0.35, //D left bottom
		 0.70, 0.48, //E top   //B and E are on the same horizontal level
		 0.80, 0.35  //F right bottom
		 
		 //A,C,D and F have the same y. same horizontal line 0.35
		 // B and E is above them 0.48
		 //x runs from 0.20 to 0.80 for each line 
	];

	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.TRIANGLES,
		trianglePoints,
		1.0, 1.0, 0.0
	);
}

//function drawYellowTriangles(gl, a_Position, u_FragColor);

function drawOval(gl, a_Position, u_FragColor){

	var points =
		makeCircleVertices(
			-0.50,     //center x
			-0.55,     //center y
			 0.22,     //radius
			 50        //number of vertices
		);

	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.TRIANGLE_FAN,
		points,
		0.0, 0.0, 0.0
	);
}
function drawGreenShape(gl, a_Position, u_FragColor){

	var points = [
		 0.20, -0.35, //A   //top left
		 0.80, -0.35, //B  //top right
		 0.80, -0.75, //C  //bottom right
		 0.50, -0.55, //D  //middle notch =(0.20 + 0.80)/2 = 0.50
		 0.20, -0.75  //E  //bottom left
	];

	drawShape(
		gl,
		a_Position,
		u_FragColor,
		gl.TRIANGLE_FAN,
		points,
		0.0, 1.0, 0.0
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


function makeCircleVertices(centerX, centerY, radius, vertexCount){

	var circleData = [];

	for(var i = 0; i < vertexCount; i++){

		var angle =
			i / vertexCount * 2 * Math.PI;

		circleData.push(
			centerX + radius * Math.cos(angle)
		);

		circleData.push(
			centerY + radius * Math.sin(angle)
		);
	}

	return circleData;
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
