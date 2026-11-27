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

class Stickman {
public:
    void zuoyidong() { mX-=.01f; }
    void youyidong() { mX+=.01f; }
    GLfloat x() { return mX; }
    GLfloat y() { return mY; }
    GLfloat height(bool to_arm = false) { 
        return (to_arm) ? mHeight/2.5f : mHeight; 
    }

    bool mShangyidong = false;

    void Clear() {
        mShangyidong = false;
    }
private:
    GLfloat mX;
    GLfloat mY;
    GLfloat mHeight = 0.3f; // measured spine
};

void draw_Stickman(Stickman *ctx)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPushMatrix();// donghua magic !!!
        glTranslatef(ctx->x(), (ctx->mShangyidong) ? 0.4f : ctx->y(), 0.f);

        drawCircle(0.f, .1f, .1f, 32.0f);
        glBegin(GL_LINES);
            // spine
            glVertex2f(0.f, 0.f);
            glVertex2f(0.f, -ctx->height());

            // left arm
            glVertex2f(0.f, -ctx->height(true));
            glVertex2f(-0.18f, -ctx->height(true)-.06f);
            // right arm
            glVertex2f(0.f, -ctx->height(true));
            glVertex2f(0.18f, -ctx->height(true)-.06f);

            // left leg
            glVertex2f(0.f, -ctx->height());
            glVertex2f(-0.14f, -ctx->height()-.2f);
            // right leg
            glVertex2f(0.f, -ctx->height());
            glVertex2f(0.14f, -ctx->height()-.2f);
        glEnd();

    glPopMatrix();

    ctx->Clear();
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
    Stickman sMan;
    bool bQuit;
    while (!bQuit) {
        while (SDL_PollEvent(&Event)) {
            if (Event.type == SDL_QUIT)
                bQuit = true;
            if (Event.type == SDL_KEYDOWN) {
                if (Event.key.keysym.sym == SDLK_a) 
                    sMan.zuoyidong();
                if (Event.key.keysym.sym == SDLK_d) 
                    sMan.youyidong();
                if (Event.key.keysym.sym == SDLK_w) 
                    sMan.mShangyidong = true;
            }
            draw_Stickman(&sMan);

            SDL_GL_SwapWindow(window);
        }
    }

    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}