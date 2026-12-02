#include "renderer/Renderer.h"

#include <cmath>
#include <vector>

#include "core/Log.h"
#include "renderer/Primitives.h"

namespace nx {

namespace {

const char* kVertexSource = R"GLSL(#version 300 es
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;

uniform mat4 uModel;
uniform mat4 uViewProj;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV;

void main() {
    vec4 world = uModel * vec4(aPos, 1.0);
    vWorldPos = world.xyz;
    vNormal = mat3(uModel) * aNormal;
    vUV = aUV;
    gl_Position = uViewProj * world;
}
)GLSL";

const char* kFragmentSource = R"GLSL(#version 300 es
precision mediump float;

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

uniform sampler2D uAlbedo;
uniform vec3 uLightDir;    // direccion en la que viaja la luz
uniform vec3 uLightColor;
uniform vec3 uAmbient;
uniform vec3 uCamPos;

out vec4 fragColor;

void main() {
    vec3 N = normalize(vNormal);
    vec3 L = normalize(-uLightDir);
    vec3 V = normalize(uCamPos - vWorldPos);
    vec3 H = normalize(L + V);

    vec3 albedo = pow(texture(uAlbedo, vUV).rgb, vec3(2.2));   // sRGB -> lineal

    float diff = max(dot(N, L), 0.0);
    float spec = pow(max(dot(N, H), 0.0), 48.0) * step(0.0, diff) * 0.35;

    vec3 color = albedo * (uAmbient + uLightColor * diff) + uLightColor * spec;
    color = pow(color, vec3(1.0 / 2.2));                       // lineal -> sRGB
    fragColor = vec4(color, 1.0);
}
)GLSL";

}  // namespace

bool Renderer::init() {
    NX_LOGI("GL_VERSION:  %s", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    NX_LOGI("GL_RENDERER: %s", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

    if (!shader_.create(kVertexSource, kFragmentSource)) return false;

    std::vector<Vertex> v;
    std::vector<uint32_t> i;

    primitives::cube(v, i);
    if (!cube_.create(v, i)) return false;

    v.clear();
    i.clear();
    primitives::sphere(v, i, 0.5f, 32, 48);
    if (!sphere_.create(v, i)) return false;

    v.clear();
    i.clear();
    primitives::plane(v, i, 10.0f, 10.0f);
    if (!plane_.create(v, i)) return false;

    const uint8_t orange[3] = {235, 130, 40};
    const uint8_t cream[3] = {245, 235, 215};
    const uint8_t blue[3] = {50, 110, 210};
    const uint8_t white[3] = {240, 240, 245};
    const uint8_t darkGrey[3] = {70, 74, 82};
    const uint8_t lightGrey[3] = {150, 154, 162};

    if (!texCube_.createChecker(512, 8, orange, cream)) return false;
    if (!texSphere_.createChecker(512, 16, blue, white)) return false;
    if (!texGround_.createChecker(512, 8, darkGrey, lightGrey)) return false;

    return true;
}

void Renderer::shutdown() {
    texGround_.destroy();
    texSphere_.destroy();
    texCube_.destroy();
    plane_.destroy();
    sphere_.destroy();
    cube_.destroy();
    shader_.destroy();
}

void Renderer::resize(int width, int height) {
    width_ = width > 0 ? width : 1;
    height_ = height > 0 ? height : 1;
}

void Renderer::render(const Camera& camera, float timeSeconds) {
    glViewport(0, 0, width_, height_);
    glClearColor(0.53f, 0.70f, 0.90f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    const float aspect = static_cast<float>(width_) / static_cast<float>(height_);
    const Mat4 viewProj = camera.projection(aspect) * camera.view();

    // Luz direccional que da vueltas lentamente (iluminacion dinamica).
    const float a = timeSeconds * 0.4f;
    const Vec3 lightDir = normalize(Vec3(std::cos(a) * 0.6f, -0.75f, std::sin(a) * 0.6f));

    shader_.use();
    shader_.setMat4("uViewProj", viewProj);
    shader_.setVec3("uCamPos", camera.position());
    shader_.setVec3("uLightDir", lightDir);
    shader_.setVec3("uLightColor", Vec3(1.0f, 0.95f, 0.85f));
    shader_.setVec3("uAmbient", Vec3(0.10f, 0.12f, 0.16f));
    shader_.setInt("uAlbedo", 0);

    // Suelo
    shader_.setMat4("uModel", Mat4::identity());
    texGround_.bind(0);
    plane_.draw();

    // Cubo giratorio
    const Mat4 cubeModel = Mat4::translation(Vec3(-1.3f, 0.5f, 0.0f)) *
                           Mat4::rotationY(timeSeconds * 0.8f);
    shader_.setMat4("uModel", cubeModel);
    texCube_.bind(0);
    cube_.draw();

    // Esfera
    shader_.setMat4("uModel", Mat4::translation(Vec3(1.3f, 0.5f, 0.0f)));
    texSphere_.bind(0);
    sphere_.draw();
}

}  // namespace nx
