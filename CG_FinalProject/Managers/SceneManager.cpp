#include "pch.h"
#include "Managers/SceneManager.h"
#include "Scenes/Scene_Start.h"
#include "Scenes/Scene_Title.h"

SceneManager::SceneManager()
	: scene()
	, curScene(nullptr)
{
}

void SceneManager::init()
{
	scene[(int)SCENE_TYPE::START] = new Scene_Start;
	scene[(int)SCENE_TYPE::TITLE] = new Scene_Title;

	curScene = scene[(int)SCENE_TYPE::TITLE];
	curScene->enter();
}

void SceneManager::update()
{
	curScene->update();
}

void SceneManager::finalUpdate()
{
	curScene->finalUpdate();
}

void SceneManager::render() const
{
	curScene->render();
}

void SceneManager::changeScene(SCENE_TYPE nextScene)
{
	curScene->exit();
	curScene = scene[(int)nextScene];
	curScene->enter();
}
