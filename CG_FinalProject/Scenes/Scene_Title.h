#pragma once
#include "Scenes/Scene.h"
#include "Objects/Camera.h"
#include "UI/Sky.h"

class Scene_Title : public Scene
{
public:
    void processKeyInput() override;
    void update() override;
    void drawBG() const override;

    void enter() override;
    void exit() override;

private:
    int selected{ 0 };
    bool choosingDifficulty{ false };
    GAME_MODE selectedMode{ GAME_MODE::PITCHER };
    bool leaving{ false };
    Vector2 previousMouse{ -1.0f,-1.0f };
    Camera camera{ Vector3{ 0,38,32 }, Vector3{ 0,0,-28 }, 55.0f };
    Sky sky;
};
