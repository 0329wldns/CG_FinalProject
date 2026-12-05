#include "pch.h"
#include "Scenes/Scene_Start.h"
#include "Managers/KeyManager.h"
#include "EventFunc.h"
#include "Objects/Ball.h"
#include "Objects/StrikeZone.h"
#include "Constants.h"
#include "Managers/ShaderManager.h"
#include "UI/MousePointer.h"
#include "Objects/Pitcher.h"
#include "Objects/Batter.h"
#include "Objects/Bat.h"
#include "Managers/CollisionManager.h"
#include "Managers/GameManager.h"
#include "UI/ScoreBoard.h"
#include "Managers/TimeManager.h"
#include "UI/PixelText.h"
#include "Core.h"

namespace
{
const char* pauseLabels[] = { "RESUME", "RESTART", "EXIT" };
constexpr float pauseTop = 610.0f;
constexpr float pauseSpacing = 90.0f;
constexpr float pausePixel = 5.0f;
const char* resultLabels[] = { "PLAY AGAIN", "TITLE" };
constexpr float resultTop = 445.0f;
constexpr float resultSpacing = 85.0f;

int resultHovered(const Vector2& mouse)
{
	for (int i = 0; i < 2; ++i)
	{
		const float top = resultTop - i * resultSpacing;
		const float halfWidth = float(std::string(resultLabels[i]).size()) * 15.0f;
		if (mouse.x >= SCREEN_WIDTH * .5f - halfWidth - 24
			&& mouse.x <= SCREEN_WIDTH * .5f + halfWidth + 24
			&& mouse.y >= top - 47 && mouse.y <= top + 12)
			return i;
	}
	return -1;
}

class ResultMenu : public Object
{
public:
	explicit ResultMenu(const int& choice) : choice(choice) {}
	void update() override {}
	void render() const override
	{
		const auto& game = GameManager::getInstance();
		if (game.getGameState() != GAME_STATE::GAME_OVER) return;
		const bool pitching = game.getGameMode() == GAME_MODE::PITCHER;
		const int player = pitching ? game.getPitcherScore() : game.getBatterScore();
		const int cpu = pitching ? game.getBatterScore() : game.getPitcherScore();
		const Vector3 white{ 1.0f }, yellow{ 1.0f,.88f,.12f };
		PixelText::pixelQuad(SCREEN_WIDTH * .5f, 540, 760, 590, Vector3{ .08f });
		const auto centered = [](const std::string& label, float top, float size,
			const Vector3& color) {
			PixelText::draw(label, (SCREEN_WIDTH - float(label.size()) * 6 * size) * .5f,
				top, size, color);
		};
		centered("FINAL RESULT", 795, 5, white);
		centered(player > cpu ? "VICTORY" : player < cpu ? "DEFEAT" : "DRAW",
			730, 8, yellow);
		const std::string mode = pitching ? "PITCHER" : "BATTER";
		centered(mode + (game.getDifficulty() == DIFFICULTY::EASY ? " - EASY" : " - HARD"),
			640, 3, white);
		centered("PLAYER     CPU", 592, 3, white);
		centered(std::to_string(player) + " - " + std::to_string(cpu), 550, 7, white);
		for (int i = 0; i < 2; ++i)
		{
			const float y = resultTop - i * resultSpacing;
			centered(resultLabels[i], y, 5, i == choice ? yellow : white);
			if (i == choice)
				PixelText::pixelQuad(SCREEN_WIDTH * .5f - 215, y - 17, 10, 10, yellow);
		}
		centered("ARROWS ENTER OR MOUSE CLICK", 285, 2, white);
	}
private:
	const int& choice;
};

int pauseHovered(const Vector2& mouse)
{
	for (int i = 0; i < 3; ++i)
	{
		const float top = pauseTop - i * pauseSpacing;
		const float halfWidth = float(std::string(pauseLabels[i]).size()) * 6 * pausePixel * .5f;
		if (mouse.x >= SCREEN_WIDTH * .5f - halfWidth - 24
			&& mouse.x <= SCREEN_WIDTH * .5f + halfWidth + 24
			&& mouse.y >= top - 7 * pausePixel - 12 && mouse.y <= top + 12)
			return i;
	}
	return -1;
}

class PauseMenu : public Object
{
public:
	PauseMenu(const bool& paused, const int& choice) : paused(paused), choice(choice) {}
	void update() override {}
	void render() const override
	{
		if (!paused) return;
		// Solid simple backdrop so the menu stays readable without blending setup.
		PixelText::pixelQuad(SCREEN_WIDTH * .5f, 550, 600, 450, Vector3{ .08f });
		const auto centered = [](const std::string& label, float top, float size,
			const Vector3& color) {
			const float x = (SCREEN_WIDTH - float(label.size()) * 6 * size) * .5f;
			PixelText::draw(label, x, top, size, color);
		};
		centered("PAUSED", 730, 7, Vector3{ 1.0f });
		for (int i = 0; i < 3; ++i)
		{
			const Vector3 color = i == choice ? Vector3{ 1,.88f,.12f } : Vector3{ 1.0f };
			centered(pauseLabels[i], pauseTop - i * pauseSpacing, pausePixel, color);
		}
		centered("ESC - CONTINUE", 310, 2, Vector3{ 1.0f });
	}
private:
	const bool& paused;
	const int& choice;
};
}

