#pragma once

#include <glm/glm.hpp>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <shader/shader_m.h>
#include <map>

// For saving loaded ascii symbols
struct Character {
    unsigned int TextureID;
    glm::ivec2 Size;
    glm::ivec2 Bearing;
    FT_Pos Advance;
};

void configure_font_shader(Shader &shader, unsigned int &VBO, unsigned int &VAO);
void load_characters(std::map <char, Character> &Characters);
void render_text(Shader &s, std::string text, float x, float y, float scale,glm::vec3 color, std::map <char, Character> Characters, unsigned int VAO, unsigned int VBO);