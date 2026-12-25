#include "project/rendering.h"
#include "project/trail.h"
#include "project/camera.h"
#include "project/general.h"

void configure_planet_material(Shader &shader, Material material)
{
    shader.use();

    shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);

    // Material
    shader.setVec3("material.ambient",  material.ambient);
    shader.setVec3("material.diffuse",  material.diffuse);
    shader.setVec3("material.specular", material.specular);
    shader.setFloat("material.shininess", material.shininess);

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

void render_static(Shader &shader, Body body, Camera camera, Transform transform, glm::vec3 pos) {
    // activate shader
    shader.use();
    // create transformations
    glm::mat4 model = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
    model = glm::translate(model, pos);
    model = glm::scale(model, glm::vec3(1.0f));
    shader.setMat4("model", model);
    shader.setMat4("view", transform.view);
    shader.setMat4("projection", transform.projection);
    shader.setVec3("viewPos", camera.position);
    // render
    glBindVertexArray(body.VAO);
    glDrawArrays(GL_TRIANGLES, 0, body.vertices.size()/2);
}

void render_dynamic(Shader &shader, Body &body, Transform &transform, glm::vec3 color)
{
    shader.use();
    shader.setVec3("lightColor", color);
    shader.setMat4("model", glm::mat4(1.0f));
    shader.setMat4("view", transform.view);
    shader.setMat4("projection", transform.projection);

    glBindVertexArray(body.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, body.VBO);

    glBufferSubData(GL_ARRAY_BUFFER, 0,
        body.vertices.size() * sizeof(Vertex),
        body.vertices.data());

    glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(body.vertices.size()));
}