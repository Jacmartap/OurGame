#version 120

uniform sampler2D myTexture;
uniform vec4 tintColor;

varying vec2 vTexCoord;

void main(void)
{
    vec4 textureColor = texture2D(myTexture, vTexCoord);
    gl_FragColor = textureColor * tintColor;
}