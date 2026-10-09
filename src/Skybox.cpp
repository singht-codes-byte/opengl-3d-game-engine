#include "Skybox.h"
#include "stb_image.h"
#include <iostream>
#include <assert.h>

static float skyboxVertices[] = {
    // positions
    -1.0f,  1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,
    1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

    1.0f, -1.0f, -1.0f,
    1.0f, -1.0f,  1.0f,
    1.0f,  1.0f,  1.0f,
    1.0f,  1.0f,  1.0f,
    1.0f,  1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
    1.0f,  1.0f,  1.0f,
    1.0f,  1.0f,  1.0f,
    1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,

    -1.0f,  1.0f, -1.0f,
    1.0f,  1.0f, -1.0f,
    1.0f,  1.0f,  1.0f,
    1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
    1.0f, -1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
    1.0f, -1.0f,  1.0f
};

Skybox::Skybox(const std::string& vshader, const std::string& fshader, const std::string& name)
{
    //configure VAO and VBO for texture quads
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    {
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        {
            //The 3d Skybox requires 6x6 vertices of 3 floats each so we reserve 6x6 * 3 floats of memory.
            //Because we'll be updating the content of the VBO's memory quite often we'll allocate the memory with GL_DYNAMIC_DRAW. 
            glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), skyboxVertices, GL_STATIC_DRAW);

            //setup layout (location = 0) in vec3 vertex;
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);//attrib, num elements, type, TRUE to normalize, stride offset, first pointer offset
        }
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
    glBindVertexArray(0);
    //initialize shader
    m_shader = new GameShader(vshader, fshader);

    loadCubeMapTexture(name);
}

Skybox::~Skybox()
{
    delete m_shader;
    glDeleteVertexArrays(1, &VAO);
    glDeleteTextures(1, &m_texture);
}

void Skybox::loadCubeMapTexture(const std::string& name)
{
    //std::vector<std::string> faces = {
    //    name + "_rt.tga",
    //    name + "_lf.tga",
    //    name + "_up.tga",
    //    name + "_dn.tga",
    //    name + "_bk.tga",
    //    name + "_ft.tga"
    //};

    std::vector<std::string> faces = {
    name + "_pz.png",
    name + "_nz.png",
    name + "_py.png",
    name + "_ny.png",
    name + "_nx.png",
    name + "_px.png"
    };

    glGenTextures(1, &m_texture);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_texture);  //target is cubemap

    int width, height, channels;
    //load each face with its axis id starting from GL_TEXTURE_CUBE_MAP_POSITIVE_X
    for (unsigned int i = 0; i < faces.size(); i++)
    {
        stbi_set_flip_vertically_on_load(false);
        unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &channels, 0);
        if (data)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, channels == 4? GL_RGBA : GL_RGB, width, height, 0, channels == 4 ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        }
        else
        {
            std::cerr << "skybox image load fails " << faces[i] << std::endl;
            stbi_image_free(data);
            assert(false);
        }
    }

    //set parameters
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    glTexParameterf(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void Skybox::BindCubeMap(unsigned int texture_unit)
{
    glActiveTexture(GL_TEXTURE0 + texture_unit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_texture);
}

void Skybox::Draw(Camera* cam)
{
    //change depth function so depth test passes when values are equal to depth buffer's content
    //allow us to draw skybox at last so that back fragments of skybox are not rendered
    glDepthFunc(GL_LEQUAL);

    m_shader->Bind();
    m_shader->Update(*cam);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_texture);

    glBindVertexArray(VAO);
    {
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    glBindVertexArray(0);
    glDepthFunc(GL_LESS);
}
