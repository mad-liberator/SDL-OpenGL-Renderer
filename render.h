#ifndef RENDER_H
#define RENDER_H
#include <glad/gl.h>
#include <stdlib.h>

void render_draw(GLuint shader_program, GLuint vao);
void setup_draw(GLuint* vbo, GLuint* vao, float vertices[], GLuint size_vertices);
void setup_elements_array_buffer(GLuint* ebo, GLuint indices[], GLuint size_indices);
GLuint vertex_shader_compiler(const char* source);
GLuint fragment_shader_compiler(const char* source);
GLuint create_shader_program(GLuint fragment_shader, GLuint vertex_shader);
char* read_shader_source(const char* fname);
#endif