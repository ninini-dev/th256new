#version 460 core
layout (location = 0) in vec4 aQuadPos; 
layout (location = 1) in float aX;     
layout (location = 2) in float aY;
layout (location = 3) in float aDeg;
//layout (location = 3) in uint aDeg;
layout (location = 4) in int aSprite;
layout (location = 5) in float aAlpha;
layout (location = 6) in float aScale;
uniform vec4[32] uSprite;
uniform vec2[32] uScale;
out vec2 TexCoord;
out float Alpha;
void main() {

    int spriteIndex = aSprite & 0xFFFF;          // Bits 0-15
    int frame       = ((aSprite >> 16) & 0xFF)/4;    // Bits 16-23
    int anim        = (aSprite >> 24) & 0x7F;    // Bits 24-30
    int mirror      = (aSprite >> 31) & 0x01;    // Bit 31
    
    vec2 worldPos = aQuadPos.xy * uScale[spriteIndex];
    float adX=sin(aDeg);
    float adY=cos(aDeg);
    mat2 rMat = mat2(
        adY, -adX,
        adX, adY
    );
    
    worldPos = (rMat * (aScale+1.0)* worldPos) + vec2(aX, aY);
    vec2 uvQuad=aQuadPos.zw;
    if(mirror==1) uvQuad.x=1-uvQuad.x;

    TexCoord = uSprite[spriteIndex].xy + uvQuad * uSprite[spriteIndex].zw;
    TexCoord.x += frame * uSprite[spriteIndex].z;
    TexCoord.y -= anim * uSprite[spriteIndex].w;
    
    Alpha = 1 - aAlpha;
    
    gl_Position = vec4(worldPos, 0.0, 1.0); 
}       