void Scene_Start::processKeyInput()
{
	KeyManager& keyManager{ KeyManager::getInstance() };

	// 디버그용 키
	if (keyManager.getKeyState(KEY::F1) == KEY_STATE::TAP)
	{
		showBG = !showBG;
	}

	if (keyManager.getKeyState(KEY::F2) == KEY_STATE::TAP)
	{
		showAxis = !showAxis;
	}

	if (keyManager.getKeyState(KEY::F3) == KEY_STATE::TAP)
	{
		showGridXZ = !showGridXZ;
	}

	if (keyManager.getKeyState(KEY::F4) == KEY_STATE::TAP)
	{
		showGridYZ = !showGridYZ;
	}

	if (keyManager.getKeyState(KEY::F5) == KEY_STATE::TAP)
	{
		showGridXY = !showGridXY;
	}

	if (keyManager.getKeyState(KEY::F6) == KEY_STATE::TAP)
	{
		showTrajectory = !showTrajectory;
	}

	if (keyManager.getKeyState(KEY::F7) == KEY_STATE::TAP)
	{
		showCollider = !showCollider;
	}

	if (keyManager.getKeyState(KEY::F9) == KEY_STATE::TAP)
	{
		setCamera("top");
	}

	if (keyManager.getKeyState(KEY::F10) == KEY_STATE::TAP)
	{
		setCamera("side");
	}

	if (keyManager.getKeyState(KEY::F11) == KEY_STATE::TAP)
	{
		setCamera("pitcher");
	}

	if (keyManager.getKeyState(KEY::F12) == KEY_STATE::TAP)
	{
		setCamera("batter");
	}
}

