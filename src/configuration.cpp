#include "project/configuration.h"
#include "project/trail.h"

void configure_planet_shader(Shader &shader)
{
    shader.use();
    shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
    shader.setVec3("material.ambient",	0.1, 0.1, 0.3);
    shader.setVec3("material.diffuse", 0.5, 0.4, 0.4);
    shader.setVec3("material.specular", 0.04, 0.04, 0.7);
    shader.setFloat("material.shininess", 0.01*128);
    shader.setVec3("light.ambient", 1.0f, 0.96f, 0.84f);
    shader.setVec3("light.diffuse", 0.5f, 0.5f, 0.5f); // darkened
    shader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);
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

void initialize_sun(Body &body) {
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