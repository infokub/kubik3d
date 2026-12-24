# KUBIK LowLevel — Design

## 1. Objectif

**KUBIK LowLevel est un moteur autonome de développement et d'exécution de jeux en C++.**

Un développeur doit pouvoir créer un jeu complet en utilisant directement LowLevel, sans dépendre de Runtime, d'un ECS, d'un système de scènes imposé ou de l'Editor.

LowLevel fournit les services techniques du moteur : plateforme, fenêtres, périphériques, entrées, rendu, audio, physique, ressources, temps et outils communs.

Le jeu reste libre de définir sa propre architecture : objets, gameplay, scènes, composants, systèmes, boucle de jeu ou organisation des données.

Runtime sera développé ultérieurement comme une couche supérieure facultative, construite à partir de LowLevel. Il pourra proposer une architecture commune (ECS, Scene, Components, Systems...) sans rendre ces concepts obligatoires pour les utilisateurs de LowLevel.

## 2. Positionnement architectural

```text
                    Jeu C++ utilisateur
        Gameplay · objets · scènes · logique · règles
                           |
                           v
                    KUBIK LowLevel
  +------------------------------------------------------+
  | Core       | Platform   | Devices    | Input          |
  | Graphics   | Audio      | Physics    | Resources      |
  | Maths      | Time       | Logging    | Configuration |
  +------------------------------------------------------+
                           |
                           v
        APIs et bibliothèques système / spécialisées
  +------------------------------------------------------+
  | OS / Win32 | BGFX       | FMOD       | JoltX          |
  +------------------------------------------------------+

       Runtime (ultérieur, facultatif) : construit au-dessus
       de LowLevel. Aucune dépendance inverse.
       Editor (ultérieur) : utilise LowLevel et, si présent,
       Runtime.
```

Dépendances structurantes :

- LowLevel ne dépend ni de Runtime ni de Editor.
- Les modules LowLevel communiquent par des interfaces explicites.
- Les bibliothèques tierces restent encapsulées dans leur module d'intégration.
- Le code de jeu peut utiliser les modules LowLevel directement.
- Runtime ne doit pas imposer ses abstractions au cœur de LowLevel.
- L'Editor ne doit pas être nécessaire pour compiler ou exécuter un jeu.

## 3. Périmètre fonctionnel de LowLevel

### 3.1 Core

Responsabilités :

- Initialisation et arrêt du moteur.
- Cycle de vie des services.
- Gestion des erreurs et des états d'initialisation.
- Configuration du moteur.
- Logging et diagnostic.
- Gestion du temps et des deltas.
- Coordination de la boucle d'exécution, sans imposer le gameplay.

Le Core orchestre les services. Il ne doit pas devenir un conteneur universel dans lequel seraient placées toutes les fonctionnalités.

### 3.2 Platform

Responsabilités :

- Abstraction des fonctions propres au système d'exploitation.
- Création et destruction des fenêtres.
- Événements de fenêtre : fermeture, redimensionnement, focus, minimisation.
- Accès aux informations système nécessaires au moteur.
- Fourniture des handles natifs aux modules qui en ont besoin.

L'implémentation initiale cible Windows et Win32. L'interface ne doit toutefois pas exposer Win32 dans l'API publique générique.

### 3.3 Devices — gestion des périphériques

Responsabilités :

- Découverte et inventaire des périphériques pris en charge.
- Identification, état de connexion et déconnexion.
- Détection des branchements et débranchements à chaud lorsque la plateforme le permet.
- Exposition des capacités des périphériques.
- Sélection et suivi du périphérique actif lorsque cette notion existe.
- Transmission d'informations normalisées aux modules consommateurs.

Le gestionnaire de périphériques ne doit pas réimplémenter les fonctionnalités propres aux modules spécialisés :

- Input exploite les périphériques d'entrée.
- Audio s'appuie sur FMOD pour les périphériques et sorties audio qu'il gère.
- Graphics gère la sélection et les capacités du périphérique GPU dans son propre périmètre.

