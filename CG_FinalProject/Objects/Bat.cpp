#include "pch.h"
#include "Objects/Bat.h"
#include "Managers/MeshManager.h"
#include "Managers/ShaderManager.h"
#include "Constants.h"
#include "Scenes/Scene_Start.h"
#include "Managers/SceneManager.h"

Bat::Bat()
{
	createCollider();

	Collider* col = getCollider();
	col->setScale(Vector3{ 0.2f, 0.1f, 0.1f });
	col->setOffset(Vector3{ col->getScale().x / 2.0f, 0.0f, 0.0f });
}

void Bat::setPose(const Matrix4& transform)
{
	model = transform;
	setPos(Vector3(model[3]));

	Collider* col = getCollider();
	if (col)
	{
		if (swinging)
		{
			Matrix4 colModel{ 1.0f };
			Vector3 colOffset{ col->getOffset() };

			colModel = glm::translate(colModel, hitPos + colOffset * 2.0f);

			colModel = glm::translate(colModel, -colOffset);
			colModel = glm::rotate(colModel, glm::radians(swingAngle + 90.0f), Vector3{ 0.0f, 1.0f, 0.0f });
			colModel = glm::translate(colModel, colOffset);

			colModel = glm::scale(colModel, col->getScale());

			col->setModelMatrix(colModel);

			swingAngle = glm::degrees(glm::acos(glm::clamp(glm::dot(Vector3(1.0f, 0.0f, 0.0f), getSwingDirection()), -1.0f, 1.0f)));
		}
		else
		{
			col->setModelMatrix(glm::scale(Matrix4{ 1.0f }, Vector3{ 0.0f, 0.0f, 0.0f }));
			swingAngle = 0.0f;
		}
	}
	
}

void Bat::render() const
{
	auto& shader = ShaderManager::getInstance();
	shader.setMat4("default", "model", model);
	shader.setVec3("default", "color", Vector3{ 1.0f });
	shader.setFloat("default", "transparency", 1.0f);
	shader.setBool("default", "useTexture", false);
	MeshManager::getInstance().drawMesh("baseball_bat");

	Scene_Start* scene{ static_cast<Scene_Start*>(SceneManager::getInstance().getCurScene()) };

	// 배트 충돌체, 스윙방향벡터 렌더링
	if (scene->isShowCollider())
	{
		Matrix4 directionModel{ 1.0f };
		Matrix4 directionModel2{ 1.0f };

		glm::vec3 fromDir{ 1.0f, 0.0f, 0.0f };

		Vector3 swingDir{ getSwingDirection() };

		float cosTheta{ glm::clamp(glm::dot(fromDir, swingDir), -1.0f, 1.0f) };
		float angleRad{ std::acos(cosTheta) };
		glm::vec3 axis{ glm::cross(fromDir, swingDir) };

		directionModel = glm::translate(directionModel, getPos());
		directionModel2 = glm::translate(directionModel2, hitPos);

		if (glm::length(axis) > 1e-6f)
		{
			directionModel = glm::rotate(directionModel, angleRad, glm::normalize(axis));
			directionModel2 = glm::rotate(directionModel2, angleRad, glm::normalize(axis));
		}
		directionModel = glm::scale(directionModel, Vector3{ 1.0f, 1.0f, 1.0f });
		directionModel2 = glm::scale(directionModel2, Vector3{ 1.0f, 1.0f, 1.0f });

		ShaderManager::getInstance().setMat4("default", "model", directionModel);
		ShaderManager::getInstance().setFloat("default", "transparency", 1.0f);
		ShaderManager::getInstance().setVec3("default", "color", COLOR_BLUE);

		MeshManager::getInstance().drawLine();

		ShaderManager::getInstance().setMat4("default", "model", directionModel2);

		MeshManager::getInstance().drawLine();

		componantRender();
	}

	if (swinging)
	{
		Matrix4 swingModel{ 1.0f };
		Collider* col = getCollider();
		Vector3 colOffset{ col->getOffset() };

		swingModel = glm::translate(swingModel, hitPos + colOffset * 2.0f);

		swingModel = glm::translate(swingModel, -colOffset);
		swingModel = glm::rotate(swingModel, glm::radians(swingAngle + 90.0f), Vector3{ 0.0f, 1.0f, 0.0f });
		swingModel = glm::translate(swingModel, colOffset);

		swingModel = glm::scale(swingModel, getCollider()->getScale());
		ShaderManager::getInstance().setMat4("default", "model", swingModel);
		ShaderManager::getInstance().setFloat("default", "transparency", 0.5f);
		ShaderManager::getInstance().setVec3("default", "color", COLOR_RED);
		MeshManager::getInstance().drawMesh("cube");
	}
}
