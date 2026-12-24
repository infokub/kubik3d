#include "ShaderProgram.h"

#include <fstream>
#include <vector>

#include <bgfx/bgfx.h>

namespace Kubik::LowLevel::Graphics
{
    namespace
    {
        bool readFile(const std::filesystem::path& path, std::vector<uint8_t>& out)
        {
            std::ifstream file(path, std::ios::binary | std::ios::ate);
            if (!file)
                return false;

            const std::streamsize size = file.tellg();
            if (size <= 0)
                return false;

            file.seekg(0, std::ios::beg);
            out.resize(static_cast<size_t>(size));
            return static_cast<bool>(file.read(reinterpret_cast<char*>(out.data()), size));
        }

        bgfx::ShaderHandle createShaderFromFile(const std::filesystem::path& path)
        {
            std::vector<uint8_t> data;
            if (!readFile(path, data))
                return BGFX_INVALID_HANDLE;

            const bgfx::Memory* memory = bgfx::copy(data.data(), static_cast<uint32_t>(data.size()));
            bgfx::ShaderHandle handle = bgfx::createShader(memory);

            if (bgfx::isValid(handle))
                bgfx::setName(handle, path.filename().string().c_str());

            return handle;
        }
    }

    struct ShaderProgram::Impl
    {
        bgfx::ProgramHandle program = BGFX_INVALID_HANDLE;
    };

    namespace
    {
        std::filesystem::path& shaderRootStorage()
        {
            static std::filesystem::path root;
            return root;
        }
    }

    void ShaderProgram::setShaderRoot(const std::filesystem::path& root)
    {
        shaderRootStorage() = root;
    }

    const std::filesystem::path& ShaderProgram::shaderRoot()
    {
        return shaderRootStorage();
    }

    ShaderProgram::ShaderProgram()
        : m_impl(std::make_unique<Impl>())
    {
    }

    ShaderProgram::~ShaderProgram()
    {
        unload();
    }

    ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept
        : m_impl(std::move(other.m_impl))
    {
        other.m_impl = std::make_unique<Impl>();
    }

    ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept
    {
        if (this != &other)
        {
            unload();
            m_impl = std::move(other.m_impl);
            other.m_impl = std::make_unique<Impl>();
        }
        return *this;
    }

    bool ShaderProgram::load(const std::string& name, const std::filesystem::path& subfolder)
    {
        // Convention de nommage imposée ; l'emplacement racine reste au
        // choix du développeur (setShaderRoot, configuré une fois), avec un
        // subfolder optionnel pour séparer plusieurs ensembles de shaders.
        // Un seul backend supporté : Vulkan est le backend imposé du projet
        // (GRAPHICS.md §2).
        const std::filesystem::path backendDir = shaderRoot() / subfolder / "vulkan" / name;
        const std::filesystem::path vsPath = backendDir / ("vs_" + name + ".bin");
        const std::filesystem::path fsPath = backendDir / ("fs_" + name + ".bin");

        return loadFromFiles(vsPath, fsPath);
    }

    bool ShaderProgram::loadFromFiles(
        const std::filesystem::path& vertexShaderPath,
        const std::filesystem::path& fragmentShaderPath)
    {
        unload();

        bgfx::ShaderHandle vsh = createShaderFromFile(vertexShaderPath);
        bgfx::ShaderHandle fsh = createShaderFromFile(fragmentShaderPath);

        if (!bgfx::isValid(vsh) || !bgfx::isValid(fsh))
        {
            if (bgfx::isValid(vsh))
                bgfx::destroy(vsh);
            if (bgfx::isValid(fsh))
                bgfx::destroy(fsh);
            return false;
        }

        // true : le programme prend possession des shaders et les détruit
        // avec lui (évite d'avoir à les garder/détruire séparément).
        m_impl->program = bgfx::createProgram(vsh, fsh, true);

        return bgfx::isValid(m_impl->program);
    }

    void ShaderProgram::unload()
    {
        if (bgfx::isValid(m_impl->program))
        {
            bgfx::destroy(m_impl->program);
            m_impl->program = BGFX_INVALID_HANDLE;
        }
    }

    bool ShaderProgram::isValid() const
    {
        return bgfx::isValid(m_impl->program);
    }

    uint16_t ShaderProgram::internalProgramIndex() const
    {
        return m_impl->program.idx;
    }
}