#include <GL/glew.h>

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#ifndef PI //c
    #define PI 3.1415927f
#endif
int gWindowWidth = 800;
int gWindowHeight = 600;

void drawCircle(GLfloat x, GLfloat y, GLfloat r, float num_segments)
{
    glBegin(GL_LINE_LOOP);
        for (float i = 0.f; i < num_segments; ++i)
        {
            float theta = 2.f * PI * i / num_segments;
            GLfloat segx = r * cosf(theta);
            GLfloat segy = r * sinf(theta);

            glVertex2f(segx + x, segy + y);
        }
    glEnd();
}

// @todo move this to a class, maybe even allow multiple stickmen(?)
bool gZuoyidong;
bool gYouyidong;
bool gShangyidong;
GLfloat gXdong;
GLfloat gYdong;

void draw()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (gZuoyidong) gXdong-=.01f;
    if (gYouyidong) gXdong+=.01f;

    glPushMatrix();// donghua magic !!!
        glTranslatef(gXdong, (gShangyidong) ? 0.4f : 0.f, 0.f);

        drawCircle(0.f, .1f, .1f, 32.0f);
        glBegin(GL_LINES);
            // neck/spine
            glVertex2f(0.f, 0.f);
            glVertex2f(0.f, -0.3f);

            // left arm
            glVertex2f(0.f, -0.1f);
            glVertex2f(-0.18f, -0.14f);
            // right arm
            glVertex2f(0.f, -0.1f);
            glVertex2f(0.18f, -0.14f);

            // left leg
            glVertex2f(0.f, -0.3f);
            glVertex2f(-0.18f, -0.5f);
            // right leg
            glVertex2f(0.f, -0.3f);
            glVertex2f(0.18f, -0.5f);
        glEnd();

    glPopMatrix();
}


int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return EXIT_FAILURE;

    SDL_Window *window = SDL_CreateWindow("Stick Man", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
        gWindowWidth, gWindowHeight, 
        SDL_WINDOW_OPENGL);
    if (!window) return EXIT_FAILURE;

    [[maybe_unused]] auto ctx = SDL_GL_CreateContext(window); // just to get rid of that unused warning t-t

    if (glewInit() != GLEW_OK) return EXIT_FAILURE;

    SDL_StopTextInput(); // so it's like a game (wasd) not SDL assuming were texting lol
    SDL_Event Event;
    bool bQuit;
    while (!bQuit) {
        while (SDL_PollEvent(&Event)) {
            if (Event.type == SDL_QUIT)
                bQuit = true;
        
            const Uint8 *keys = SDL_GetKeyboardState(nullptr);
            if (keys)
            {
                bool zuo = keys[SDL_SCANCODE_A];
                bool you = keys[SDL_SCANCODE_D];
                bool shang = keys[SDL_SCANCODE_W];
                if (zuo) 
                    if (!gZuoyidong) gZuoyidong=true;
                if (you) 
                    if (!gYouyidong) gYouyidong=true;
                if (shang) 
                    if (!gShangyidong) gShangyidong=true;
            }
            draw();
            // once these have a class, we can just deconstruct it. (right now it'll just be ugly)
            gZuoyidong=false;
            gYouyidong=false;
            gShangyidong=false;

            SDL_GL_SwapWindow(window);
        }
    }

    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}