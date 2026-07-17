#version 330

in vec3 vertexPosition;
in vec3 vertexNormal;

uniform mat4 mvp;
uniform mat4 matModel;

uniform mat4 lightVP;

out vec3 fragNormal;
out vec3 fragPos;


void main() {
	
	fragPos = vec3(matModel * vec4(vertexPosition, 1.0));
	

	fragNormal = vertexNormal;
	gl_Position = mvp * vec4(vertexPosition, 1.0);
	

}