Les responsabilités exactes entre l'énumération système et les API spécialisées seront fixées lors de l'implémentation, afin d'éviter deux sources de vérité.

### 3.4 Input

Responsabilités :

- Clavier, souris et manettes.
- État courant et transitions des entrées.
- Événements d'entrée.
- Axes, boutons et états analogiques.
- Plusieurs périphériques et changements de connexion.
- API indépendante du backend de plateforme.

LowLevel fournit les données d'entrée brutes et leur état. Les mappings orientés gameplay (actions, bindings propres à un jeu, contrôles contextuels) peuvent être construits au-dessus, sans imposer un système de gameplay à LowLevel.

### 3.5 Graphics

Responsabilités :

- Initialisation du backend graphique et gestion du contexte.
- Abstraction des ressources GPU.
- Buffers, layouts, géométrie et meshes.
- Shaders et programmes.
- Textures et samplers.
- Matériaux et états de rendu.
- Caméras et transformations nécessaires au rendu.
- Soumission des commandes de rendu.
- Render passes et RenderGraph.
- Gestion des vues, du viewport et du redimensionnement.
- Destruction et durée de vie des ressources GPU.

**Backend initial : BGFX, avec Vulkan comme cible de rendu privilégiée.**

BGFX reste un détail d'implémentation de Graphics : les utilisateurs de l'API générique LowLevel ne doivent pas avoir à manipuler directement ses handles ou ses structures.

Le renderer reçoit des commandes et des ressources explicites. Il ne connaît ni ECS, ni Entity, ni Scene, ni gameplay. Il ne parcourt aucune structure de Runtime.

Le code de jeu doit pouvoir créer des meshes, matériaux et caméras, puis soumettre directement des objets au renderer.

Le RenderGraph et les passes organisent l'exécution graphique. Ils ne doivent pas imposer une représentation particulière du monde ou des objets du jeu.

### 3.6 Audio

Responsabilités :

- Initialisation et arrêt du système audio.
- Chargement et gestion des banques et ressources audio.
- Lecture, arrêt, pause et reprise des sons.
- Gestion des instances de lecture.
- Volume, pitch, spatialisation et paramètres audio.
- Écouteur(s) et positionnement 3D.
- Bus, groupes et effets lorsque l'API les expose.
- Gestion des périphériques et sorties via l'intégration audio.

**Middleware prévu : FMOD.**

FMOD est encapsulé dans le module Audio. Les types FMOD ne doivent pas fuiter dans l'API publique générique de LowLevel.

Le module expose des objets et opérations utilisables directement par le code de jeu, sans dépendre d'un système de composants ou d'entités.

### 3.7 Physics

Responsabilités :

- Monde physique et cycle de simulation.
- Corps statiques, dynamiques et cinématiques.
- Formes de collision.
- Matériaux physiques.
- Gravité et paramètres de simulation.
- Requêtes spatiales : raycasts, overlaps et sweeps.
- Événements de collision et de contact.
- Synchronisation explicite avec les transformations utilisées par le jeu et le rendu.

**Moteur physique prévu : JoltX.**

L'intégration physique est isolée dans le module Physics. Les types du moteur physique ne doivent pas devenir les types publics obligatoires de LowLevel.

Physics ne crée ni Entity, ni Component, ni Scene. Le code utilisateur associe librement ses objets de jeu aux corps physiques et décide comment synchroniser leurs transformations.

### 3.8 Resources

Responsabilités :

- Chargement des ressources depuis les sources supportées.
- Identification et résolution des ressources.
- Gestion de leur durée de vie.
- Cache et partage lorsque cela est pertinent.
- Détection et remontée des erreurs de chargement.
- Interfaces communes pour les ressources utilisées par Graphics, Audio et Physics.

Les ressources GPU, audio et physiques conservent leurs contraintes de création et de destruction propres à leur module. Resources coordonne leur accès sans masquer leurs cycles de vie spécifiques.

Le système ne doit pas présupposer un format de scène, un modèle d'Entity ou un workflow propre à l'Editor.

### 3.9 Maths

Responsabilités :

