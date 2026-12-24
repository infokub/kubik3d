# KUBIK Engine — LowLevel / Graphics

## 1. Objectif

Graphics est le module graphique de KUBIK Engine, dans la couche LowLevel.

Il fournit une API graphique générique permettant de développer un jeu complet en C++ sans dépendre de Runtime, de son ECS ou de son système de Scene.

Le module doit être utilisable directement depuis une Sandbox, qui représente le développeur du jeu.

L'API publique doit rester simple et masquer les détails du backend graphique.

## 2. Backend graphique

### Décision actée

- Backend : BGFX.
- API graphique effective : Vulkan.
- Vulkan est le backend imposé.
- Aucun fallback DirectX.
- Aucun backend Direct3D 11 ou 12.
- Aucun code DXGI.
- Windows est la plateforme système, pas le backend graphique.

BGFX est une dépendance externe du projet.

Il est compilé une seule fois par `external/bgfx.cmake`, puis lié au module Graphics. Ses sources ne doivent pas être intégrées une seconde fois dans Graphics.

### Encapsulation

BGFX reste strictement interne à l'implémentation de Graphics.

L'API publique KUBIK ne doit exposer :
- aucun type `bgfx::*` ;
- aucun handle BGFX ;
- aucun buffer GPU BGFX ;
- aucun détail propre à Vulkan.

Le développeur utilisant Graphics manipule exclusivement les types publics de KUBIK.

## 3. Organisation des fichiers

Organisation retenue :

    src/lowlevel/
    ├── maths/
    │   ├── Vector2.h
    │   ├── Vector3.h
    │   └── Matrix4.h
    │
    └── graphics/
        ├── CMakeLists.txt
        ├── export.h
        │
        ├── core/
        │   ├── RenderContext.h
        │   ├── RenderContext.cpp
        │   ├── ShaderProgram.h
        │   └── ShaderProgram.cpp
        │
        └── rendering/
            ├── Renderer.h
            ├── Renderer.cpp
            ├── Mesh.h
            ├── Mesh.cpp
            ├── Renderable.h
            ├── Camera.h
            └── View.h

`Matrix4` appartient à Maths : c'est un type mathématique générique, indépendant de Graphics.

`Mesh` appartient à `graphics/rendering/`.

`Renderer` appartient à `graphics/rendering/`.

`RenderContext` et `ShaderProgram` appartiennent à `graphics/core/`.

## 4. Namespace et imports

Namespace du module :

    Kubik::LowLevel::Graphics

Imports publics :

    #include <graphics/core/RenderContext.h>
    #include <graphics/core/ShaderProgram.h>

    #include <graphics/rendering/Renderer.h>
    #include <graphics/rendering/Mesh.h>
    #include <graphics/rendering/Renderable.h>
    #include <graphics/rendering/Camera.h>
    #include <graphics/rendering/View.h>

    #include <maths/Vector3.h>
    #include <maths/Matrix4.h>

Les types mathématiques restent dans leur namespace Maths.

## 5. RenderContext

### Responsabilité

`RenderContext` est le point d'entrée technique du backend graphique.

Il est responsable de :
- l'initialisation de BGFX ;
- la création du contexte graphique à partir de la fenêtre fournie par Platform ;
- l'utilisation du backend Vulkan ;
- la gestion du cycle des frames ;
- l'arrêt propre de BGFX.

Il conserve impérativement son nom `RenderContext`.

Il s'appelait auparavant `GfxContext`. Un renommage intermédiaire en `GraphicsContext` avait été proposé puis rejeté ; le nom finalement acté est `RenderContext`.

### API

    init(window)
    frame()
    shutdown()

`frame()` avance le backend BGFX d'une frame.

L'initialisation BGFX, le cycle des frames et l'arrêt appartiennent à `RenderContext`, pas à `main.cpp`.

`main.cpp` ne doit pas dépendre directement de BGFX.

### Limites

`RenderContext` ne gère pas les Renderables, les Mesh, les Camera ou les Views.

Il ne constitue pas le Renderer.

## 6. Mesh

### Responsabilité

`Mesh` représente les données géométriques CPU.

La classe existe déjà.

