#version 330 

in vec3 fragNormal;
in vec3 fragPos;


uniform vec3 color;
uniform vec3 lightPos;
uniform float lightAmbientVal;
uniform float lightDiffuseVal;
uniform float blockAmbientVal;
uniform float blockDiffuseVal;



out vec4 finalColor;



void main (){
	vec3 lightAmbient = vec3(lightAmbientVal,lightAmbientVal,lightAmbientVal);
	vec3 lightDiffuse = vec3(lightDiffuseVal,lightDiffuseVal,lightDiffuseVal);

	vec3 blockAmbient = vec3(blockAmbientVal,blockAmbientVal,blockAmbientVal);
	vec3 blockDiffuse = vec3(blockDiffuseVal,blockDiffuseVal,blockDiffuseVal);

	vec3 ambient = lightAmbient * blockAmbient;

	vec3 lightDir = normalize( fragPos - lightPos );
	float diff = max(dot(fragNormal,-lightDir),0.0);
	vec3 diffuse = lightDiffuse * (diff * blockDiffuse);

	
	

	finalColor = vec4((ambient+diffuse)*color,1.0);
	
}