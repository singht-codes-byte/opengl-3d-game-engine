#include <iostream>
#include <Windows.h>
#include "SDLDisplay.h"
#include <GL/glew.h>
#include "Mesh.h"
#include "GameShader.h"
#include "Texture.h"
#include "Transform.h"
#include "Camera.h"
#include "Text.h"
#include "FPS.h"
#include "Scene.h"
#include "ShadowManager.h"
#include "Scene2d.h"
#include "Skybox.h"
#include "Cube.h"
#include "Light.h"

#define FPS (50)
#define FIXED_FPS_DURATION (1000/FPS)

int main(int argc, char** argv)
{
    SDLDisplay disp(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGLSDL");

    //setup lights
    std::vector<Light*> lights;
    lights.push_back(new DirectionalLight("dirLight", glm::vec3(-5.0f, 15.0f, 10.0f))); //1 directional light, same is used for shadow
    lights[0]->setComponents(glm::vec3(0.1f, 0.1f, 0.1f), glm::vec3(0.3f, 0.3f, 0.3f), glm::vec3(0.5f, 0.5f, 0.5f));

    lights.push_back(new PointLight("pointLight1", glm::vec3(-9.0f, 2.0f, 0.0f), 1.0f, 0.7f, 1.8f));
    lights[1]->setComponents(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 1.0f), glm::vec3(0.5f, 0.0f, 0.5f));

    lights.push_back(new PointLight("pointLight2", glm::vec3(9.0f, 2.0f, 0.0f), 1.0f, 0.7f, 1.8f));
    lights[2]->setComponents(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.5f, 0.0f, 0.0f));

    lights.push_back(new PointLight("pointLight3", glm::vec3(0.0f, 2.0f, -9.0f), 1.0f, 0.7f, 1.8f));
    lights[3]->setComponents(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.5f, 0.0f));

    lights.push_back(new PointLight("pointLight4", glm::vec3(0.0f, 2.0f, 9.0f), 1.0f, 0.7f, 1.8f));
    lights[4]->setComponents(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 0.0f, 0.5f));

    Scene mainscene;

    ShadowManager shadower("depthvshader.txt", "depthfshader.txt", lights[0]->getPosition());

    GameShader shader("vshader1.txt", "fshader1.txt");

    Camera cam(glm::vec3(0.0f, 3.0f, 10.0f), 70.0f, SCREEN_WIDTH_F / SCREEN_HEIGHT_F, 0.1f, 200.0f);

    TextLib::GetInstance().InitTextLib("textvshader.txt", "textfshader.txt", "arial.ttf", 15);

    Text text1(SCREEN_LEFT(25.0f), SCREEN_BOTTOM(25.0f), 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));
    Text fpsText(SCREEN_LEFT(25.0f), SCREEN_TOP(25.0f), 1.0f, glm::vec3(1.0f, 1.0f, 1.0f));

    Scene2d debug_shadowmap1(glm::vec2(SCREEN_RIGHT(120.0f), SCREEN_TOP(20.0f)), 100.0f, 100.0f, "debug_shadowvshader.txt", "debug_shadowfshader.txt");
    Scene2d debug_shadowmap2(glm::vec2(SCREEN_RIGHT(120.0f), SCREEN_TOP(140.0f)), 100.0f, 100.0f, "debug_shadowvshader.txt", "debug_shadowfshader.txt");
    Scene2d debug_shadowmap3(glm::vec2(SCREEN_RIGHT(120.0f), SCREEN_TOP(260.0f)), 100.0f, 100.0f, "debug_shadowvshader.txt", "debug_shadowfshader.txt");

    Skybox skybox("skyboxvshader.txt", "skyboxfshader.txt", "sky");

    FPSCounter ofps;
    unsigned int ticks = SDL_GetTicks();
#ifdef DEBUG_SHADOW
    Cube cube1("basicvshader.txt", "basicfshader.txt");
#endif
    while (!disp.IsClosed())
    {
        //maintain fixed fps
        unsigned int execduration = (SDL_GetTicks() - ticks);
        if (execduration < FIXED_FPS_DURATION)
            Sleep(FIXED_FPS_DURATION - execduration);
        ticks = SDL_GetTicks();
        float elapsedTime = ofps.update(ticks);

        //update scene objects transformations
#ifndef DEBUG_SHADOW
        //elapsedTime = 0.001f;
        mainscene.Update(elapsedTime);
        cam.Update(elapsedTime);
#endif

        //render scene in shadowmap
        shadower.RenderScene(&cam, &mainscene);

        //here starts main display rendering
        disp.Clear(0.1f, 0.1f, 0.8f, 1.0f);

        shader.Bind();
        for (auto itr = lights.begin(); itr != lights.end(); itr++) {
            (*itr)->LoadLight(&shader);
        }
        shader.SetUniform3f("cameraPos", cam.GetPos());

        //shadow manager will set the required parameters into main shader and will bind the textures
        shadower.SetMainShaderParams(&shader, 1);   //shadow map texture to start from 1, 0 will be for the object

        //update view and projection matrixes, which come from camera
        //model matrix will be udpated at time of scene render, in their specific objects
        shader.Update(cam);

        //reflection texture
        skybox.BindCubeMap(1 + 3); //1 for object's texture, 3 for shadow map textures
        shader.SetUniform1i("refl_tex", 1 + 3);

        //set texture ids
        mainscene.SetShader(&shader);
        mainscene.Render(false);

        //draw light
        for (auto itr = lights.begin(); itr != lights.end(); itr++) {
            (*itr)->DrawCube(&cam);
        }

        //debug shadow map
        shadower.BindDepthMap(0);
        debug_shadowmap1.Render();
        shadower.BindDepthMap(1);
        debug_shadowmap2.Render();
        shadower.BindDepthMap(2);
        debug_shadowmap3.Render();

        //draw text
        text1.Draw(cam.ToString());

        //draw fps
        fpsText.Draw(ofps.GetFPSStr() + "[" + std::to_string(elapsedTime) + "]");

        //draw cubes
#if defined(DEBUG_SHADOW) && defined(DRAW_FRUSTUM_CUBES)
        cube1.Draw(&cam, shadower.GetFrustumCoordCameraSpace(), glm::vec4(1.0f, 0.0f, 0.0f, 0.5f));
        //cube1.Draw(&cam, shadower.GetFrustumCoordLightSpace(), glm::vec4(0.0f, 1.0f, 0.0f, 0.5f));
        cube1.Draw(&cam, shadower.GetShadowOrthoBox(), glm::vec4(0.0f, 0.0f, 1.0f, 0.5f));
#endif

        skybox.Draw(&cam);

        //handle display and event
        disp.Update();
        disp.HandleKeyInput(&cam);
        disp.HandleMouseInput(&cam);
    }

    //delete lights
    for (auto itr = lights.begin(); itr != lights.end(); itr++) {
        delete (*itr);
    }
    return 0;
}