- Vecteurs, matrices et quaternions.
- Transformations et conversions.
- AABB, plans, frustums et volumes géométriques.
- Fonctions mathématiques communes au moteur.

Les types mathématiques partagés appartiennent à LowLevel et ne dépendent d'aucune bibliothèque graphique ou physique tierce.

### 3.10 Time et Logging

Time fournit une mesure cohérente du temps, les deltas et les outils nécessaires au calcul de durées.

Logging fournit des catégories, niveaux et sorties de diagnostic communs aux modules. Les logs doivent permettre d'identifier le module à l'origine d'un message.

## 4. API destinée au développeur de jeux

LowLevel doit être utilisable directement depuis une application C++ autonome.

Le développeur doit pouvoir :

1. Initialiser les services dont son jeu a besoin.
2. Créer une fenêtre et traiter ses événements.
3. Lire les périphériques et les entrées.
4. Créer une caméra, des meshes, des matériaux et des ressources.
5. Soumettre des objets au rendu.
6. Charger et jouer des sons avec FMOD.
7. Créer un monde physique et manipuler des corps avec JoltX.
8. Définir librement ses objets, ses scènes et ses règles de gameplay.
9. Arrêter proprement les services et libérer les ressources.

Exemple conceptuel d'utilisation — ce code exprime le niveau d'usage visé, pas une API déjà définie :

```cpp
int main()
{
    Kubik::LowLevel::Core::Engine engine;
    engine.initialize();

    auto& window = engine.platform().createWindow(/* configuration */);

    auto& input = engine.input();
    auto& renderer = engine.graphics();
    auto& audio = engine.audio();
    auto& physics = engine.physics();

    while (window.isOpen())
    {
        engine.platform().pollEvents();
        engine.time().update();

        // Gameplay entièrement défini par le jeu.
        // Aucun ECS ou système de scènes n'est imposé.

        renderer.beginFrame();
        // Soumission explicite des objets à dessiner.
        renderer.endFrame();

        audio.update();
        physics.update(engine.time().deltaTime());
    }

    engine.shutdown();
}
```

L'API finale sera définie à partir des besoins réels des modules. Cet exemple ne justifie pas à lui seul la création d'un objet `Engine`, d'un singleton ou d'un accès global aux services.

## 5. Règles d'architecture

1. **LowLevel est autonome.** Il doit permettre de créer et d'exécuter un jeu sans Runtime ni Editor.
2. **Aucune dépendance ascendante.** LowLevel ne connaît jamais Runtime ou Editor.
3. **Pas d'ECS imposé.** Entity, Component, System et World ne font pas partie des fondations obligatoires de LowLevel.
4. **Pas de Scene imposée.** Le développeur choisit sa représentation du monde et son organisation gameplay.
5. **Pas de dépendance tierce exposée inutilement.** BGFX, FMOD et JoltX sont encapsulés dans leurs modules.
6. **Pas de fuite de responsabilités.** Graphics ne gère pas le gameplay ; Physics ne gère pas les entités ; Devices ne remplace pas Input ou Audio.
7. **Cycle de vie explicite.** Initialisation, mise à jour, arrêt et destruction des ressources doivent être déterministes.
8. **API orientée utilisateur.** Les abstractions sont conçues pour être utilisées directement depuis du code de jeu.
9. **Pas de surarchitecture anticipée.** Une abstraction n'est ajoutée que lorsqu'elle répond à un besoin identifié.
10. **Modules indépendants autant que possible.** Un jeu peut n'initialiser que les services dont il a besoin.

## 6. Organisation des couches du projet

### LowLevel

Bibliothèque moteur autonome. Elle contient les services techniques et leurs intégrations.

### Runtime — étape ultérieure

Bibliothèque facultative construite au-dessus de LowLevel.

Elle pourra fournir notamment :

- ECS.
- Entity, Component, System et World.
- Scene et gestion des scènes.
- Transform et hiérarchie.
- Systèmes de visibilité et de préparation du rendu.
- Abstractions partagées de gameplay.

