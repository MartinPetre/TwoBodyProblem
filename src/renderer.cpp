#include "project/renderer.h"

void configure_shader(Shader &shader, Shader &light_shader, unsigned int &VBO, unsigned int &VAO,  unsigned int &light_VAO, std::vector<Vertex> vertices)
{
    // configure global opengl state
    glEnable(GL_DEPTH_TEST);    
    
    // build and configure shader program
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
    // position attribute
    glVertexAttribPointer(0, 3, GL_DOUBLE, GL_FALSE, 2*sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    // normal attribute
    glVertexAttribPointer(1, 3, GL_DOUBLE, GL_FALSE, 2*sizeof(Vertex), (void*)sizeof(Vertex));
    glEnableVertexAttribArray(1);

    // build and configure shader program
    glGenVertexArrays(1, &light_VAO);
    glBindVertexArray(light_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // position attribute
    glVertexAttribPointer(0, 3, GL_DOUBLE, GL_FALSE, 2*sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    // set colors and position of light source
    shader.use();
    shader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
    shader.setVec3("material.ambient",	0.3, 0.0, 0.0);
    shader.setVec3("material.diffuse", 0.5, 0.4, 0.4);
    shader.setVec3("material.specular", 0.7, 0.04, 0.04);
    shader.setFloat("material.shininess", 0.01*128);
    shader.setVec3("light.ambient", 1.0f, 1.0f, 1.0f);
    shader.setVec3("light.diffuse", 0.5f, 0.5f, 0.5f); // darkened
    shader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);

    light_shader.use();
    glm::vec3 light_color = glm::vec3(1.0f, 1.0f, 1.0f);
    light_shader.setVec3("lightColor", light_color);
}

void render_body(unsigned int &VAO)
{   
}