#include <GL/glew.h>

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#ifndef PI //c
    #define PI 3.1415927f
#endif

void 画圆(GLfloat x, GLfloat y, GLfloat r, float 分段数)
{
    const float com = 2.f * PI / 分段数;
    glBegin(GL_LINE_LOOP);
        /* 三角函数 */
        for (float i = 0.f; i < 分段数; ++i)
        {
            float theta = com * i;
            GLfloat cos = r * cosf(theta);
            GLfloat sin = r * sinf(theta);

            glVertex2f(cos + x, sin + y);
        }
    glEnd();
}

class 火柴人 {
public:
    void 左移动() { 本x-=.01f, 在动=1; }
    void 右移动() { 本x+=.01f, 在动=1; }
    GLfloat x() { return 本x; }
    GLfloat y() { return 本y; }
    GLfloat 高度(bool 到手臂 = 0) { 
        return (到手臂) ? mHeight/2.5f : mHeight; 
    }

    bool 在动{};
    bool 上移动{};

    void Clear() {
        上移动 = 0;
        在动 = 0;
    }
private:
    GLfloat 本x{};
    GLfloat 本y{};
    GLfloat mHeight{.3f};
};

void 画火柴人(火柴人 *人)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPushMatrix();// 动画戏法
        glTranslatef(人->x(), (人->上移动) ? .4f : 人->y(), .0f);

        画圆(.0f, .1f, .1f, 32.f);
        glBegin(GL_LINES);
            // 骨
            glVertex2f(.0f, .0f);
            glVertex2f(.0f, -人->高度());

            // 手臂
            glVertex2f(.0f, -人->高度(1));
            glVertex2f(-.1f, -人->高度(1)-.06f);
            glVertex2f(.0f, -人->高度(1));
            glVertex2f(.1f, -人->高度(1)-.06f);

        glEnd();
        /* 腿的动画 */
        glPushMatrix();
            float 丁丁 = .08f;
            if (人->上移动) glScalef(2.f, 1.f, 1.f);
            if (人->在动) 丁丁 += .03f;

            glBegin(GL_LINES);
                glVertex2f(0.f, -人->高度());
                glVertex2f(-丁丁, -人->高度()-.2f);
            glEnd();
            glBegin(GL_LINES);
                glVertex2f(0.f, -人->高度());
                glVertex2f(丁丁, -人->高度()-.2f);
            glEnd();
        glPopMatrix();
    glPopMatrix();

    人->Clear();
}


int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return EXIT_FAILURE;

    SDL_Window *window = SDL_CreateWindow("hcr", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
        800, 600, 
        SDL_WINDOW_OPENGL);
    if (!window) return EXIT_FAILURE;

    [[maybe_unused]] auto ctx = SDL_GL_CreateContext(window);

    if (glewInit() != GLEW_OK) return EXIT_FAILURE;

    SDL_StopTextInput();
    SDL_Event Event;
    火柴人 人;
    bool bQuit;
    while (!bQuit) {
        if (SDL_WaitEventTimeout(&Event, 10)) {
            switch (Event.type) {
                case SDL_QUIT: bQuit=1;
                    break;
                case SDL_KEYDOWN: 
                    switch (Event.key.keysym.sym) {
                        case SDLK_a: 人.左移动();
                            break;
                        case SDLK_d: 人.右移动();
                            break;
                        case SDLK_w: 人.上移动=1;
                            break;
                    }
                break;
            }
            画火柴人(&人);

            SDL_GL_SwapWindow(window);
        }
    }

    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}