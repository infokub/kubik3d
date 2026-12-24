#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace Kubik::LowLevel::Maths {

struct Vector3 {
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;

    constexpr Vector3() = default;

    constexpr Vector3(float x, float y, float z)
        : x(x), y(y), z(z) {}

    // Constants

/**
 * @brief Initialise et retourne le vecteur nul (origin) pour l'espace 3D.
 * 
 * Ce membre statique fournit une méthode compile-time (*constexpr*) efficace pour créer un {@link Vector3} dont toutes les composantes sont initialisées à zéro (X=0, Y=0, Z=0). 
 * Mathématiquement, il représente le vecteur nul et est fondamentalement utilisé dans de nombreux contextes géométriques et physiques du projet.
 * 
 * Son utilisation garantit non seulement l'état par défaut ou l'absence de décalage (déplacement nul), mais assure également des performances optimales car son calcul peut être effectué en temps de compilation, évitant ainsi toute surcharge d'exécution. Il est idéal pour initialiser des positions, des vélocités, ou des vecteurs de normale qui doivent représenter l'origine du système de coordonnées local.
 * 
 * @return const Vector3 Un vecteur constant représentant les coordonnées {0.f, 0.f, 0.f}.
 */
    static constexpr Vector3 zero()     { return {  0.f,  0.f,  0.f }; }
/**
 * @brief Construit un vecteur de magnitude égale à (1, 1, 1).
 *
 * Ce vecteur représente une référence spatiale où les trois coordonnées (X, Y, Z) sont égales à 1.f.
 * Il est utile pour initialiser des valeurs unitaires ou pour définir des échelles de base dans les calculs vectoriels.
 *
 * @return Vector3 Un vecteur constant dont chaque composante est fixée à 1.f.
 */
    static constexpr Vector3 one()      { return {  1.f,  1.f,  1.f }; }

/**
 * @brief Fournit le vecteur de direction canonique "Up".
 * 
 * Ce vecteur représente l'orientation verticale positive dans le système de coordonnées locales. Il sert de vecteur unité définissant l'axe Y positif, essentiel pour établir les bases d'un système de référence tridimensionnel cohérent (par exemple, dans le calcul des transformations ou des normales).
 * 
 * @return Vector3 Le vecteur constant représentant la direction ascendante $(0, 1, 0)$.
 */
    static constexpr Vector3 up()       { return {  0.f,  1.f,  0.f }; }
    static constexpr Vector3 down()     { return {  0.f, -1.f,  0.f }; }

    static constexpr Vector3 right()    { return {  1.f,  0.f,  0.f }; }
    static constexpr Vector3 left()     { return { -1.f,  0.f,  0.f }; }

    static constexpr Vector3 forward()  { return {  0.f,  0.f,  1.f }; }
    static constexpr Vector3 backward() { return {  0.f,  0.f, -1.f }; }

    // Access

    float& operator[](std::size_t index) {
        return (&x)[index];
    }

    const float& operator[](std::size_t index) const {
        return (&x)[index];
    }

    // Arithmetic

    constexpr Vector3 operator+(const Vector3& o) const {
        return { x + o.x, y + o.y, z + o.z };
    }

    constexpr Vector3 operator-(const Vector3& o) const {
        return { x - o.x, y - o.y, z - o.z };
    }

    constexpr Vector3 operator*(float s) const {
        return { x * s, y * s, z * s };
    }

    constexpr Vector3 operator/(float s) const {
        return { x / s, y / s, z / s };
    }

    constexpr Vector3 operator-() const {
        return { -x, -y, -z };
    }

    Vector3& operator+=(const Vector3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }

    Vector3& operator-=(const Vector3& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }

    Vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    Vector3& operator/=(float s) {
        x /= s;
        y /= s;
        z /= s;
        return *this;
    }

    // Math

    [[nodiscard]]
    float lengthSq() const {
        return x * x + y * y + z * z;
    }

    [[nodiscard]]
/**
 * Calcule la longueur (ou norme) du vecteur en utilisant le théorème de Pythagore.
 * 
 * Ce calcul est réalisé en prenant la racine carrée de la somme des carrés 
 * de ses composantes cartésiennes (x, y, z). Il s'agit de la distance euclidienne 
 * par rapport à l'origine du repère (0, 0, 0).
 * @return La longueur scalaire du vecteur.
 */
    float length() const {
        return std::sqrt(lengthSq());
    }

    [[nodiscard]]
    Vector3 normalized() const {
        const float l = length();
        return l > 0.f ? (*this / l) : zero();
    }

    [[nodiscard]]
    float distanceSq(const Vector3& o) const {
        return (*this - o).lengthSq();
    }

    [[nodiscard]]
    float distance(const Vector3& o) const {
        return (*this - o).length();
    }

    static float dot(const Vector3& a, const Vector3& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    static Vector3 cross(const Vector3& a, const Vector3& b) {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    static float distanceSq(const Vector3& a, const Vector3& b) {
        return (a - b).lengthSq();
    }

    static float distance(const Vector3& a, const Vector3& b) {
        return (a - b).length();
    }

    static Vector3 min(const Vector3& a, const Vector3& b) {
        return {
            std::min(a.x, b.x),
            std::min(a.y, b.y),
            std::min(a.z, b.z)
        };
    }

    static Vector3 max(const Vector3& a, const Vector3& b) {
        return {
            std::max(a.x, b.x),
            std::max(a.y, b.y),
            std::max(a.z, b.z)
        };
    }

    static Vector3 lerp(const Vector3& a, const Vector3& b, float t) {
        return a + (b - a) * t;
    }

    static bool nearlyEqual(
        const Vector3& a,
        const Vector3& b,
        float epsilon = 0.00001f
        ) {
        return
            std::abs(a.x - b.x) <= epsilon &&
            std::abs(a.y - b.y) <= epsilon &&
            std::abs(a.z - b.z) <= epsilon;
    }
};

inline Vector3 operator*(float s, const Vector3& v) {
    return v * s;
}

}