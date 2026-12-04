#pragma once
#include "pch.h"

// 프로그램 및 윈도우 타이틀 이름
static const char PROGRAM_NAME[] { "BaseBall Simulation" };

// 난수 생성기 유틸리티
static random_device rd{};
static mt19937 gen(rd());
static uniform_int_distribution<int> intDist(1, 10000);
static uniform_real_distribution<float> realDist(0.0f, 1.0f);

// 윈도우 해상도 및 카메라 최대 가시 범위
static const int SCREEN_WIDTH = 1920;
static const int SCREEN_HEIGHT = 1080;
static const float VISIBLE_RANGE = 300.0f;
static const float FOVY = 60.0f;

// 자주 사용하는 기본 색상 벡터 정의 (RGB 0.0f ~ 1.0f)
static const Color COLOR_RED{ 1.0f, 0.0f, 0.0f };
static const Color COLOR_ORANGE{ 1.0f, 0.5f, 0.0f };
static const Color COLOR_YELLOW{ 1.0f, 1.0f, 0.0f };
static const Color COLOR_GREEN{ 0.0f, 1.0f, 0.0f };
static const Color COLOR_BLUE{ 0.0f, 0.0f, 1.0f };
static const Color COLOR_PURPLE{ 0.5f, 0.0f, 1.0f };
static const Color COLOR_CYAN{ 0.0f, 1.0f, 1.0f };
static const Color COLOR_MAGENTA{ 1.0f, 0.0f, 1.0f };
static const Color COLOR_BLACK{ 0.0f, 0.0f, 0.0f };
static const Color COLOR_GRAY{ 0.5f, 0.5f, 0.5f };
static const Color COLOR_WHITE{ 1.0f, 1.0f, 1.0f };

// 등록된 씬 식별자 (새로운 씬을 만들 때 END 앞에 항목을 추가)
enum class SCENE_TYPE
{
	START,		// 게임 화면
	TITLE,		// 타이틀 및 모드 선택 화면

	END			// 씬 개수 파악용
};

// 월드 오브젝트 충돌 및 렌더링 레이어 그룹 (END 앞에 추가)
enum class OBJECT_GROUP
{
	DEFAULT,	// 일반 배경 및 기타 오브젝트
	CAMERA,		// 카메라 관련 오브젝트
	BALL,		// 야구공
	BAT,		// 야구 배트
	STRIKE_ZONE,	// 스트라이크 존

	END			// 그룹 개수 파악용
};

// 2D UI 렌더링 레이어 그룹 (END 앞에 추가)
// UI는 깊이 테스트 빼고, 오브젝트 보다 나중에 랜더링 함 -> 맨 위에 그려짐
enum class UI_GROUP
{
	DEFAULT,	// 일반 2D HUD 패널, 텍스트
	BUTTON,		// 클릭 가능한 버튼 UI
	MOUSE_POINTER,	// 마우스 포인터 UI

	END			// 그룹 개수 파악용
};

// 플레이어 게임 모드
enum class GAME_MODE
{
	PITCHER,		// 투수 모드
	BATTER,			// 타자 모드
	END				// 모드 개수 파악용	
};

// ai 난이도
enum class DIFFICULTY
{
	EASY,
	HARD,
	END
};

// 투구 및 타격 판정 결과
enum class GAME_STATE 
{
	READY,          // 투구 준비
	PITCHING,       // 투구 진행
	BATTED_BALL,    // 타구 진행
	RESULT,         // 판정 결과 표시
	GAME_OVER,      // 경기 종료
	END

};

// 투구 및 타격 판정 결과
enum class PITCH_RESULT
{
	NONE,
	STRIKE,
	BALL,
	FOUL,
	HIT,
	BATTED_OUT, // 타구 아웃
	STRIKE_OUT, // 삼진
	WALK,		// 볼넷
	END
};

static const float MOUND_Z = -18.44f;

namespace FIELD
{
	static constexpr float BASE_AXIS_OFFSET = 19.397f;
	static constexpr float HIT_RADIUS = BASE_AXIS_OFFSET * 2.0f;
}

namespace STRIKE_ZONE
{
	static const float WIDTH{ 0.43f };
	static const float HEIGHT{ 0.517f };
	static const float DEPTH{ 0.01f };
	static const Vector3 CENTER{ 0.0f, 0.745f, 0.0f };
}
