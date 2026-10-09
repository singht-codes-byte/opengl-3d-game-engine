#pragma once
#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"
#include "Transform.h"
#include "Path.h"
#include "Helpers.h"
#include "Car.h"

class Scene
{
public:
	Scene();
	~Scene();
	void SetShader(Shader* pshader);
	void Update(float elapsed);
	void Render(bool bShadowMap);
private:

	MultiMesh* m_TerrainMesh;
	Transform m_terraintransform;

	std::vector<Car> m_vCars;

	MultiMesh* m_TestMesh;
	Transform m_TestTransform;

	Shader* m_shader;
};
