#pragma once
#include "pch.h"
#include "Singleton.h"
#include "Constants.h"

class GameManager : public Singleton<GameManager>
{
    friend class Singleton<GameManager>;

public:
    // 게임 초기화
    void init(GAME_MODE mode, DIFFICULTY level);

    // 결과 표시 시간을 갱신한다.
    void update(float dt);

    bool startPitch();
    void startBattedBall();

    // 투구 결과 처리
    void processResult(PITCH_RESULT result, float distanceMeters = 0.0f);
    float getBattedDistance() const { return battedDistance; }

    // 다음 타석 진행
    void nextBatter();
	void advanceAfterResult(); // 결과 표시 후 진행

    // 이번 투구에서 스윙했는지 기록한다.
    void recordSwing()
    {
        if (gameState == GAME_STATE::PITCHING)
            swungThisPitch = true;
    }

    bool hasSwungThisPitch() const { return swungThisPitch; }

    // 게임 정보 반환 
	GAME_MODE getGameMode() const { return gameMode; }  // 현재 게임 모드
	DIFFICULTY getDifficulty() const { return difficulty; } // 현재 난이도
	GAME_STATE getGameState() const { return gameState; } // 현재 게임 상태
	PITCH_RESULT getPitchResult() const { return pitchResult; } // 현재 투구 결과

    // 카운트 및 점수 반환
	int getBallCount() const { return ballCount; } // 현재 볼 카운트
	int getStrikeCount() const { return strikeCount; } // 현재 스트라이크 카운트
	int getPlateAppearance() const { return plateAppearance; } // 현재 타석
	int getPitcherScore() const { return pitcherScore; } // 현재 투수 점수
	int getBatterScore() const { return batterScore; } // 현재 타자 점수



private:
    GameManager() = default;
    ~GameManager() = default;

private:
    GAME_MODE gameMode{ GAME_MODE::PITCHER };
    DIFFICULTY difficulty{ DIFFICULTY::EASY };
    GAME_STATE gameState{ GAME_STATE::READY };
    PITCH_RESULT pitchResult{ PITCH_RESULT::NONE };

    int ballCount{};
    int strikeCount{};
    bool swungThisPitch{ false };
    float battedDistance{};
    float resultTime{ 0.0f };

    int plateAppearance{ 1 }; // 현재 타석
    int pitcherScore{};
    int batterScore{};

	static constexpr int MAX_PLATE_APPEARANCE = 5; // 최대 타석 수
};
