//hellopoint1.js
//vertex shader program
var VSHADER_SOURCE =
    'void main(){\n' +
    ' gl_Position = vec4(0.0,0.0,0.0,1.0);\n' + //coordinates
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

    //set the color for clearing <canvas>
    gl.clearColor(0.0, 0.0, 0.0, 1.0);

    //clear <canvas>
    gl.clear(gl.COLOR_BUFFER_BIT);

    //draw a point
    gl.drawArrays(gl.POINTS, 0, 1);
}
