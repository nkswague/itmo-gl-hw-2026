#pragma once

class QOpenGLShaderProgram;
struct Lights;

void uploadLights(QOpenGLShaderProgram& program, const Lights& lights);
