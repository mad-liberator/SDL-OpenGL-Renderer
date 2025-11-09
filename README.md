# SDL-OpenGL-Renderer
small openGL+SDL program written in C with the goal of building a fully functional physics engine in the future.
# Compiling
for windows you can run the batch script or this command:
```
gcc main.c render.c external/GLAD/src/gl.c -Iexternal/GLAD/include -Iexternal/SDL3/include -Lexternal/SDL3/lib -lSDL3 -lopengl32 -mwindows -o main.exe
```
for linux the following should work (haven't tried yet):
```
gcc main.c render.c external/GLAD/src/gl.c -Iexternal/GLAD/include -Iexternal/SDL3/include -Lexternal/SDL3/lib -lSDL3 -lGL -lm -ldl -lpthread -o main
```
