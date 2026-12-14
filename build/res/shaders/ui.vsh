#version 460 core
layout (location = 0) in vec2 aQuadPos;
layout (location = 1) in uint index;
layout (location = 2) in uint acum;

out vec2 TexCoord;

uniform vec2 cursor;
uniform vec2 screenSize;

void main()
{
    TexCoord = aQuadPos.xy;
    
    TexCoord.x += index;
    TexCoord.x /= 16;
    
    TexCoord.y /= 16;
    TexCoord.y += 1 - 0.625;
    
    vec2 pos = aQuadPos.xy;
    
    pos.x = cursor.x + acum + pos.x*16;
    pos.x /= screenSize.x;
    
    pos.y = cursor.y + pos.y * 24;
    pos.y /= screenSize.y;
    
    pos = pos * 2 - 1;
    
    gl_Position = vec4(pos.xy, 0.0, 1.0);

}