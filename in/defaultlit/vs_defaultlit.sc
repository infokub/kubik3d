$input a_position, a_normal
$output v_viewPosition, v_viewNormal

#include <bgfx_shader.sh>

void main()
{
    vec4 viewPosition = mul(u_modelView, vec4(a_position, 1.0));

    v_viewPosition = viewPosition.xyz;
    v_viewNormal = normalize(mul(u_modelView, vec4(a_normal, 0.0)).xyz);

    gl_Position = mul(u_modelViewProj, vec4(a_position, 1.0));
}