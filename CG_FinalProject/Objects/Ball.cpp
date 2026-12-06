#include "pch.h"
#include "Objects/Ball.h"
#include "Managers/MeshManager.h"
#include "Managers/ShaderManager.h"
#include "Managers/TimeManager.h"
#include "Constants.h"
#include "EventFunc.h"
#include "Scenes/Scene_Start.h"
#include "Managers/SceneManager.h"
#include "Managers/GameManager.h"
#include "Objects/Bat.h"
#include "Objects/Camera.h"

Ball::Ball(float _speed, Vector3 _destination, Vector3 _midPos, PITCH_TYPE _pitchType)
	: Ball(_speed, _destination, _midPos, _pitchType, Vector3(0.0f, 1.7f, MOUND_Z))
{
}

Ball::Ball(float _speed, Vector3 _destination, Vector3 _midPos, PITCH_TYPE _pitchType, Vector3 releasePosition)
	: speed(_speed)
	, destination(_destination)
	, pitchType(_pitchType)
{
	startPos = releasePosition;

	setPos(startPos);
	setScale(Vector3{ 0.0365f, 0.0365f, 0.0365f });

	std::vector<std::array<float, 3>> trajectoryVertices;
	trajectoryVertices.reserve(50);
	if (pitchType == PITCH_TYPE::STRAIGHT)
	{
		for (float t = 0.0f; t <= 1.0f; t += 0.02f)
		{
			Vector3 pos{ (1.0f - t) * startPos + t * destination };

			trajectoryVertices.push_back({ pos.x, pos.y, pos.z });
		}
	}
	else
	{
		midControlPoint = (_midPos - ((1.0f - 0.5f) * (1.0f - 0.5f) * startPos
			+ 0.5f * 0.5f * destination)) / (2.0f * 0.5f * (1.0f - 0.5f));

		for (float t = 0.0f; t <= 1.0f; t += 0.02f)
		{
			Vector3 pos{ (1.0f - t) * (1.0f - t) * startPos
				+ 2.0f * (1.0f - t) * t * midControlPoint
				+ t * t * destination };

			trajectoryVertices.push_back({ pos.x, pos.y, pos.z });
		}
	}

	glGenVertexArrays(1, &trajectoryVAO);
	glGenBuffers(1, &trajectoryVBO);

	glBindVertexArray(trajectoryVAO);
	glBindBuffer(GL_ARRAY_BUFFER, trajectoryVBO);
	glBufferData(GL_ARRAY_BUFFER, trajectoryVertices.size() * sizeof(std::array<float, 3>), trajectoryVertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	createCollider();
	getCollider()->setScale(getScale() * 2.0f);
}

Ball::Ball(Vector3 hitPos, Vector3 _direction, float accuracy)
	: direction( _direction )
	, startPos( hitPos )
{
	isHit = true;
	isFlying = true;
	setPos(startPos);
	setScale(Vector3{ 0.0365f, 0.0365f, 0.0365f });

	const static float maxDistance{ 120.0f };

	destination = startPos + direction * maxDistance * accuracy;
	destination.y = 0.0f;
	midControlPoint = (startPos + destination) * 0.5f;
	midControlPoint.y += 50.0f * accuracy;

	bool isGoodHit{ accuracy >= 0.2f };

	pitchType = isGoodHit ? PITCH_TYPE::CURVE : PITCH_TYPE::STRAIGHT;

	float distance{ glm::distance(startPos, destination) };
	speed = 18.0f + 312.0f * glm::pow(glm::max(0.0f, 1.0f - distance / maxDistance), 4.0f);

	// 공 궤적 정점 버퍼 세팅
	std::vector<std::array<float, 3>> trajectoryVertices;
	trajectoryVertices.reserve(50);

	if (pitchType == PITCH_TYPE::STRAIGHT)
	{
		for (float t = 0.0f; t <= 1.0f; t += 0.02f)
		{
			Vector3 pos{ (1.0f - t) * startPos + t * destination };

			trajectoryVertices.push_back({ pos.x, pos.y, pos.z });
		}
	}
	else
	{
		for (float t = 0.0f; t <= 1.0f; t += 0.02f)
		{
			Vector3 pos{ (1.0f - t) * (1.0f - t) * startPos
				+ 2.0f * (1.0f - t) * t * midControlPoint
				+ t * t * destination };

			trajectoryVertices.push_back({ pos.x, pos.y, pos.z });
		}
	}

	glGenVertexArrays(1, &trajectoryVAO);
	glGenBuffers(1, &trajectoryVBO);

	glBindVertexArray(trajectoryVAO);
	glBindBuffer(GL_ARRAY_BUFFER, trajectoryVBO);
	glBufferData(GL_ARRAY_BUFFER, trajectoryVertices.size() * sizeof(std::array<float, 3>), trajectoryVertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

Ball::~Ball()
{
	if (isFlying)
	{
		Camera::getCurCamera()->setTarget(nullptr);

		cout << "날아간 거리: " << glm::distance(Vector2(startPos.x, startPos.z), Vector2(destination.x, destination.z)) << "m" << endl;
		cout << "채공 시간: " << accTime << "초" << endl;
	}
	else
	{
		cout << "구속: " << speed << "km/h" << endl;

		string pitchName{};
		switch (pitchType)
		{
		case PITCH_TYPE::STRAIGHT:
			cout << "직구" << endl;
			break;
		case PITCH_TYPE::CURVE:
			cout << "커브" << endl;
			break;
		case PITCH_TYPE::SLIDER:
			cout << "슬라이더" << endl;
			break;
		case PITCH_TYPE::FORK:
			cout << "포크" << endl;
			break;
		}
	}
	cout << "===============================" << endl;
}

void Ball::update()
{
	float dt{ TimeManager::getInstance().getDeltaTime() };

	accTime += dt;

	Vector3 myPos{};

	if (pitchType == PITCH_TYPE::STRAIGHT)
	{
		myPos = (1.0f - t) * startPos + t * destination;

		direction = glm::normalize(destination - startPos);
	}
	else
	{
		myPos = (1.0f - t) * (1.0f - t) * startPos
			+ 2.0f * (1.0f - t) * t * midControlPoint
			+ t * t * destination;

		direction = 2.0f * (1.0f - t) * (midControlPoint - startPos)
			+ 2.0f * t * (destination - midControlPoint);
		direction = glm::normalize(direction);
	}

	t += dt * speed / 66.384f;

	// The batted-ball curve reaches its first ground contact at t = 1.
	if (isHit && t >= 1.0f)
	{
		auto& game = GameManager::getInstance();
		if (game.getGameState() == GAME_STATE::BATTED_BALL)
		{
			// Home is the origin, and fair territory opens along -Z.
			const bool fair = destination.z <= 0.0f
				&& glm::abs(destination.x) <= -destination.z;
			const float distanceSquared = destination.x * destination.x
				+ destination.z * destination.z;
			const PITCH_RESULT result = !fair ? PITCH_RESULT::FOUL
				: distanceSquared >= FIELD::HIT_RADIUS * FIELD::HIT_RADIUS
				? PITCH_RESULT::HIT : PITCH_RESULT::BATTED_OUT;
			game.processResult(result, glm::distance(Vector2(startPos.x, startPos.z), Vector2(destination.x, destination.z)));
		}
		setPos(destination);
		deleteObject(this);
		return;
	}

	if (t > 1.1f)
	{
		auto& game = GameManager::getInstance();
		if (!isHit && game.getGameState() == GAME_STATE::PITCHING)
		{
			const float halfWidth = STRIKE_ZONE::WIDTH * 0.5f;
			const float halfHeight = STRIKE_ZONE::HEIGHT * 0.5f;
			const bool insideZone =
				glm::abs(destination.x - STRIKE_ZONE::CENTER.x) <= halfWidth
				&& glm::abs(destination.y - STRIKE_ZONE::CENTER.y) <= halfHeight;
			const bool strike = game.hasSwungThisPitch() || insideZone;
			game.processResult(strike ? PITCH_RESULT::STRIKE : PITCH_RESULT::BALL);
		}

		deleteObject(this);
		return;
	}

	if (isFlying && t >= 0.9f)
	{
		Camera::getCurCamera()->setZoomIn(false);
	}

	setPos( myPos );
}

void Ball::render() const
{
	Scene_Start* curScene{ static_cast<Scene_Start*>(SceneManager::getInstance().getCurScene()) };
	Vector3 myPos{ getPos() };
	Vector3 myScale{ getScale() };

	// 공 궤적 렌더링
	if (curScene->isShowTrajectory() || isFlying)
	{
		ShaderManager::getInstance().setMat4("default", "model", Matrix4{ 1.0f });
		ShaderManager::getInstance().setFloat("default", "transparency", 0.5f);
		glPointSize(3.0f);
		glBindVertexArray(trajectoryVAO);
		glDrawArrays(GL_POINTS, 0, 50);
		glBindVertexArray(0);
	}

	// 공 렌더링
	Matrix4 ballModel{ 1.0f };

	ballModel = glm::translate(ballModel, myPos);
	ballModel = glm::scale(ballModel, getScale());

	ShaderManager::getInstance().setMat4("default", "model", ballModel);
	ShaderManager::getInstance().setFloat("default", "transparency", 1.0f);
	ShaderManager::getInstance().setVec3("default", "color", COLOR_WHITE);

	MeshManager::getInstance().drawMesh("sphere");

	// 공 윤곽선 랜더링
	Matrix4 outlineModel{ 1.0f };
	Camera* curCamera{ Camera::getCurCamera() };
	Matrix4 viewMatrix{ curCamera->getViewMatrix() };
	Matrix4 billboardMatrix{ 1.0f };

	billboardMatrix = glm::inverse(viewMatrix);
	billboardMatrix[3][0] = 0.0f;
	billboardMatrix[3][1] = 0.0f;
	billboardMatrix[3][2] = 0.0f;

	outlineModel = glm::translate(outlineModel, myPos);
	outlineModel = outlineModel * billboardMatrix;
	outlineModel = glm::scale(outlineModel, myScale);

	ShaderManager::getInstance().setMat4("default", "model", outlineModel);
	ShaderManager::getInstance().setFloat("default", "transparency", 1.0f);
	ShaderManager::getInstance().setVec3("default", "color", COLOR_BLACK);

	MeshManager::getInstance().drawCircle(true);

	// 공 그림자 렌더링
	Matrix4 shadowModel{ 1.0f };

	shadowModel = glm::translate(shadowModel, Vector3{ myPos.x, 0.01f, myPos.z });
	shadowModel = glm::rotate(shadowModel, glm::radians(-90.0f), Vector3{ 1.0f, 0.0f, 0.0f });
	shadowModel = glm::scale(shadowModel, myScale);

	ShaderManager::getInstance().setMat4("default", "model", shadowModel);
	ShaderManager::getInstance().setFloat("default", "transparency", 0.5f);
	ShaderManager::getInstance().setVec3("default", "color", COLOR_BLACK);

	MeshManager::getInstance().drawCircle();

	// 공 도착위치 렌더링
	if (!isHit && t >= 0.0f)
	{
		Matrix4 destinationModel{ 1.0f };
		destinationModel = glm::translate(destinationModel, destination);
		destinationModel = glm::scale(destinationModel, myScale);
		ShaderManager::getInstance().setMat4("default", "model", destinationModel);
		ShaderManager::getInstance().setFloat("default", "transparency", 0.5f);
		ShaderManager::getInstance().setVec3("default", "color", COLOR_YELLOW);
		MeshManager::getInstance().drawMesh("sphere");
	}

	Scene_Start* scene{ static_cast<Scene_Start*>(SceneManager::getInstance().getCurScene()) };

	// 공 충돌체, 방향벡터 렌더링
	if (scene->isShowCollider())
	{
		Matrix4 directionModel{ 1.0f };

		glm::vec3 fromDir{ 1.0f, 0.0f, 0.0f };

		float cosTheta{ glm::clamp(glm::dot(fromDir, direction), -1.0f, 1.0f) };
		float angleRad{ std::acos(cosTheta) };
		glm::vec3 axis{ glm::cross(fromDir, direction) };

		directionModel = glm::translate(directionModel, getPos());
		if (glm::length(axis) > 1e-6f)
		{
			directionModel = glm::rotate(directionModel, angleRad, glm::normalize(axis));
		}
		directionModel = glm::scale(directionModel, Vector3{ 1.0f, 1.0f, 1.0f });

		ShaderManager::getInstance().setMat4("default", "model", directionModel);
		ShaderManager::getInstance().setFloat("default", "transparency", 1.0f);
		ShaderManager::getInstance().setVec3("default", "color", COLOR_BLUE);

		MeshManager::getInstance().drawLine();

		componantRender();
	}
}

void Ball::onCollisionEnter(Collider* other)
{
	if (isHit) return;

	Object* otherObj{ other->getObj() };

	if (dynamic_cast<Bat*>(otherObj))
	{
		Bat* bat{ static_cast<Bat*>(otherObj) };// Bat 객체로 캐스팅
		Vector3 otherPos{ other->getPos() };

		auto& game = GameManager::getInstance(); // GameManager 인스턴스 가져오기
		if (game.getGameState() != GAME_STATE::PITCHING) // 투구 상태가 아닐 경우 진행하지 않는다
			return;

		// 같은 공이 중복으로 타격 처리되지 않게 한다.
		isHit = true;
		game.startBattedBall(); // 타구 진행 상태로 변경

		deleteObject(this); // 공 삭제

		Vector3 hitPos{ getCollider()->getPos() };

		Vector3 swingDirection{ bat->getSwingDirection() };

		float dirAccuracy{ glm::pow(glm::max(0.0f, glm::dot(glm::normalize(Vector2{ swingDirection.x, swingDirection.z }), -glm::normalize(Vector2{ direction.x, direction.z }))), 2.0f) };

		Vector3 myScale{ getCollider()->getScale() };
		Vector3 otherScale{ other->getScale() };

		float maxDistance{ glm::length(Vector2(myScale.x, myScale.y) / 2.0f + Vector2(otherScale.x, otherScale.y) / 2.0f) };
		float distance{ glm::distance(Vector2(hitPos.x, hitPos.y), Vector2(otherPos.x, otherPos.y)) };
		float posAccuracy{ glm::max(0.0f, 1.0f - distance / maxDistance) };

		cout << "위치 정확도: " << posAccuracy * 100.0f << "%, 방향 정확도 : " << dirAccuracy * 100.0f << "%" << endl;

		float accuracy{ dirAccuracy * posAccuracy };

		cout << "정확도: " << accuracy * 100.0f << "%" << endl;

		Ball* hitBall = new Ball(hitPos, glm::normalize(-direction + swingDirection), accuracy);
		createObject(hitBall, OBJECT_GROUP::BALL);

		// 카메라 이동
		if (accuracy >= 0.2f)
		{
			Camera::getCurCamera()->setTarget(hitBall, GameManager::getInstance().getGameMode() == GAME_MODE::BATTER);
		}
	}
}
