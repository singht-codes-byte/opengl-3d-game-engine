#include "Text.h"
#include <assert.h>
#include <glm/gtc/matrix_transform.hpp>
#include "Helpers.h"

TextLib& TextLib::GetInstance()
{
	static TextLib obj;
	return obj;
}

TextLib::TextLib()
{
	m_shader = nullptr;
	m_bInitialized = false;
}

TextLib::~TextLib()
{
	if (m_shader)
		delete m_shader;
}

void TextLib::InitTextLib(const std::string& vshader, const std::string& fshader, const std::string& font, int size)
{
	assert(!m_bInitialized);

	FT_Library m_lib;
	FT_Face m_face;

	int ret = 0;
	ret = FT_Init_FreeType(&m_lib);
	assert(ret == 0);

	ret = FT_New_Face(m_lib, font.c_str(), 0, &m_face);
	assert(ret == 0);

	// Set size to load glyphs as
	FT_Set_Pixel_Sizes(m_face, 0, size);

	// Disable byte-alignment restriction, as glyph texture will have one byte/pixel, instead of four byte/pixel normally
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	// Load first 128 characters of ASCII set
	for (GLubyte ch = 0; ch < 128; ch++)
	{
		//load character glyph
		if (FT_Load_Char(m_face, ch, FT_LOAD_RENDER))
		{
			std::cerr << "Failed to load glyph for char: " << ch << std::endl;
			continue;
		}

		//Generate texture
		GLuint texture;
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);

		//set texture options
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RED,
			m_face->glyph->bitmap.width,
			m_face->glyph->bitmap.rows,
			0,
			GL_RED,
			GL_UNSIGNED_BYTE,
			m_face->glyph->bitmap.buffer
		);

		//make character and store in map
		Character glyphchar = {
			texture,
			glm::ivec2(m_face->glyph->bitmap.width,m_face->glyph->bitmap.rows),
			glm::ivec2(m_face->glyph->bitmap_left, m_face->glyph->bitmap_top),
			m_face->glyph->advance.x
		};

		m_charMap.insert(std::pair<char, Character>(ch, glyphchar));
	}
	glBindTexture(GL_TEXTURE_2D, 0);

	//destroy
	FT_Done_Face(m_face);
	FT_Done_FreeType(m_lib);

	//initialize shader
	m_shader = new Shader(vshader, fshader);

	SetupProjection();
}

void TextLib::SetupProjection()
{
	//For rendering text we (usually) do not need perspective and 
	//using an orthographic projection matrix also allows us to specify all vertex coordinates in screen coordinates
	glm::mat4 projection = glm::ortho(0.0f, SCREEN_WIDTH_F, 0.0f, SCREEN_HEIGHT_F);
	m_shader->Bind();
	m_shader->SetUniformMatrix4fv("projection", projection);
}

Shader& TextLib::GetShader()
{
	return *m_shader;
}

Character& TextLib::GetGlyph(char ch)
{
	std::map<char, Character>::iterator iter = m_charMap.find(ch);
	assert(iter != m_charMap.end());
	return (iter->second);
}

Text::Text(GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color) :
	m_x(x), m_y(y), m_scale(scale), m_color(color)
{
	//configure VAO and VBO for texture quads
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	{
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		{
			//The 2D quad requires 6 vertices of 4 floats each so we reserve 6 * 4 floats of memory.
			//Because we'll be updating the content of the VBO's memory quite often we'll allocate the memory with GL_DYNAMIC_DRAW. 
			glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 4 * 6, NULL, GL_DYNAMIC_DRAW);

			//setup layout (location = 0) in vec4 vertex;
			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, 0);//attrib, num elements, type, TRUE to normalize, stride offset, first pointer offset
		}
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}
	glBindVertexArray(0);
}

Text::~Text()
{
	//TODO: might need to delete the buffers
	glDeleteVertexArrays(1, &VAO);
}

void Text::Draw(const std::string& msg)
{
	//set color in program
	TextLib::GetInstance().GetShader().Bind();
	TextLib::GetInstance().GetShader().SetUniform3f("textColor", m_color);

	//start drawing characters
	glActiveTexture(GL_TEXTURE0);
	glBindVertexArray(VAO);

	GLfloat x = m_x;
	std::string::const_iterator c;
	for (c = msg.begin(); c != msg.end(); c++)
	{
		Character glyphch = TextLib::GetInstance().GetGlyph(*c);

		//update texture of this character
		glBindTexture(GL_TEXTURE_2D, glyphch.textureID);

		//calculate scaled position and size of character
		GLfloat xpos = x + glyphch.bearing.x * m_scale;
		GLfloat ypos = m_y - (glyphch.size.y - glyphch.bearing.y) * m_scale;
		GLfloat w = glyphch.size.x * m_scale;
		GLfloat h = glyphch.size.y * m_scale;

		// Update VBO for each character
		GLfloat vertices[6][4] = {
			{ xpos,     ypos + h,   0.0, 0.0 },
			{ xpos,     ypos,       0.0, 1.0 },
			{ xpos + w, ypos,       1.0, 1.0 },

			{ xpos,     ypos + h,   0.0, 0.0 },
			{ xpos + w, ypos,       1.0, 1.0 },
			{ xpos + w, ypos + h,   1.0, 0.0 }
		};

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		{
			glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
		}
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		//Render quad
		glDrawArrays(GL_TRIANGLES, 0, 6);

		// Now advance cursors for next glyph (note that advance is number of 1/64 pixels)
		x += (glyphch.advance >> 6) * m_scale; // Bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
	}

	glBindVertexArray(0);
	glBindTexture(GL_TEXTURE_2D, 0);
}
