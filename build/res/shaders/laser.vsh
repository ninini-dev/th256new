#version 460 core
#define MAX_LASER 100


layout(std430, binding = 0)
buffer ssbo
{
    vec2 point[];
};
uniform uint aL[MAX_LASER];
uniform uint aH[MAX_LASER];
uniform uint aC[MAX_LASER];
uniform float texW;
uniform vec2 off;

out vec2 TexCoord;
void main()
{
    //float tx = float((gl_VertexID >> 1) - aH[gl_DrawID >> 1]) / aL[gl_DrawID >> 1]; //al100
    int test = (gl_VertexID >> 1)%100 - int(aH[gl_DrawID]);
    float tx = float(test) / aL[gl_DrawID];
    float ty = 1- float(gl_VertexID % 2) * texW - texW*aC[gl_DrawID];
    TexCoord = vec2(tx,ty);
    
    gl_Position = vec4(point[gl_VertexID]+off, 0.0, 1.0);
}