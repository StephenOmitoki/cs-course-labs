//DrawRectangle.js
function main() {
	//Retrieve <canvas> element
	var canvas = document.getElementById('example');
	if(!canvas){
	    console.log('Failed to retrieve the <canvas> element');
	    return;
	}
	
	//get the rendering context for 2DCG
	var ctx = canvas.getContext('2d');
	
	//draw a black DrawRectangle
	ctx.fillStyle = 'rgba(0,0,0,1.0)'; //set color to black
	ctx.fillRect(120,10,150,150)
}