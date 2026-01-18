/*******************************************************************
** This code is part of Breakout.
**
** Breakout is free software: you can redistribute it and/or modify
** it under the terms of the CC BY 4.0 license as published by
** Creative Commons, either version 4 of the License, or (at your
** option) any later version.
******************************************************************/
#include "Game.h"
#include "ResourceManager.h"
#include "SpriteRenderer.h"

SpriteRenderer *Renderer;

Game::Game(GLuint width, GLuint height)
    : State(GAME_ACTIVE), Keys(), Width(width), Height(height)
{
}

Game::~Game()
{
}

void Game::Init()
{
    // 加载着色器
    ResourceManager::LoadShader("shaders/sprite.vs", "shaders/sprite.frag", nullptr, "sprite");
    const auto right = static_cast<GLfloat>(this->Width);
    const auto bottom = static_cast<GLfloat>(this->Height);
    // 配置着色器
    const glm::mat4 projection = glm::ortho(0.0f, right, bottom, 0.0f, -1.0f, 1.0f);
    ResourceManager::GetShader("sprite").Use().SetInteger("image", 0);
    ResourceManager::GetShader("sprite").SetMatrix4("projection", projection);
    // 设置专用于渲染的控制
    Renderer = new SpriteRenderer(ResourceManager::GetShader("sprite"));
    // 加载纹理
    ResourceManager::LoadTexture("textures/awesomeface.png", GL_TRUE, "face");
}

void Game::Update(GLfloat dt)
{
}


void Game::ProcessInput(GLfloat dt)
{
}

void Game::Render()
{
    auto texture = ResourceManager::GetTexture("face");
    const glm::vec2 position(200, 200);
    const glm::vec2 size(30, 30);
    const glm::vec3 color(0.0f, 1.0f, 0.0f);
    Renderer->DrawSprite(texture, position, size, 45.0f, color);
}
