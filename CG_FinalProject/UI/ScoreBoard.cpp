#include "pch.h"
#include "UI/ScoreBoard.h"
#include "Managers/GameManager.h"
#include "Managers/ShaderManager.h"
#include "Managers/MeshManager.h"
#include "Constants.h"

namespace
{
const Vector3 white{ .91f,.94f,.98f };
const Vector3 muted{ .52f,.60f,.70f };
const Vector3 green{ .22f,.86f,.48f };
const Vector3 yellow{ 1.0f,.76f,.22f };

void shape(float x, float y, float w, float h, const Vector3& color, bool circle = false)
{
    auto& shader = ShaderManager::getInstance();
    shader.setMat4("UI", "model", glm::scale(glm::translate(Matrix4{ 1.0f },
        Vector3{ x,y,0 }), Vector3{ w,h,1 }));
    shader.setVec3("UI", "color", color);
    shader.setFloat("UI", "transparency", 1.0f);
    if (circle) MeshManager::getInstance().drawCircle();
    else MeshManager::getInstance().drawQuad();
}

// Five by seven uppercase glyphs, drawn with the existing UI shader.
// Rows run from top to bottom, the most significant bit is the left pixel.
const unsigned char glyphs[][7] = {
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

void text(const std::string& value, float x, float top, float pixel, const Vector3& color)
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
                    shape(x + (col + .5f) * pixel, top - (row + .5f) * pixel,
                        pixel, pixel, color);
        }
        x += 6 * pixel;
    }
}

const char* resultLabel(PITCH_RESULT result)
{
    switch (result)
    {
    case PITCH_RESULT::STRIKE: return "STRIKE";
    case PITCH_RESULT::BALL: return "BALL";
    case PITCH_RESULT::FOUL: return "FOUL";
    case PITCH_RESULT::HIT: return "HIT";
    case PITCH_RESULT::BATTED_OUT: return "OUT";
    case PITCH_RESULT::STRIKE_OUT: return "STRIKEOUT";
    case PITCH_RESULT::WALK: return "WALK";
    default: return "";
    }
}
}

void ScoreBoard::render() const
{
    const auto& game = GameManager::getInstance();
    const bool pitching = game.getGameMode() == GAME_MODE::PITCHER;
    const int player = pitching ? game.getPitcherScore() : game.getBatterScore();
    const int cpu = pitching ? game.getBatterScore() : game.getPitcherScore();
    const float top = float(SCREEN_HEIGHT) - 28;
    shape(264, top - 154, 480, 308, Vector3{ .035f,.055f,.09f });
    shape(27, top - 154, 6, 308, green);
    text(pitching ? "PITCHER" : "BATTER", 48, top - 18, 2, muted);
    text(game.getDifficulty() == DIFFICULTY::EASY ? "EASY" : "HARD",
        390, top - 18, 2, muted);
    text("PLAYER", 48, top - 52, 3, white);
    text("CPU", 350, top - 52, 3, muted);
    text(std::to_string(player) + " - " + std::to_string(cpu), 228, top - 48, 4, white);
    text("AT BAT " + std::to_string(game.getPlateAppearance()) + " OF 5",
        48, top - 91, 2, muted);

    text("BALL", 48, top - 128, 3, white);
    text("STRIKE", 48, top - 167, 3, white);
    for (int i = 0; i < 4; ++i)
        shape(210 + i * 40.0f, top - 139, 12, 12,
            i < game.getBallCount() ? green : Vector3{ .14f,.19f,.25f }, true);
    for (int i = 0; i < 3; ++i)
        shape(210 + i * 40.0f, top - 178, 12, 12,
            i < game.getStrikeCount() ? yellow : Vector3{ .14f,.19f,.25f }, true);

    if (game.getGameState() == GAME_STATE::GAME_OVER)
        text(player > cpu ? "VICTORY" : player < cpu ? "DEFEAT" : "DRAW",
            48, top - 224, 5, player > cpu ? green : yellow);
    else if (game.getGameState() == GAME_STATE::RESULT)
        text(resultLabel(game.getPitchResult()), 48, top - 224, 4, yellow);
    else
        text(game.getGameState() == GAME_STATE::READY ? "READY" : "IN PLAY",
            48, top - 232, 2, muted);
}
