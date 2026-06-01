#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <vector>
#include "helpers.hpp"
#include "ball.hpp"
#include "config.hpp"
#include "interaction_matrix.hpp"

using namespace std;

int main()
{
    InitWindow(WIDTH, HEIGHT, "Particle Life");
    SetTargetFPS(60);

    InteractionMatrix matrix(NUM_TYPES);
    matrix.SetRandomForce();

    vector<Particle*> addresses;
    vector<Particle> particles;
    bool paused = false;

    //Spawna as particulas
    for(int i = 0; i < NUM_TYPES; i++)
    {
        for(int j = 0; j < NUM_PER_TYPE; j++)
        {
            int spawnY = GetRandomValue(0, HEIGHT);
            int spawnX = GetRandomValue(0, WIDTH);

            particles.push_back(Particle( GetRandomValue(1, NUM_TYPES), RADIUS, {(float)spawnX, (float)spawnY} )); 
        }
        
    }

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_SPACE))
        {
            paused = !paused;
        }

        float dt = GetFrameTime();

        if(!paused)
        { 
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                // escolhe quais particulas serao arrastadas
                for(int i = 0; i < particles.size(); i++)
                {
                    if(GetDistanceFromMouse(particles.at(i)) < MOUSE_RADIUS)
                    {
                        addresses.push_back(&particles.at(i));
                    }
                }
            }

            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
                //Move as particulas
                MoveParticles(addresses);
            }

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                //limpa as particulas selecionadas
                addresses.clear();
            }

            //Calcula a forca entre particulas
            for(int i = 0; i < particles.size(); i++) 
            {
                for (int j = 0; j < particles.size(); j++)
                {
                    if (i == j) continue;
                        
                    particles.at(i).ApplyGravity(particles.at(j), dt, matrix);
                }
            }

            //Atualiza a posicao das particulas
            for(int i = 0; i < particles.size(); i++) 
            {
                particles.at(i).Update(dt);
            }

            //Calcula a colisao entre particulas
            for(int i = 0; i < particles.size(); i++) 
            {
                for(int j = i + 1; j < particles.size(); j++)
                {
                    particles.at(i).ResolveParticleCollision(particles.at(j));
                }
            }

        }
        
        BeginDrawing();

        ClearBackground(RAYWHITE);

        //Desenha as particulas na tela
        for(int i = 0; i < particles.size(); i++) 
        {
            particles.at(i).Draw();
        }

        GuiPanel(Rectangle{0, 0, 280, 180}, "Controles");

        GuiPanel(Rectangle{(float)(WIDTH-280), 0, 280, 180}, "Matrix");

        GuiSlider(
            Rectangle{40, 160, 200, 20},
            "Elastic",
            TextFormat("%.2f", RESTITUTION),
            &RESTITUTION,
            0.0f,
            1.0f
        );

        GuiSlider(
            Rectangle{40, 130, 200, 20},
            "Mouse Radius",
            TextFormat("%.0f", MOUSE_RADIUS),
            &MOUSE_RADIUS,
            0,
            100
        );

        matrix.ViewMatrix();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
