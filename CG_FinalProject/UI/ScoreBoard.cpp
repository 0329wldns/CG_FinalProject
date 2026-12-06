#include "pch.h"
#include "UI/ScoreBoard.h"
#include "UI/PixelText.h"
#include "Managers/GameManager.h"
#include "Managers/TimeManager.h"
#include "Managers/ShaderManager.h"
#include "Managers/MeshManager.h"
#include "Constants.h"

namespace
{
const Vector3 white{ .91f,.94f,.98f };
const Vector3 muted{ .52f,.60f,.70f };
const Vector3 green{ .22f,.86f,.48f };
const Vector3 yellow{ 1.0f,.76f,.22f };

void shape(float x, float y, float w, float h, const Vector3& color,
    bool circle = false, float opacity = 1.0f)
{
    auto& shader = ShaderManager::getInstance();
    shader.setMat4("UI", "model", glm::scale(glm::translate(Matrix4{ 1.0f },
        Vector3{ x,y,0 }), Vector3{ w,h,1 }));
    shader.setVec3("UI", "color", color);
    shader.setFloat("UI", "transparency", opacity);
    if (circle) MeshManager::getInstance().drawCircle();
    else MeshManager::getInstance().drawQuad();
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

void ScoreBoard::update()
{
    const GAME_STATE state = GameManager::getInstance().getGameState();
    // 투구 시작 순간에만 예고 표시 시간을 설정한다.
    if (state == GAME_STATE::PITCHING && previousState != GAME_STATE::PITCHING)
        pitchNoticeTime = 0.4f;
    else
        pitchNoticeTime = glm::max(0.0f, pitchNoticeTime
            - TimeManager::getInstance().getDeltaTime());

    previousState = state;
}

void ScoreBoard::render() const
{
    const auto& game = GameManager::getInstance();
    const bool pitching = game.getGameMode() == GAME_MODE::PITCHER;
    const int player = pitching ? game.getPitcherScore() : game.getBatterScore();
    const int cpu = pitching ? game.getBatterScore() : game.getPitcherScore();
    const float top = float(SCREEN_HEIGHT) - 28;
    shape(264, top - 154, 480, 308, Vector3{ .035f,.055f,.09f }, false, .4f);
    shape(27, top - 154, 6, 308, green);
    PixelText::draw(pitching ? "PITCHER" : "BATTER", 48, top - 18, 2, muted);
    PixelText::draw(game.getDifficulty() == DIFFICULTY::EASY ? "EASY" : "HARD",
        390, top - 18, 2, muted);
    PixelText::draw("PLAYER", 48, top - 52, 3, white);
    PixelText::draw("CPU", 350, top - 52, 3, muted);
    PixelText::draw(std::to_string(player) + " - " + std::to_string(cpu), 228, top - 48, 4, white);
    PixelText::draw("AT BAT " + std::to_string(game.getPlateAppearance()) + " OF 5",
        48, top - 91, 2, muted);

    PixelText::draw("BALL", 48, top - 128, 3, white);
    PixelText::draw("STRIKE", 48, top - 167, 3, white);
    for (int i = 0; i < 4; ++i)
        shape(210 + i * 40.0f, top - 139, 12, 12,
            i < game.getBallCount() ? green : Vector3{ .14f,.19f,.25f }, true);
    for (int i = 0; i < 3; ++i)
        shape(210 + i * 40.0f, top - 178, 12, 12,
            i < game.getStrikeCount() ? yellow : Vector3{ .14f,.19f,.25f }, true);

    if (game.getGameState() == GAME_STATE::GAME_OVER)
        PixelText::draw(player > cpu ? "VICTORY" : player < cpu ? "DEFEAT" : "DRAW",
            48, top - 224, 5, player > cpu ? green : yellow);
    else if (game.getGameState() == GAME_STATE::RESULT)
    {
        const auto result = game.getPitchResult();
        std::string label = resultLabel(result);
        if (result == PITCH_RESULT::HIT || result == PITCH_RESULT::BATTED_OUT)
            label += " " + std::to_string(static_cast<int>(game.getBattedDistance() + 0.5f)) + "M";
        PixelText::draw(label, 48, top - 224, 4, yellow);
    }
    else
        PixelText::draw(game.getGameState() == GAME_STATE::READY ? "READY" : "IN PLAY",
            48, top - 232, 2, muted);

    if (game.getGameMode() == GAME_MODE::BATTER)
    {
        std::string notice;
        if (game.getGameState() == GAME_STATE::READY)
            notice = "GET READY";
        else if (game.getGameState() == GAME_STATE::PITCHING && pitchNoticeTime > 0.0f)
            notice = "PITCH";

        if (!notice.empty())
        {
            const float size = 5.0f;
            const float x = (SCREEN_WIDTH - float(notice.size()) * 6.0f * size) * 0.5f;
            const float y = SCREEN_HEIGHT * 0.72f;
            PixelText::draw(notice, x + 2, y - 2, size, Vector3{ 0.0f });
            PixelText::draw(notice, x, y, size, yellow);
        }
    }
}
