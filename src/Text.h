#pragma once

#include <string>
#include <iostream>
#include <map>
#include <GL/glew.h>
#include <glm/glm.hpp>
// FreeType
#include <ft2build.h>
#include FT_FREETYPE_H
#include "Shader.h"

struct Character
{
	GLuint textureID;	// ID handle of the glyph texture
	glm::ivec2 size;	// Size of glyph
	glm::ivec2 bearing;	// Offset from baseline to left/top of glyph
	FT_Pos advance;		// Horizontal offset to advance to next glyph
};

class TextLib
{
public:
	TextLib();
	~TextLib();
	void InitTextLib(const std::string& vshader, const std::string& fshader, const std::string& font, int size);
	void SetupProjection();
	Character& GetGlyph(char ch);
	Shader& GetShader();
	static TextLib& GetInstance();
private:
	std::map<char, Character> m_charMap;
	bool m_bInitialized;
	Shader* m_shader;
};

class Text
{
public:
	Text(GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color);
	~Text();
	void Draw(const std::string& msg);
private:
	GLuint VAO;
	GLuint VBO;
	GLfloat m_x;
	GLfloat m_y;
	GLfloat m_scale;
	glm::vec3 m_color;
};