Elle contient notamment :
- `vertices`
- `triangles`
- `normals`

Elle possède également `CalculateNormals()`.

Un `Mesh` CPU n'est pas un buffer GPU.

### Gestion GPU

Le Renderer est responsable de transformer un Mesh CPU en ressource exploitable par le GPU.

L'API prévue est :

    MeshHandle createMesh(const Mesh& mesh);
    void destroyMesh(MeshHandle mesh);

`MeshHandle` représente une référence opaque vers une ressource GPU gérée par le Renderer.

Le développeur ne manipule jamais directement les buffers BGFX.

## 7. ShaderProgram

### Responsabilité

`ShaderProgram` représente un programme graphique chargé explicitement par le développeur du jeu.

Il appartient à `graphics/core/`.

Le développeur choisit ses shaders et leur emplacement.

Aucun shader, chemin de fichier ou programme graphique propre à un jeu ne doit être imposé par Graphics.

La gestion des ressources doit respecter leur durée de vie.

Les opérations de chargement et de libération (`load` / `unload`) ainsi que la gestion RAII ont été retenues comme principe de conception.

### Décision actée

`ShaderProgram` est non copiable (ressource GPU unique) et déplaçable.

Un dossier racine global (`ShaderProgram::setShaderRoot`) est configuré une
seule fois par le développeur (typiquement dans `main()`), avant tout `load`.
Il reste au choix du développeur : Graphics impose uniquement la convention
de nommage à l'intérieur de ce dossier, jamais son emplacement.

Deux modes de chargement :

- `load(name, subfolder = {})` : résolution par convention de nommage sous le
  root global, `shaderRoot() / subfolder / "vulkan" / ("vs_" + name + ".bin")`
  et `"fs_" + name + ".bin"`. `subfolder` est optionnel (vide par défaut) et
  permet de séparer plusieurs ensembles de shaders (moteur, mod, DLC...) sans
  reconfigurer `shaderRoot()` entre deux appels. Le sous-dossier `vulkan/` est
  fixe : il n'y a pas d'abstraction multi-backend, conformément à la décision
  actée en §2 (Vulkan est le backend imposé).
- `loadFromFiles(vertexShaderPath, fragmentShaderPath)` : chargement depuis des
  chemins explicites, indépendant du root global, pour les cas hors convention.

Les fichiers chargés sont des shaders déjà compilés pour Vulkan via la
toolchain BGFX (`shaderc`). Graphics ne compile pas de shaders lui-même.

## 8. Renderable

### Responsabilité

Un `Renderable` décrit un objet à rendre.

Il regroupe les informations nécessaires à son rendu :
- le Mesh GPU référencé par `MeshHandle` ;
- le matériau, représenté par un `ShaderProgram` ;
- sa transformation.

Un Renderable ne connaît pas la Camera.

Un Renderable ne connaît pas la View.

Il décrit uniquement l'objet à rendre.

### Indépendance

La relation retenue est :

    Renderable < Camera <=> View

Le Renderable est indépendant du point de vue et de la destination de rendu.

La View détermine comment et où les objets sont rendus.

## 9. Camera

### Responsabilité

La Camera représente un point de vue.

Elle définit :
- la matrice View ;
- la matrice Projection.

Elle ne gère pas les Renderables.

Elle ne gère pas les ressources GPU.

Elle est associée à une View.

## 10. View

### Responsabilité

Une View représente une configuration de rendu et sa destination.

Elle associe notamment :
- une Camera ;
- une cible de rendu ;
- un viewport ;
- des paramètres de rendu.

Une Camera est associée à une View.

Un Renderable, en revanche, ne dépend pas d'une View.

### Évolution prévue

La View portera à terme toute la logique d'orchestration des render passes.

Elle constitue le niveau d'abstraction le plus élevé avant la sortie vers l'écran.

Cette responsabilité est une décision d'architecture.

Le système complet de render passes n'est pas encore défini et ne doit pas être inventé prématurément.

## 11. Renderer

### Décision actée

`Renderer` remplace `RenderDevice`.

Le nom `RenderDevice` a été abandonné au profit de `Renderer`.

Le Renderer est la façade graphique utilisée par le développeur du jeu.