Runtime utilisera les capacités de LowLevel au lieu de les réimplémenter. Un jeu pourra choisir Runtime ou utiliser directement LowLevel.

### Editor — étape ultérieure

Application Qt 6 utilisant LowLevel pour le rendu et les services du moteur.

Elle pourra également exploiter Runtime lorsqu'il sera disponible, mais ne doit pas devenir une dépendance de LowLevel.

## 7. Ordre de réalisation

L'ordre ci-dessous vise à obtenir rapidement un moteur réellement utilisable, sans construire prématurément toutes les fonctionnalités.

### Phase 1 — Socle d'exécution

- Core : cycle de vie et orchestration des services.
- Platform : fenêtre Win32, événements et redimensionnement.
- Time et Logging.
- Input : clavier et souris.
- Sandbox comme application cliente de LowLevel.

**Résultat attendu :** une application C++ utilise LowLevel pour ouvrir une fenêtre, traiter les événements et exécuter sa boucle de jeu.

### Phase 2 — Graphics utilisable

- Initialisation et arrêt de Graphics.
- Backend BGFX et cible Vulkan.
- Ressources GPU : buffers, shaders, textures.
- Meshes et matériaux.
- Caméra et transformations.
- Soumission explicite d'objets.
- Gestion du viewport et du redimensionnement.
- Passes de base et organisation du rendu.

**Résultat attendu :** le cube actuel est reconstruit en utilisant l'API publique de LowLevel, sans code BGFX dans le jeu client.

### Phase 3 — Devices et Input complet

- Inventaire des périphériques.
- Détection des connexions et déconnexions.
- Manettes et états analogiques.
- Gestion des périphériques actifs et de leurs capacités.

**Résultat attendu :** le jeu utilise plusieurs périphériques à travers une API cohérente.

### Phase 4 — Resources

- Chargement et identification des ressources.
- Gestion de durée de vie et cache.
- Intégration progressive des ressources Graphics.
- Contrats de chargement et remontée des erreurs.

**Résultat attendu :** le jeu consomme des ressources sans gérer manuellement chaque étape de chargement bas niveau.

### Phase 5 — Audio / FMOD

- Initialisation du système FMOD.
- Chargement des ressources audio.
- Lecture et gestion des instances.
- Volume, spatialisation et écouteur.
- Gestion des sorties audio.

**Résultat attendu :** un jeu peut intégrer un système audio complet via LowLevel.

### Phase 6 — Physics / JoltX

- Initialisation du monde physique.
- Corps et formes de collision.
- Simulation.
- Requêtes spatiales.
- Événements de collision.
- Synchronisation laissée au code client.

**Résultat attendu :** un jeu peut utiliser la physique sans ECS ni Runtime.

### Phase 7 — Consolidation du moteur autonome

- Exemple de jeu client sans Runtime.
- Validation des cycles de vie et de la destruction des ressources.
- Cohérence des API publiques.
- Documentation des modules et de leur utilisation.
- Stabilisation des interfaces avant l'ajout de Runtime.

**Résultat attendu :** KUBIK LowLevel constitue une base suffisante pour développer un jeu C++ autonome.

### Phase 8 — Runtime

Seulement après validation de LowLevel :

- Définir les abstractions partagées.
- Ajouter ECS et Scene.
- Construire les systèmes Runtime à partir des services LowLevel.
- Préserver la possibilité d'utiliser LowLevel sans Runtime.

## 8. Critère de réussite

LowLevel est considéré comme suffisamment abouti lorsque le développeur peut réaliser un petit jeu C++ autonome qui :

- ouvre une fenêtre ;
- gère les entrées et les périphériques ;
- affiche des meshes avec matériaux et caméra ;
- charge et joue des sons via FMOD ;
- simule des corps physiques via JoltX ;
- gère ses ressources et son temps ;
- définit librement ses objets, scènes et règles ;
- compile et s'exécute sans Runtime ni Editor.

**Principe directeur : LowLevel fournit tout ce dont un jeu a techniquement besoin ; le jeu décide lui-même comment il est organisé.**
