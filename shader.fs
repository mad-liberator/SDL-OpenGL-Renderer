#version 330 core
//https://www.shadertoy.com/view/WfS3Dd
out vec4 FragColor;
in vec2 vUV;


uniform vec2  iResolution;
uniform float iTime;

void main() {
    vec2 I = vUV * iResolution;

    vec4 O;
    
    vec2 r = iResolution;
    vec2 p = (I * 2.0 - r) / r.y;

    vec2 z = vec2(0.0);
    vec2 i = vec2(0.0);

    float depth = 4.0 - 4.0 * abs(0.7 - dot(p, p));
    z += depth;

    vec2 f = p * z;

    for (O *= 0.0; i.y++ < 8.0; O += (sin(f) + 1.0).xyyx * abs(f.x - f.y)){   
        f += cos(f.yx * i.y + i + iTime) / i.y + 0.7;
    }

    O = tanh(7.0 * exp(z.x - 4.0 - p.y * vec4(-1, 1, 2, 0)) / O);
    FragColor = O;
}
