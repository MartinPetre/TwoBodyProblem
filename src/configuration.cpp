#include "project/configuration.h"
#include "project/trail.h"

void configure_planet_shader(Shader &shader)
{
    shader.use();

    shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);

    // Material
    shader.setVec3("material.ambient",  0.18f, 0.25f, 0.45f);
    shader.setVec3("material.diffuse",  0.35f, 0.55f, 0.95f);
    shader.setVec3("material.specular", 0.15f, 0.20f, 0.30f);
    shader.setFloat("material.shininess", 32.0f);

    // Light
    shader.setVec3("light.ambient",  0.45f, 0.50f, 0.65f);
    shader.setVec3("light.diffuse",  0.85f, 0.85f, 0.85f);
    shader.setVec3("light.specular", 0.7f, 0.7f, 0.7f);
}

void initialize_planet(Body &body) {
    glGenVertexArrays(1, &body.VAO);
    glGenBuffers(1, &body.VBO);
    glBindVertexArray(body.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, body.VBO);
    glBufferData(GL_ARRAY_BUFFER,
        body.vertices.size() * sizeof(Vertex),
        body.vertices.data(),
        GL_STATIC_DRAW);
    // position attribute
    glVertexAttribPointer(0, 3, GL_DOUBLE, GL_FALSE, 2*sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    // normal attribute
    glVertexAttribPointer(1, 3, GL_DOUBLE, GL_FALSE, 2*sizeof(Vertex), (void*)sizeof(Vertex));
    glEnableVertexAttribArray(1);
}

void initialize_star(Body &body) {
    // build and configure shader program
    glGenVertexArrays(1, &body.VAO);
    glBindVertexArray(body.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, body.VBO);
    glBufferData(GL_ARRAY_BUFFER,
        body.vertices.size() * sizeof(Vertex),
        body.vertices.data(),
        GL_STATIC_DRAW);
    // position attribute
    glVertexAttribPointer(0, 3, GL_DOUBLE, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);    
}

void initialize_trail(Body &body) {
    // build and configure shader program
    glGenVertexArrays(1, &body.VAO);
    glGenBuffers(1, &body.VBO);

    glBindVertexArray(body.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, body.VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        trail_length * sizeof(Vertex),
        nullptr,
        GL_DYNAMIC_DRAW
    );
    // position attribute
    glVertexAttribPointer(0, 3, GL_DOUBLE, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
}