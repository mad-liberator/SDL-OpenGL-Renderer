#include "render.h"
#include <glad/gl.h>
#include <stdio.h>

void render_draw(GLuint shader_program, GLuint vao) {
    glClear(GL_COLOR_BUFFER_BIT);   

    glUseProgram(shader_program);
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    //unbind
    glBindVertexArray(0); 
}

void setup_draw(GLuint* vbo, GLuint* vao, float vertices[], GLuint size_vertices){
    glGenVertexArrays(1,vao);
    glGenBuffers(1, vbo);
    
    glBindVertexArray(*vao);
    glBindBuffer(GL_ARRAY_BUFFER, *vbo);
    //copying vertices
    glBufferData(GL_ARRAY_BUFFER, size_vertices, vertices, GL_STATIC_DRAW);
    //setting up vertex attributes
    glVertexAttribPointer(0 , 3, GL_FLOAT,GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
}

void setup_elements_array_buffer(GLuint* ebo, GLuint indices[], GLuint size_indices){
    glGenBuffers(1, ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size_indices, indices, GL_STATIC_DRAW);
}

GLuint vertex_shader_compiler(const char* source){
    GLuint vertex_shader;
    int success;
    char infoLog[512];
    
    //compiling shader
    vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader,1,&source,NULL);
    glCompileShader(vertex_shader);

    //compile_errors
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
    if(!success){
        glGetShaderInfoLog(vertex_shader, 512, NULL, infoLog);
        printf("ERROR: SHADER: VERTEX: COMPILATION\n %s\n",infoLog);
    }
    return vertex_shader;
}

GLuint fragment_shader_compiler(const char* source){
    GLuint fragment_shader;
    int success;
    char infoLog[512];
    
    //compiling shader
    fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader,1,&source,NULL);
    glCompileShader(fragment_shader);

    //compile_errors
    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
    if(!success){
        glGetShaderInfoLog(fragment_shader, 512, NULL, infoLog);
        printf("ERROR: SHADER: FRAGMENT: COMPILATION\n %s\n",infoLog);
    }
    return fragment_shader;
}

GLuint create_shader_program(GLuint vertex_shader, GLuint fragment_shader){
    GLuint shader_program;
    int success;
    char infoLog[512];

    //create a program, attach the shaders, and link them up
    shader_program=glCreateProgram();
    glAttachShader(shader_program,vertex_shader);
    glAttachShader(shader_program,fragment_shader);
    glLinkProgram(shader_program);

    //program_errors
    glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
    if(!success){
        glGetProgramInfoLog(shader_program, 512, NULL, infoLog);
        printf("ERROR: SHADER: PROGRAM:\n %s\n",infoLog);
    }
    
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    return shader_program;
}