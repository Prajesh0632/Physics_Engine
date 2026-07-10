#pragma once 
#include "vertex_struct.hpp"
#include <glm/glm.hpp>

enum class ShapeType {

    Sphere,
    Cuboid,
    Wall,
    Floor

};

struct SpawnShape {

  ShapeType shape;

  Vertex shape_vertex;

  glm::vec3 velocity;

  float radius; // for sphere only

  float length, widht, height; // for cuboid/wall

  bool toSpawn;


};