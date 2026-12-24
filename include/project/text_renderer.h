#pragma once

#include <ft2build.h>
#include FT_FREETYPE_H
#include <map>
#include <iomanip>
#include <sstream>

#include "project/init.h"
#include "project/configuration.h"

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
void render_attitude_info(Shader shader, Attitude &rpy, std::map <char, Character> Characters, unsigned int VBO, unsigned int VAO);