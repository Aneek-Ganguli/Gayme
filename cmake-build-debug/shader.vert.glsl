#version 450


void main() {
    float z = 0.0; // keep 0.0 if you want it at the near plane
    if (gl_VertexIndex == 0) {
        gl_Position = vec4(-0.5, -0.5, z, 1.0);
    } else if (gl_VertexIndex == 1) {
        gl_Position = vec4( 0.5, -0.5, z, 1.0);
    } else {
        gl_Position = vec4( 0.0,  0.5, z, 1.0);
    }
}