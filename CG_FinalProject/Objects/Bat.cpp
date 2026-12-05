#include "pch.h"
#include "Objects/Bat.h"
#include "Managers/MeshManager.h"
#include "Managers/ShaderManager.h"
#include "Constants.h"

Bat::Bat()
{
	createCollider();

	getCollider()->setScale(Vector3{ 0.2f, 0.1f, 0.3f });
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
			colModel = glm::translate(colModel, hitPos);
			colModel = glm::scale(colModel, col->getScale());

			col->setModelMatrix(colModel);
		}
		else
		{
			col->setModelMatrix(glm::scale(Matrix4{ 1.0f }, Vector3{ 0.0f, 0.0f, 0.0f }));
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

	if (true)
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
		swingModel = glm::translate(swingModel, hitPos);
		swingModel = glm::scale(swingModel, getCollider()->getScale() / 2.0f);
		ShaderManager::getInstance().setMat4("default", "model", swingModel);
		ShaderManager::getInstance().setFloat("default", "transparency", 0.5f);
		ShaderManager::getInstance().setVec3("default", "color", COLOR_RED);
		MeshManager::getInstance().drawMesh("sphere");
	}
}
