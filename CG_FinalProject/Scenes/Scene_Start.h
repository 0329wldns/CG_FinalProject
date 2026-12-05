#pragma once
#include "pch.h"
#include "Scenes/Scene.h"
#include "Objects/Camera.h"
#include "Objects/Ball.h"
#include "UI/Park.h"
#include "UI/Sky.h"
#include "UI/MousePointer.h"

// 시작 씬 (타이틀 화면 / 모드 및 난이도 선택), *(현재는 인게임 테스트 용)*
class Scene_Start : public Scene
{
public:
	Scene_Start() = default;
	~Scene_Start() = default;

	// 시작 씬 전용 키 입력 처리 (모드 선택 등)
	void processKeyInput() override;

	// 스크린 공간의 마우스 좌표를 월드 공간의 XY평면상 좌표로 변환하여 반환
	Vector3 getWorldMousePos() const;

	// 씬 로직 업데이트 (오브젝트 업데이트를 위해 내부에서 Scene::update() 호출 필수)
	void update() override;
	bool isPaused() const override { return paused || restarting || finished; }

	// 시작 화면 배경 그리기
	void drawBG() const override;

	// 씬 진입 시 초기 오브젝트(UI 버튼, 텍스트 등) 생성
	void enter() override;

	// 씬 탈출 시 리소스 정리
	void exit() override;

	// 공 궤적 표시 여부 반환
	bool isShowTrajectory() const { return showTrajectory; }

	// 배경 표시 여부 반환
	bool isShowBG() const { return showBG; }

	// 충돌체 표시 여부 반환
	bool isShowCollider() const { return showCollider; }

	void addCamera(const string& name, Camera* camera);
	void setCamera(const string& name);

private:
	void processPauseInput();
	void processResultInput();
	bool finished{ false };
	int resultChoice{ 0 };
	Vector2 previousResultMouse{ -1.0f,-1.0f };
	bool paused{ false };
	bool restarting{ false };
	int pauseChoice{ 0 };
	Vector2 previousPauseMouse{ -1.0f,-1.0f };
	Sky sky;
	map<string, Camera*> cameras;	// 카메라를 이름, Camera 포인터로 매핑

	// 디버그용 플래그들
	bool showAxis{ false };
	bool showGridXZ{ false };
	bool showGridYZ{ false };
	bool showGridXY{ false };
	bool showBG{ true };
	bool showTrajectory{ false };
	bool showCollider{ false };
};
