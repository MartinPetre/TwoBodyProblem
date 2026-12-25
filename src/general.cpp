#include "project/general.h"
#include "project/init.h"
#include <algorithm>

Vertex cartesian_to_vertex(Cartesian coords) {
    Vertex vertex;
    vertex.x = coords_to_scr_factor*coords.x;
    vertex.y = 0;
    vertex.z = coords_to_scr_factor*coords.y;
    return vertex;
}

glm::vec3 cartesian_to_glmvec3(Cartesian coords) {
    glm::vec3 vector;
    vector.x = coords_to_scr_factor*coords.x;
    vector.y = 0;
    vector.z = coords_to_scr_factor*coords.y;
    return vector;
}

Cartesian polar_to_cartesian(Polar* p)
{
    Cartesian c;
    c.x = p->radius*cos(p->angle);
    c.y = p->radius*sin(p->angle);

    return c;
}

double calculate_polar_angle(double p, double r, double ecc)
{
    if (ecc == 0)
        return 0;
    else
        return acos(std::clamp((p/r - 1.0)/ecc, -1.0, 1.0)); //clamp due to floating point error causing cos(-1.00...001) = nan
}