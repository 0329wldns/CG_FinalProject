#include "pch.h"
#include "Managers/MeshManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

void MeshManager::init()
{
	// ?ш컖??踰꾪띁?명똿
	float vertices[]
	{
		 0.5f,  0.5f, 1.0f, 1.0f, 1.0f, // ?곗긽??
		 0.5f, -0.5f, 1.0f, 1.0f, 1.0f, // ?고븯??
		-0.5f, -0.5f, 1.0f, 1.0f, 1.0f, // 醫뚰븯??
		-0.5f,  0.5f, 1.0f, 1.0f, 1.0f  // 醫뚯긽??
	};

	uint32_t indices[]
	{
		0, 3, 1, // 泥?踰덉㎏ ?쇨컖??
		1, 3, 2  // ??踰덉㎏ ?쇨컖??
	};

	glGenVertexArrays(1, &quadVAO);
	glGenBuffers(1, &quadVBO);
	glGenBuffers(1, &quadEBO);

	glBindVertexArray(quadVAO);
	glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// ?쇨컖??踰꾪띁?명똿
	float triVertices[]
	{
		 0.0f,  0.5f, 1.0f, 1.0f, 1.0f, // ?곷떒 瑗?쭞??
		-0.5f,  0.5f, 1.0f, 1.0f, 1.0f, // 醫뚯륫 ?섎떒
		 0.5f, -0.5f, 1.0f, 1.0f, 1.0f  // ?곗륫 ?섎떒
	};

	glGenVertexArrays(1, &triangleVAO);
	glGenBuffers(1, &triangleVBO);

	glBindVertexArray(triangleVAO);
	glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triVertices), triVertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// 諛붿씤???댁젣
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// ??踰꾪띁 ?명똿
	float lineVertices[]
	{
		-0.5f, 0.0f, 1.0f, 1.0f, 1.0f, // 醫뚯륫 ?앹젏
		 0.5f, 0.0f, 1.0f, 1.0f, 1.0f  // ?곗륫 ?앹젏
	};

	glGenVertexArrays(1, &lineVAO);
	glGenBuffers(1, &lineVBO);

	glBindVertexArray(lineVAO);
	glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(lineVertices), lineVertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// 원 버퍼 세팅
	std::vector<std::array<float, 6>> circlrVertices{};
	const int segmentCount{ 1000 };
	const float radius{ 1.0f };
	circlrVertices.reserve(segmentCount + 1);

	// 0번 정점: 원의 중심점 (TRIANGLE_FAN의 기준점)
	circlrVertices.push_back(std::array<float, 6>{0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f});
	for (int i = 0; i < segmentCount; ++i)
	{
		float theta{ 2.0f * glm::pi<float>() * static_cast<float>(i) / static_cast<float>(segmentCount) };
		float x{ radius * std::cos(theta) };
		float y{ radius * std::sin(theta) };

		circlrVertices.push_back(std::array<float, 6>{x, y, 0.0f, 1.0f, 1.0f, 1.0f});
	}

	glGenVertexArrays(1, &circleVAO);
	glGenBuffers(1, &circleVBO);

	glBindVertexArray(circleVAO);
	glBindBuffer(GL_ARRAY_BUFFER, circleVBO);
	glBufferData(GL_ARRAY_BUFFER, circlrVertices.size() * sizeof(std::array<float, 6>), circlrVertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	
	loadOBJ("cube", "res/cube.obj", glm::vec3(1.0f, 1.0f, 1.0f));
	loadOBJ("baseball_bat", "res/baseball_bat.obj", glm::vec3(1.0f));
	loadOBJ("pyramid", "res/pyramid.obj", glm::vec3(1.0f, 1.0f, 1.0f));
	loadOBJ("sphere", "res/sphere_16x16.obj", glm::vec3(1.0f, 1.0f, 1.0f));
	loadOBJ("home_plate", "res/home_plate.obj", glm::vec3(1.0f, 1.0f, 1.0f));
	loadOBJ("home_dirt", "res/home_dirt.obj", glm::vec3(1.0f, 1.0f, 1.0f));
	loadOBJ("pitcher_mound", "res/pitcher_mound.obj", glm::vec3(1.0f, 1.0f, 1.0f));

	// 광고판 정점은 위치 3개, 색상 3개, UV 2개로 구성한다.
	const float adVertices[]
	{
		-0.5f, -0.5f, 0,  1, 1, 1,  0, 0,
		 0.5f, -0.5f, 0,  1, 1, 1,  1, 0,
		 0.5f,  0.5f, 0,  1, 1, 1,  1, 1,
		-0.5f, -0.5f, 0,  1, 1, 1,  0, 0,
		 0.5f,  0.5f, 0,  1, 1, 1,  1, 1,
		-0.5f,  0.5f, 0,  1, 1, 1,  0, 1
	};

	MeshData adMesh{};
	adMesh.vertexCount = 6;
	glGenVertexArrays(1, &adMesh.VAO);
	glGenBuffers(1, &adMesh.VBO);
	glBindVertexArray(adMesh.VAO);
	glBindBuffer(GL_ARRAY_BUFFER, adMesh.VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(adVertices), adVertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
		reinterpret_cast<const void*>(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
		reinterpret_cast<const void*>(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	meshMap.emplace("fence_ad_panel", adMesh);
}

bool MeshManager::loadOBJ(const std::string& name, const std::string& filePath, const glm::vec3& defaultColor)
{
	if (meshMap.find(name) != meshMap.end()) return true;

	std::ifstream file{ filePath };
	if (!file.is_open())
	{
		std::cerr << "OBJ ?뚯씪 ?닿린 ?ㅽ뙣: " << filePath << '\n';
		return false;
	}

	struct VertexPosColor
	{
		glm::vec3 pos{};
		glm::vec3 color{};
	};

	std::vector<VertexPosColor> tempVertices{};
	std::vector<float> finalVertices{}; // GPU濡??섏뼱媛?理쒖쥌 諛곗뿴 (x, y, z, r, g, b...)

	std::string line{};
	while (std::getline(file, line))
	{
		if (line.empty() || line[0] == '#') continue;

		std::stringstream ss{ line };
		std::string prefix{};
		ss >> prefix;

		if (prefix == "v")
		{
			VertexPosColor v{};
			ss >> v.pos.x >> v.pos.y >> v.pos.z;

			// OBJ ?뚯씪??v 以꾩뿉 r, g, b 媛믪씠 異붽?濡?議댁옱?섎뒗吏 ?뺤씤 (?뺤옣 OBJ ?щ㎎)
			if (ss >> v.color.r >> v.color.g >> v.color.b)
			{
				// ?뚯씪 ?먯껜 ?됱긽 ?ъ슜
			}
			else
			{
				// ?됱긽???놁쑝硫?C++ ?몄옄濡??꾨떖諛쏆? 湲곕낯 ?됱긽 ?곸슜
				v.color = defaultColor;
			}

			tempVertices.push_back(v);
		}
		else if (prefix == "f")
		{
			std::vector<std::string> faceTokens{};
			std::string token{};
			while (ss >> token)
			{
				faceTokens.push_back(token);
			}

			// ?ㅺ컖???쇨컖 遺꾪븷
			for (size_t i{ 1 }; i + 1 < faceTokens.size(); ++i)
			{
				std::array<std::string, 3> triangleTokens{ faceTokens[0], faceTokens[i], faceTokens[i + 1] };

				for (const auto& t : triangleTokens)
				{
					std::stringstream tokenSS{ t };
					std::string vStr{};
					std::getline(tokenSS, vStr, '/');

					if (!vStr.empty())
					{
						int vIdx{ std::stoi(vStr) };
						if (vIdx < 0) vIdx = static_cast<int>(tempVertices.size()) + vIdx + 1;

						const VertexPosColor& v{ tempVertices[vIdx - 1] };

						// 1媛??뺤젏??6媛?float ?곗씠???몄떆 (x, y, z, r, g, b)
						finalVertices.push_back(v.pos.x);
						finalVertices.push_back(v.pos.y);
						finalVertices.push_back(v.pos.z);
						finalVertices.push_back(v.color.r);
						finalVertices.push_back(v.color.g);
						finalVertices.push_back(v.color.b);
					}
				}
			}
		}
	}

	file.close();

	if (finalVertices.empty()) return false;

	MeshData meshData{};
	// ?뺤젏 1媛쒕떦 float 6媛??꾩튂 3 + ?됱긽 3)?대?濡?6?쇰줈 ?섎닎
	meshData.vertexCount = static_cast<uint32_t>(finalVertices.size() / 6);

	glGenVertexArrays(1, &meshData.VAO);
	glGenBuffers(1, &meshData.VBO);

	glBindVertexArray(meshData.VAO);

	glBindBuffer(GL_ARRAY_BUFFER, meshData.VBO);
	glBufferData(GL_ARRAY_BUFFER, finalVertices.size() * sizeof(float), finalVertices.data(), GL_STATIC_DRAW);

	GLsizei stride{ 6 * sizeof(float) };

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	meshMap[name] = meshData;
	return true;
}

void MeshManager::drawMesh(const std::string& name, bool drawLine) const
{
	auto iter{ meshMap.find(name) };
	if (iter == meshMap.end()) return;

	const MeshData& mesh{ iter->second };

	if (drawLine) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	glBindVertexArray(mesh.VAO);
	glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
	glBindVertexArray(0);

	if (drawLine) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void MeshManager::updateMeshColors(const std::string& name, const std::vector<glm::vec3>& colors)
{
	auto iter{ meshMap.find(name) };
	if (iter == meshMap.end()) return;

	MeshData& mesh{ iter->second };
	if (colors.size() < mesh.vertexCount) return;

	// GPU VRAM 踰꾪띁(VBO)???곗씠?곕? 遺遺?媛깆떊?섏뿬 利됯컖 諛섏쁺
	glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
	for (size_t i = 0; i < mesh.vertexCount; ++i)
	{
		GLintptr colorOffset{ static_cast<GLintptr>((i * 6 + 3) * sizeof(float)) };
		glBufferSubData(GL_ARRAY_BUFFER, colorOffset, 3 * sizeof(float), &colors[i]);
	}
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void MeshManager::resetMeshColors(const std::string& name)
{
	auto iter{ meshMap.find(name) };
	if (iter == meshMap.end()) return;

	MeshData& mesh{ iter->second };

	glm::vec3 defaultColor{ 1.0f, 1.0f, 1.0f };
	glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
	for (size_t i = 0; i < mesh.vertexCount; ++i)
	{
		GLintptr colorOffset{ static_cast<GLintptr>((i * 6 + 3) * sizeof(float)) };
		glBufferSubData(GL_ARRAY_BUFFER, colorOffset, 3 * sizeof(float), &defaultColor);
	}
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void MeshManager::drawQuad(bool drawLine) const
{
	glBindVertexArray(quadVAO);
	if (drawLine) glDrawArrays(GL_LINE_LOOP, 0, 4);
	else glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);
}

void MeshManager::drawTriangle(bool drawLine) const
{
	if (drawLine) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	glBindVertexArray(triangleVAO);
	glDrawArrays(GL_TRIANGLES, 0, 3);
	glBindVertexArray(0);

	if (drawLine) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void MeshManager::drawLine() const
{
	glBindVertexArray(lineVAO);

	glDrawArrays(GL_LINES, 0, 2);

	glBindVertexArray(0);
}

void MeshManager::drawCircle(bool drawLine) const
{
	glBindVertexArray(circleVAO);
	if (drawLine) glDrawArrays(GL_LINE_LOOP, 1, 1000);
	else glDrawArrays(GL_TRIANGLE_FAN, 0, 1001);
	glBindVertexArray(0);
}

void MeshManager::drawFairArc() const
{
	// 45 to 135 degrees, including both foul lines.
	glBindVertexArray(circleVAO);
	glDrawArrays(GL_LINE_STRIP, 1 + 125, 251);
	glBindVertexArray(0);
}

void MeshManager::drawDot() const
{
	glPointSize(10.0f);
	glBindVertexArray(circleVAO);
	glDrawArrays(GL_POINTS, 0, 1);
	glBindVertexArray(0);
}
