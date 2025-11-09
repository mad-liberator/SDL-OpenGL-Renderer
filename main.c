#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <stdbool.h>
#include "render.h"


float vertices[] = {
    0.5f, 0.5f, 0.0f,
    0.5, -0.5, 0.0f,
    -0.5f, -0.5f, 0.0f,
    
    -0.5f, 0.5f, 0.0f,
};

GLuint indices[] = {
    0,1,3,
    1,2,3
};

const char* vertex_shader_source = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main(){\n"
"gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragment_shader_source ="#version 330 core\n"
"out vec4 FragColor;\n"
"void main(){\n"
"FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
"}\0";



int main(int argc, char *argv[]){
    SDL_Window* win;
    int width=640;
    int height=480;
    SDL_Event event;
    SDL_GLContext gl_context;
    bool running=true;

    GLuint vao,vbo,ebo;

    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 5);                            /* openGL red minimum bits    */ 
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 5);                          /* openGL green minimum bits  */
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 5);                           /* openGL blue minimum bits   */
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);                         /* openGL depth minimum bits  */
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    
    SDL_SetAppMetadata("trying something", "0.1.1",NULL);               //metadata

    SDL_Init(SDL_INIT_VIDEO);                                           //init_subsystem
    
    win = SDL_CreateWindow("anti-WIN32", width, height, SDL_WINDOW_OPENGL );    //creating a window
    gl_context = SDL_GL_CreateContext(win);                             //creating openGL context
    SDL_SetWindowResizable(win,true);                                   //windows can be resizable

    gladLoadGL((GLADloadfunc) SDL_GL_GetProcAddress);
    
    GLuint vshader = vertex_shader_compiler(vertex_shader_source);
    GLuint fshader = fragment_shader_compiler(fragment_shader_source);
    GLuint sprogram = create_shader_program(fshader,vshader);

    setup_draw(&vbo, &vao, vertices, sizeof(vertices));
    setup_elements_array_buffer(&ebo, indices, sizeof(indices));

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    while (running){
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
                running = false;
            }
        }
        SDL_GetWindowSize(win,&width,&height);
        glViewport(0, 0, width, height);
        glClearColor(0.106f, 0.592f, 0.922f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        render_draw(sprogram,vao);
        SDL_GL_SwapWindow(win);
        SDL_Delay(16);
    }

    glDeleteVertexArrays(1,&vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(sprogram);

    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(win);
    SDL_Quit();
    
    return 0;
}