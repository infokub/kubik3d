#pragma once

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>

#include <graphics/export.h>

namespace Kubik::LowLevel::Graphics
{
    class Renderer;
    class RenderPipeline;

    // Représente un programme graphique composé d'un vertex shader et
    // d'un fragment shader compilés pour le backend graphique utilisé.
    //
    // RAII : la ressource GPU est détruite avec l'objet. Non copiable,
    // déplaçable.
    class KUBIK_GRAPHICS_LL ShaderProgram
    {
    public:
        ShaderProgram();
        ~ShaderProgram();

        ShaderProgram(const ShaderProgram&) = delete;
        ShaderProgram& operator=(const ShaderProgram&) = delete;

        ShaderProgram(ShaderProgram&& other) noexcept;
        ShaderProgram& operator=(ShaderProgram&& other) noexcept;

        // Définit le dossier racine global des shaders compilés.
        // À configurer avant le premier appel à load().
        static void setShaderRoot(const std::filesystem::path& root);
        static const std::filesystem::path& shaderRoot();

        // Charge un programme à partir de son handle logique.
        //
        // Convention :
        //     shaderRoot() / subfolder / graphicsApi / name /
        //         vs_name.bin
        //         fs_name.bin
        //
        // Exemple avec Vulkan et le handle "basecolor" :
        //     out/vulkan/basecolor/vs_basecolor.bin
        //     out/vulkan/basecolor/fs_basecolor.bin
        //
        // graphicsApi correspond au backend graphique utilisé.
        // subfolder est optionnel et permet de séparer plusieurs ensembles
        // de shaders sans modifier le dossier racine.
        bool load(const std::string& name, const std::filesystem::path& subfolder = {});

        // Charge un programme depuis deux fichiers compilés explicitement.
        // Permet de sortir de la convention de nommage standard.
        bool loadFromFiles(
            const std::filesystem::path& vertexShaderPath,
            const std::filesystem::path& fragmentShaderPath
        );

        void unload();

        bool isValid() const;

    private:
        // Index interne bgfx::ProgramHandle::idx.
        // Aucun type BGFX n'est exposé dans l'interface publique.
        uint16_t internalProgramIndex() const;

        friend class Renderer;
        friend class RenderPipeline;

        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };
}