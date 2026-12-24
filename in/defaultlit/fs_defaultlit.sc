$input v_viewPosition, v_viewNormal

#include <bgfx_shader.sh>

#define MAX_DIRECTIONAL_LIGHTS 8

uniform vec4 u_color;
uniform vec4 u_lightDirection[MAX_DIRECTIONAL_LIGHTS];
uniform vec4 u_lightColor[MAX_DIRECTIONAL_LIGHTS];
uniform vec4 u_lightParameters[MAX_DIRECTIONAL_LIGHTS];
uniform vec4 u_lightCount;

void main()
{
    const vec3 ambientColor = vec3(0.18, 0.18, 0.18);

    const float specularStrength = 0.35;
    const float shininess = 32.0;

    vec3 normal = normalize(v_viewNormal);
    vec3 viewDir = normalize(-v_viewPosition);

    vec3 lighting = ambientColor;

    for (int i = 0; i < MAX_DIRECTIONAL_LIGHTS; ++i)
    {
        if (float(i) >= u_lightCount.x)
            break;

        // Direction de propagation exprimée en view space.
        vec3 lightDir = normalize(-u_lightDirection[i].xyz);
        vec3 lightColor = u_lightColor[i].rgb;
        float intensity = u_lightParameters[i].x;

        // Blinn-Phong diffuse component.
        float diffuse = max(dot(normal, lightDir), 0.0);

        // Blinn-Phong specular component.
        vec3 halfDir = normalize(lightDir + viewDir);

        float specular = 0.0;

        if (diffuse > 0.0)
        {
            specular = pow(
                max(dot(normal, halfDir), 0.0),
                shininess
            );
        }

        lighting += intensity * lightColor * diffuse;
        lighting += intensity * lightColor * specular * specularStrength;
    }

    gl_FragColor = vec4(u_color.rgb * lighting, u_color.a);
}