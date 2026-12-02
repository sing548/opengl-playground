#pragma once

#include "shader-base.h"

#include <vector>

class ComputeShader : public ShaderBase
{
public:
    ComputeShader(const std::filesystem::path computePath) 
    : ComputeShader(std::vector<std::filesystem::path>{ computePath })
    { }

    ComputeShader(const std::vector<std::filesystem::path>& paths)
    {
        std::vector<std::string> names      { "prefix" };
        std::vector<std::string> sources    { "#version 460 core\n"};

        for (const auto& path : paths)
        {
            names.push_back(path.filename().string());
            sources.push_back(ReadShaderFile(path));
        }

        GLuint compute = CompileStage(GL_COMPUTE_SHADER, sources, names, "COMPUTE");

        ID = glCreateProgram();
        glAttachShader(ID, compute);
        glLinkProgram(ID);
        glDeleteShader(compute);
        
        CheckCompileErrors(ID, "PROGRAM", names);

        GLint size[3];
        glGetProgramiv(ID, GL_COMPUTE_WORK_GROUP_SIZE, size);
        groupSize_ = static_cast<uint32_t>(size[0]);
    }

    void DispatchFor(uint32_t n)
    {
        Use();
        glDispatchCompute((n + groupSize_ - 1) / groupSize_, 1, 1);
    }

    void Dispatch(uint32_t x, uint32_t y = 1, uint32_t z = 1)
    {
        Use();
        glDispatchCompute(x, y, z);
    }
private:
    uint32_t groupSize_ = 1;
};