Vector3 Scene_Start::getWorldMousePos() const
{
	Camera* camera{ Camera::getCurCamera() };
	Vector3 mousePos{ KeyManager::getInstance().getMousePos(), -1.0f };
	mousePos.y = SCREEN_HEIGHT - mousePos.y;
	float aspact{ (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT };
	float fovy{ camera->getFovy() };

	Vector3 cameraSpaceMouseDir{};
	cameraSpaceMouseDir.x = (2.0f * mousePos.x / SCREEN_WIDTH - 1.0f) * (glm::tan(glm::radians(fovy / 2.0f)) * aspact);
	cameraSpaceMouseDir.y = (1.0f - 2.0f * mousePos.y / SCREEN_HEIGHT) * glm::tan(glm::radians(fovy / 2.0f));
	cameraSpaceMouseDir.z = -1.0f;

	Matrix4 viewMatrix{ camera->getViewMatrix() };
	Matrix4 invViewMatrix{ glm::inverse(viewMatrix) };

	Vector3 worldSpaceMouseDir{ invViewMatrix * Vector4(cameraSpaceMouseDir, 0.0f) };

	Vector3 cameraPos{ camera->getPos() };
	Vector3 worldSpaceMousePos{ cameraPos + worldSpaceMouseDir * ((-cameraPos.z) / worldSpaceMouseDir.z) };
	return worldSpaceMousePos;
}

void Scene_Start::update()
{	
	if (restarting) return;
	auto& game = GameManager::getInstance();
	if (game.getGameState() == GAME_STATE::GAME_OVER)
	{
		if (!finished)
		{
			finished = true;
			paused = false;
			return;
		}
		processResultInput();
		return;
	}
	if (KeyManager::getInstance().getKeyState(KEY::ESC) == KEY_STATE::TAP)
	{
		paused = !paused;
		pauseChoice = 0;
		previousPauseMouse = KeyManager::getInstance().getMousePos();
		return;
	}
	if (paused)
	{
		processPauseInput();
		return;
	}
	game.update(TimeManager::getInstance().getDeltaTime());
	if (game.getGameState() == GAME_STATE::GAME_OVER)
	{
		finished = true;
		paused = false;
		return;
	}
	Scene::update();

}

void Scene_Start::processResultInput()
{
	auto& keys = KeyManager::getInstance();
	auto* window = Core::getInstance().getWindow();
	int width{}, height{};
	double cursorX{}, cursorY{};
	glfwGetWindowSize(window, &width, &height);
	glfwGetCursorPos(window, &cursorX, &cursorY);
	const Vector2 mouse = width > 0 && height > 0
		? Vector2{ float(cursorX / width * SCREEN_WIDTH),
			float((1.0 - cursorY / height) * SCREEN_HEIGHT) }
		: Vector2{ -1.0f,-1.0f };
	const int hovered = resultHovered(mouse);
	const bool clicked = hovered >= 0 && keys.getKeyState(KEY::MOUSE_L) == KEY_STATE::TAP;
	if (hovered >= 0 && (mouse != previousResultMouse || clicked))
		resultChoice = hovered;
	previousResultMouse = mouse;
	if (keys.getKeyState(KEY::UP) == KEY_STATE::TAP
		|| keys.getKeyState(KEY::DOWN) == KEY_STATE::TAP)
		resultChoice = 1 - resultChoice;
	if (clicked) resultChoice = hovered;
	const bool back = keys.getKeyState(KEY::ESC) == KEY_STATE::TAP;
	if (!clicked && !back && keys.getKeyState(KEY::ENTER) != KEY_STATE::TAP)
		return;

	restarting = true;
	changeScene(back || resultChoice == 1 ? SCENE_TYPE::TITLE : SCENE_TYPE::START);
}

void Scene_Start::processPauseInput()
{
	auto& keys = KeyManager::getInstance();
	auto* window = Core::getInstance().getWindow();
	int width{}, height{};
	double cursorX{}, cursorY{};
	glfwGetWindowSize(window, &width, &height);
	glfwGetCursorPos(window, &cursorX, &cursorY);
	const Vector2 mouse = width > 0 && height > 0
		? Vector2{ float(cursorX / width * SCREEN_WIDTH),
			float((1.0 - cursorY / height) * SCREEN_HEIGHT) }
		: Vector2{ -1.0f,-1.0f };
	const int hovered = pauseHovered(mouse);
	const bool clicked = hovered >= 0 && keys.getKeyState(KEY::MOUSE_L) == KEY_STATE::TAP;
	if (hovered >= 0 && (mouse != previousPauseMouse || clicked))
		pauseChoice = hovered;
	previousPauseMouse = mouse;
	if (keys.getKeyState(KEY::UP) == KEY_STATE::TAP)
		pauseChoice = (pauseChoice + 2) % 3;
	if (keys.getKeyState(KEY::DOWN) == KEY_STATE::TAP)
		pauseChoice = (pauseChoice + 1) % 3;
	if (clicked) pauseChoice = hovered;
	if (!clicked && keys.getKeyState(KEY::ENTER) != KEY_STATE::TAP)
		return;

	if (pauseChoice == 0)
		paused = false;
	else if (pauseChoice == 1)
	{
		restarting = true;
		changeScene(SCENE_TYPE::START);
	}
	else
	{
		restarting = true;
		changeScene(SCENE_TYPE::TITLE);
	}
}

void Scene_Start::drawBG() const
{
	sky.render();

	if (showAxis)
	{
		Scene::drawAxis();
	}
	Scene::drawGrid(showGridXZ, showGridYZ, showGridXY);

}

void Scene_Start::enter()
{
	finished = false;
	resultChoice = 0;
	previousResultMouse = Vector2{ -1.0f,-1.0f };
	paused = false;
	restarting = false;
	pauseChoice = 0;
	auto& game = GameManager::getInstance();
	game.init(game.getGameMode(), game.getDifficulty());
	createUI(new ScoreBoard(), UI_GROUP::DEFAULT);
	createUI(new PauseMenu(paused, pauseChoice), UI_GROUP::BUTTON);
	createUI(new ResultMenu(resultChoice), UI_GROUP::BUTTON);

	// 스트라이크 존
	StrikeZone* strikeZone = new StrikeZone();
	createObject(strikeZone, OBJECT_GROUP::STRIKE_ZONE);

	// 경기장
	Park* park = new Park();
	createObject(park, OBJECT_GROUP::DEFAULT);
	
	// 투수
	Pitcher* pitcher = new Pitcher();
	createObject(pitcher, OBJECT_GROUP::DEFAULT);

	// 타자
	Bat* bat = new Bat();
	Batter* batter = new Batter(*bat);
	batter->setPos(Vector3{ 0.8f,0.0f,-0.4f });
	createObject(batter, OBJECT_GROUP::DEFAULT);
	createObject(bat, OBJECT_GROUP::BAT);

	// 카메라 초기화
	Camera* topViewCamera = new Camera(Vector3(0.0f, 50.0f, -55.0f), Vector3(0.0f, 0.0f, -55.0f), Vector3(0.0f, 0.0f, -1.0f), true);
	Camera* sideViewCamera = new Camera(Vector3(5.0f, 1.5f, 1.5f), Vector3(0.0f, 1.0f, -3.0f));
	Camera* batterViewCamera = new Camera(Vector3(0.0f, 1.0f, 3.0f), Vector3(0.0f, 1.0f, 0.0f));
	Camera* pitcherViewCamera = new Camera(Vector3(-2.6f, 2.5f, -38.0f), Vector3(0.0f, 0.8f, 0.0f), 11.0f);

	addCamera("top", topViewCamera);
	addCamera("side", sideViewCamera);
	addCamera("batter", batterViewCamera);
	addCamera("pitcher", pitcherViewCamera);

	setCamera(GameManager::getInstance().getGameMode() == GAME_MODE::PITCHER ? "pitcher" : "batter");

	CollisionManager::getInstance().checkCollisionGroup(OBJECT_GROUP::BALL, OBJECT_GROUP::BAT);
}

void Scene_Start::exit()
{
	CollisionManager::getInstance().reset();
	reset();

	cameras.clear();
}

void Scene_Start::addCamera(const string& name, Camera* camera)
{
	auto iter = cameras.find(name);

	if (cameras.end() == iter)
	{
		cameras.insert(make_pair(name, camera));
		createObject(camera, OBJECT_GROUP::CAMERA);
	}
}

void Scene_Start::setCamera(const string& name)
{
	auto iter = cameras.find(name);
	if (cameras.end() != iter)
	{
		iter->second->useCamera();
	}
}