Il est responsable de :
- la gestion des ressources GPU ;
- la création et la destruction des Mesh GPU ;
- l'enregistrement des Renderables ;
- le traitement des Renderables pour une View ;
- la traduction des opérations publiques KUBIK vers BGFX.

Il ne parcourt pas l'ECS et ne dépend pas de Runtime.

### API retenue

    renderer.submit(renderable);
    renderer.render(view);
    graphics.frame();

La séparation des responsabilités est la suivante :

- `submit(renderable)` : transmet un Renderable au Renderer.
- `render(view)` : demande le rendu pour une View.
- `RenderContext::frame()` : avance BGFX.

Le Renderer ne remplace pas RenderContext.

### Multi-View

Plusieurs Views peuvent être rendues au cours d'une même frame.

Exemple :

    renderer.submit(renderable);

    renderer.render(mainView);
    renderer.render(minimapView);

    graphics.frame();

Le rendu d'une View ne doit pas empêcher le rendu des autres Views pendant la même frame.

Un même ensemble de Renderables peut donc être exploité par plusieurs Views.

### Gestion des soumissions

Le contrat définitif de durée de vie des soumissions, de mise à jour et de suppression des Renderables reste à stabiliser.

L'ajout d'un `beginFrame()` et la vidange automatique des soumissions avaient été proposés, puis contestés.

Aucun nettoyage automatique des soumissions ne doit être considéré comme une décision actée.

## 12. API côté Sandbox

L'API doit être ergonomique et orientée développeur de jeu.

Le développeur :
- crée ses Mesh ;
- choisit ses shaders ;
- configure ses matériaux ;
- définit ses Renderables ;
- configure ses Camera ;
- crée ses Views ;
- demande au Renderer de les rendre.

Il ne doit pas avoir à :
- manipuler des buffers GPU ;
- manipuler des handles BGFX ;
- appeler directement BGFX ;
- connaître les détails internes de Vulkan.

Graphics est une API de moteur, pas le code d'un jeu particulier.

## 13. Neutralité du module

Graphics ne doit imposer aucune donnée spécifique à un jeu.

Sont notamment exclus :
- un cube codé en dur ;
- une caméra de jeu imposée ;
- un mouvement de caméra imposé ;
- un shader imposé ;
- un chemin de shader imposé ;
- une couleur `basecolor` imposée ;
- un matériau ou une géométrie par défaut propres à une Sandbox.

Le développeur choisit librement ses géométries, ses shaders, ses matériaux, ses Camera et ses paramètres de rendu.

## 14. CMake et exports

Graphics est une bibliothèque partagée :

    Kubik.LowLevel.Graphics

Elle utilise la macro d'export définie dans :

    graphics/export.h

La définition de compilation utilisée pour construire la DLL est :

    KUBIK_GRAPHICS_LL_EXPORTS

Les classes possédant une implémentation compilée et exportant des symboles doivent utiliser la macro d'export.

Les types purement déclaratifs ou header-only n'ont pas besoin d'export.

Dépendances :
- `bgfx` : dépendance privée ;
- `Kubik.LowLevel.Platform` : dépendance publique ;
- `Kubik.LowLevel.Maths` : dépendance publique.

Les headers publics de Graphics doivent être accessibles depuis le répertoire `src/lowlevel`.

## 15. Frontières architecturales

Graphics appartient exclusivement à LowLevel.

Il ne dépend pas de :
- Runtime ;
- ECS ;
- Scene ;
- gameplay ;
- Editor.

Runtime pourra ultérieurement exploiter Graphics pour construire ses propres systèmes de rendu.

Graphics doit rester utilisable sans Runtime.

## 16. Hors périmètre actuel

Les éléments suivants ne font pas partie du contrat immédiat :

- RenderGraph ;
- système complet de render passes ;
- intégration ECS ;
- RenderWorld ;
- système de Scene ;
- logique de gameplay ;
- fonctionnalités spécifiques à l'Editor.

L'objectif immédiat est de construire un module Graphics fonctionnel, avec ses responsabilités clairement séparées et son backend Vulkan opérationnel.

Les extensions futures doivent respecter les abstractions déjà définies, sans les rendre dépendantes de Runtime.