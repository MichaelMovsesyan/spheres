#include "light_source.h"

namespace {

// Runs once per corner of each triangle.
constexpr const char* kVertexShader = R"(#version 330
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec4 vertexColor;

uniform mat4 mvp;

out vec3 position;
out vec3 normal;
out vec4 color;

void main() {
  position = vertexPosition;
  normal = vertexNormal;
  color = vertexColor;
  gl_Position = mvp * vec4(vertexPosition, 1.0);
}
)";

// Runs once per pixel.
constexpr const char* kFragmentShader = R"(#version 330
in vec3 position;
in vec3 normal;
in vec4 color;

uniform vec3 light_position;

out vec4 final_color;

const float kAmbient = 0.15;  // brightness of the side facing away

void main() {
  vec3 to_light = normalize(light_position - position);
  float facing = max(dot(normalize(normal), to_light), 0.0);
  float brightness = kAmbient + (1.0 - kAmbient) * facing;
  final_color = vec4(color.rgb * brightness, color.a);
}
)";

}  // namespace

LightSource::LightSource(Vector3 position)
    : shader_(LoadShaderFromMemory(kVertexShader, kFragmentShader)),
      position_(position) {}

LightSource::~LightSource() {
  UnloadShader(shader_);
}

void LightSource::Begin() const {
  SetShaderValue(shader_, GetShaderLocation(shader_, "light_position"),
                 &position_, SHADER_UNIFORM_VEC3);
  BeginShaderMode(shader_);
}

void LightSource::End() const {
  EndShaderMode();
}

void LightSource::SetPosition(Vector3 position) {
  position_ = position;
}
