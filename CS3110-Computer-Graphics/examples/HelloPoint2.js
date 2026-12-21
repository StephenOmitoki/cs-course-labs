//hellopoint2.js
//vertex shader program
var VSHADER_SOURCE =
    'attribute vec4 a_Position;\n' +
    'void main(){\n' +
    ' gl_Position = a_Position;\n' + //coordinates
    ' gl_PointSize = 10.0; \n' + //set the point g1_pointsize
    '}\n';

//fragment shader program
var FSHADER_SOURCE =
    'void main() {\n' +
    ' gl_FragColor =vec4(1.0, 0.0, 0.0,1.0);\n' + //set the g1_fragcolor
    '}\n';

function main() {
	//retrieve <canvas> element
	var canvas = document.getElementById('webgl');

	//get the rendering context for webgl
	var gl = getWebGLContext(canvas);
	if (!gl) {
		console.log('Failed to get the rendering context for WebGL');
		return;
	}

	//initialize shaders
	if (!initShaders(gl, VSHADER_SOURCE, FSHADER_SOURCE)) {
		console.log('Failed to initialize shaders.');
		return;
	}

	// get the storage location of attribute variable
	var a_Position = gl.getAttribLocation(gl.program, 'a_Position');
	
	if(a_Position < 0) {
		console.log('Failed to ge the storage location of a_Position');
		return;
	}
	
	//pass vertex position to attribute variable
	gl.vertexAttrib3f(a_Position, 0.0, 0.0, 0.0);
	
	//set the color for clearing <canvas>
	gl.clearColor(0.0, 0.0, 0.0, 1.0);

	//clear <canvas>
	gl.clear(gl.COLOR_BUFFER_BIT);

	//draw a point
	gl.drawArrays(gl.POINTS, 0, 1);
}
