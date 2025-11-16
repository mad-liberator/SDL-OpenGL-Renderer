#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdlib.h>
#include "render.h"

struct circle{
    float r;
    float centerP;
};

float vertices[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
        -1.0f,  1.0f,
        -1.0f,  1.0f,
         1.0f, -1.0f,
         1.0f,  1.0f
    };

int main(int argc, char *argv[]){
    SDL_Window* win;
    int width=640;
    int height=480;
    SDL_Event event;
    SDL_GLContext gl_context;
    bool running=true;
    
    GLuint vao,vbo,ebo;

    char* vertex_shader_source = read_shader_source("shader.vs");
    char* fragment_shader_source = read_shader_source("shader.fs");
    
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 18); 
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 18);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 18);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    
    SDL_SetAppMetadata("trying something", "0.1.1",NULL);

    SDL_Init(SDL_INIT_VIDEO);

    win = SDL_CreateWindow("windows window", width, height, SDL_WINDOW_OPENGL );
    gl_context = SDL_GL_CreateContext(win);
    SDL_SetWindowResizable(win,true);

    gladLoadGL((GLADloadfunc) SDL_GL_GetProcAddress);
    
    GLuint vshader = vertex_shader_compiler(vertex_shader_source);
    free(vertex_shader_source);
    GLuint fshader = fragment_shader_compiler(fragment_shader_source);
    free(fragment_shader_source);
    GLuint sprogram = create_shader_program(fshader,vshader);


    setup_draw(&vbo, &vao, vertices, sizeof(vertices));
    //setup_elements_array_buffer(&ebo, indices, sizeof(indices));

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glUseProgram(sprogram);

    GLint rLoc = glGetUniformLocation(sprogram, "iResolution");
    GLint tLoc = glGetUniformLocation(sprogram, "iTime");
    
    SDL_GL_SetSwapInterval(1);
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
        
        glUniform2f(rLoc, (GLfloat)width, (GLfloat)height);
        glUniform1f(tLoc, SDL_GetTicks()/1000.0f);
        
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