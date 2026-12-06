#include "pch.h"
#include "GameManager.h"

void GameManager::init(GAME_MODE mode, DIFFICULTY level)
{
	gameMode = mode;
	difficulty = level;
	swungThisPitch = false;
	resultTime = 0.0f;

	gameState = GAME_STATE::READY;
	pitchResult = PITCH_RESULT::NONE;

	ballCount = 0;
	strikeCount = 0;

	plateAppearance = 1; // 현재 타석
	pitcherScore = 0;
	batterScore = 0;
}

void GameManager::processResult(PITCH_RESULT result, float distanceMeters)
{
	// 결과 표시 중 중복판정과 게임 종료 후 판정을 방지한다
	if (gameState == GAME_STATE::RESULT || gameState == GAME_STATE::GAME_OVER)
		return;

	battedDistance = distanceMeters;
	switch (result) 
	{
	case PITCH_RESULT::STRIKE:
		++strikeCount;

		if (strikeCount >= 3)
		{
			result = PITCH_RESULT::STRIKE_OUT;
			++pitcherScore;
		}
		break;

	case PITCH_RESULT::BALL:
		++ballCount;

		if (ballCount >= 4) 
		{
			result = PITCH_RESULT::WALK;
			++batterScore;
		}
		break;
	
	case PITCH_RESULT::FOUL:
		if (strikeCount < 2)
			++strikeCount;
		break;

	case PITCH_RESULT::HIT:
	case PITCH_RESULT::WALK:
		++batterScore;
		break;

	case PITCH_RESULT::BATTED_OUT:
	case PITCH_RESULT::STRIKE_OUT:
		++pitcherScore;
		break;

	default:
		return;
	}
	pitchResult = result;
	resultTime = 0.0f;
	gameState = GAME_STATE::RESULT;

}

void GameManager::update(float dt)
{
	if (gameState != GAME_STATE::RESULT)
		return;

	resultTime += dt;
	if (resultTime >= 1.2f)
		advanceAfterResult();
}

void GameManager::advanceAfterResult()
{
	if (gameState != GAME_STATE::RESULT)
		return;

	const bool batterFinished =
		pitchResult == PITCH_RESULT::HIT
		|| pitchResult == PITCH_RESULT::BATTED_OUT
		|| pitchResult == PITCH_RESULT::STRIKE_OUT
		|| pitchResult == PITCH_RESULT::WALK;

	if (batterFinished)
	{
		nextBatter();
		return;
	}

	// 볼, 스트라이크, 파울은 카운트를 유지한다.
	pitchResult = PITCH_RESULT::NONE;
	gameState = GAME_STATE::READY;
}

void GameManager::nextBatter()
{
	if (gameState != GAME_STATE::RESULT)
		return;

	// 타석을 끝내는 결과에서만 진행한다.
	if (pitchResult != PITCH_RESULT::HIT
		&& pitchResult != PITCH_RESULT::BATTED_OUT
		&& pitchResult != PITCH_RESULT::STRIKE_OUT
		&& pitchResult != PITCH_RESULT::WALK)
		return;

	if (plateAppearance >= MAX_PLATE_APPEARANCE)
	{
		gameState = GAME_STATE::GAME_OVER;
		return;
	}

	++plateAppearance;

	ballCount = 0;
	strikeCount = 0;
	pitchResult = PITCH_RESULT::NONE;
	gameState = GAME_STATE::READY;
}

bool GameManager::startPitch()
{
	if (gameState != GAME_STATE::READY)
		return false;

	swungThisPitch = false;
	pitchResult = PITCH_RESULT::NONE; // 투구 결과 초기화
	gameState = GAME_STATE::PITCHING; // 투구 상태로 변경

	return true; // 투구 시작 가능
}

void GameManager::startBattedBall()
{
	if (gameState != GAME_STATE::PITCHING) // 투구 상태가 아닐 경우 진행하지 않는다
		return;

	gameState = GAME_STATE::BATTED_BALL;// 타구 진행 상태로 변경
}
