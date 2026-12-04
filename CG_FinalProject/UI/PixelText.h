#pragma once
#include "pch.h"
#include "Managers/ShaderManager.h"
#include "Managers/MeshManager.h"

namespace PixelText
{
inline void pixelQuad(float x, float y, float w, float h, const Vector3& color)
{
    auto& shader = ShaderManager::getInstance();
    shader.setMat4("UI", "model", glm::scale(glm::translate(Matrix4{ 1.0f },
        Vector3{ x,y,0 }), Vector3{ w,h,1 }));
    shader.setVec3("UI", "color", color);
    shader.setFloat("UI", "transparency", 1.0f);
    MeshManager::getInstance().drawQuad();
}

// Five by seven uppercase glyphs, drawn with the existing UI shader.
// Rows run from top to bottom, the most significant bit is the left pixel.
inline const unsigned char glyphs[][7] = {
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31}, {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14}, {14,17,17,15,1,1,14},
    {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14}, {30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14}, {7,2,2,2,18,18,12},
    {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14}, {30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14}, {17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31}
};

inline void draw(const std::string& value, float x, float top, float pixel, const Vector3& color)
{
    for (char c : value)
    {
        const int index = c >= '0' && c <= '9' ? c - '0'
            : c >= 'A' && c <= 'Z' ? c - 'A' + 10 : -1;
        for (int row = 0; row < 7; ++row)
        {
            const unsigned bits = index >= 0 ? glyphs[index][row]
                : c == '-' && row == 3 ? 31 : 0;
            for (int col = 0; col < 5; ++col)
                if (bits & (1 << (4 - col)))
                    pixelQuad(x + (col + .5f) * pixel, top - (row + .5f) * pixel,
                        pixel, pixel, color);
        }
        x += 6 * pixel;
    }
}

}
