#include "pch.h"
#include "Scenes/Scene_Title.h"
#include "UI/PixelText.h"
#include "UI/Park.h"
#include "Managers/KeyManager.h"
#include "Managers/GameManager.h"
#include "Core.h"
#include "EventFunc.h"

namespace
{
const char* menuLabels[] = { "PITCHER MODE", "BATTER MODE", "EXIT" };
const char* difficultyLabels[] = { "EASY", "HARD", "BACK" };
constexpr float menuTop = 580.0f;
constexpr float menuSpacing = 95.0f;
constexpr float menuPixel = 5.0f;

int hoveredMenu(const Vector2& mouse, bool choosingDifficulty)
{
    for (int i = 0; i < 3; ++i)
    {
        const float top = menuTop - i * menuSpacing;
        const char* label = choosingDifficulty ? difficultyLabels[i] : menuLabels[i];
        const float halfWidth = float(std::string(label).size()) * 6 * menuPixel * .5f;
        if (mouse.x >= SCREEN_WIDTH * .5f - halfWidth - 24
            && mouse.x <= SCREEN_WIDTH * .5f + halfWidth + 24
            && mouse.y >= top - 7 * menuPixel - 12 && mouse.y <= top + 12)
            return i;
    }
    return -1;
}

class TitleMenu : public Object
{
public:
    TitleMenu(const int& choice, const bool& difficulty, const GAME_MODE& mode)
        : choice(choice), difficulty(difficulty), mode(mode) {}
    void update() override {}
    void render() const override
    {
        const Vector3 white{ 1.0f };
        const Vector3 yellow{ 1.0f,.88f,.12f };
        const auto centered = [&](const std::string& label, float y, float size,
                                  const Vector3& color) {
            const float x = (SCREEN_WIDTH - float(label.size()) * 6 * size) * .5f;
            PixelText::draw(label, x + 3, y - 3, size, Vector3{ 0.0f });
            PixelText::draw(label, x, y, size, color);
        };
        centered("BASEBALL", 870, 12, white);
        centered(difficulty ? "SELECT DIFFICULTY" : "5 AT BAT MATCH", 752, 3, white);
        if (difficulty)
            centered(mode == GAME_MODE::PITCHER ? "PITCHER MODE" : "BATTER MODE", 696, 3, white);
        for (int i = 0; i < 3; ++i)
        {
            const float y = menuTop - i * menuSpacing;
            centered(difficulty ? difficultyLabels[i] : menuLabels[i],
                y, menuPixel, i == choice ? yellow : white);
            if (i == choice)
            {
                for (int row = 0; row < 7; ++row)
                {
                    const int width = row <= 3 ? row + 1 : 7 - row;
                    PixelText::pixelQuad(704.0f + width * 2.5f, y - row * 5.0f - 2.5f,
                        width * 5.0f, 5.0f, yellow);
                }
            }
        }
        centered("UP DOWN - SELECT    ENTER - CONFIRM", 180, 3, white);
        centered("MOUSE - SELECT    CLICK - CONFIRM", 138, 3, white);
        if (difficulty) centered("ESC - BACK", 96, 2, white);
    }
private:
    const int& choice;
    const bool& difficulty;
    const GAME_MODE& mode;
};
}

void Scene_Title::processKeyInput()
{
    if (leaving) return;
    auto& keys = KeyManager::getInstance();
    auto* window = Core::getInstance().getWindow();
    int width{}, height{};
    double cursorX{}, cursorY{};
    glfwGetWindowSize(window, &width, &height);
    glfwGetCursorPos(window, &cursorX, &cursorY);
    // Map the window's cursor coordinates to the fixed UI projection.
    const Vector2 mouse = width > 0 && height > 0
        ? Vector2{ float(cursorX / width * SCREEN_WIDTH),
            float((1.0 - cursorY / height) * SCREEN_HEIGHT) }
        : Vector2{ -1.0f,-1.0f };
    const int hovered = hoveredMenu(mouse, choosingDifficulty);
    const bool clicked = hovered >= 0
        && keys.getKeyState(KEY::MOUSE_L) == KEY_STATE::TAP;
    if (hovered >= 0 && (mouse != previousMouse || clicked))
        selected = hovered;
    previousMouse = mouse;
    if (keys.getKeyState(KEY::UP) == KEY_STATE::TAP)
        selected = (selected + 2) % 3;
    if (keys.getKeyState(KEY::DOWN) == KEY_STATE::TAP)
        selected = (selected + 1) % 3;
    if (clicked) selected = hovered;
    const bool confirm = clicked || keys.getKeyState(KEY::ENTER) == KEY_STATE::TAP;
    if (keys.getKeyState(KEY::ESC) == KEY_STATE::TAP
        || (selected == 2 && confirm))
    {
        if (choosingDifficulty)
        {
            choosingDifficulty = false;
            selected = selectedMode == GAME_MODE::PITCHER ? 0 : 1;
        }
        else
            glfwSetWindowShouldClose(Core::getInstance().getWindow(), true);
        return;
    }
    if (confirm)
    {
        if (!choosingDifficulty)
        {
            selectedMode = selected == 0 ? GAME_MODE::PITCHER : GAME_MODE::BATTER;
            choosingDifficulty = true;
            selected = 0;
            return;
        }
        GameManager::getInstance().init(selectedMode,
            selected == 0 ? DIFFICULTY::EASY : DIFFICULTY::HARD);
        leaving = true;
        changeScene(SCENE_TYPE::START);
    }
}

void Scene_Title::update()
{
    camera.update();
    Scene::update();
}

void Scene_Title::drawBG() const
{
    sky.render();
}

void Scene_Title::enter()
{
    selected = 0;
    choosingDifficulty = false;
    selectedMode = GAME_MODE::PITCHER;
    leaving = false;
    previousMouse = Vector2{ -1.0f,-1.0f };
    camera.useCamera();
    camera.update();
    createObject(new Park(), OBJECT_GROUP::DEFAULT);
    createUI(new TitleMenu(selected, choosingDifficulty, selectedMode), UI_GROUP::DEFAULT);
}

void Scene_Title::exit()
{
    reset();
}
