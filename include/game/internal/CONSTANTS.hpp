#pragma once

static const char* BATCH_VERTEX_SHADER = R"(
#version 330 core

layout(location = 0) in vec3  a_Position;
layout(location = 1) in vec4  a_Color;
layout(location = 2) in vec2  a_TexCoord;
layout(location = 3) in float a_TexIndex;
layout(location = 4) in float a_TilingFactor;

uniform mat4 u_ViewProjection;

out vec4  v_Color;
out vec2  v_TexCoord;
out float v_TexIndex;
out float v_TilingFactor;

void main()
{
    v_Color        = a_Color;
    v_TexCoord     = a_TexCoord;
    v_TexIndex     = a_TexIndex;
    v_TilingFactor = a_TilingFactor;

    gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
}
)";

static const char* BATCH_FRAGMENT_SHADER = R"(
#version 330 core

in vec4  v_Color;
in vec2  v_TexCoord;
in float v_TexIndex;
in float v_TilingFactor;

uniform sampler2D u_Textures[8];

out vec4 FragColor;

void main()
{
    vec2 tiledCoord = v_TexCoord * v_TilingFactor;

    vec4 texColor;
    switch (int(v_TexIndex))
    {
        case 0: texColor = texture(u_Textures[0], tiledCoord); break;
        case 1: texColor = texture(u_Textures[1], tiledCoord); break;
        case 2: texColor = texture(u_Textures[2], tiledCoord); break;
        case 3: texColor = texture(u_Textures[3], tiledCoord); break;
        case 4: texColor = texture(u_Textures[4], tiledCoord); break;
        case 5: texColor = texture(u_Textures[5], tiledCoord); break;
        case 6: texColor = texture(u_Textures[6], tiledCoord); break;
        case 7: texColor = texture(u_Textures[7], tiledCoord); break;
    }

    FragColor = texColor * v_Color;
}
)";