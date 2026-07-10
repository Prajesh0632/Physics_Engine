#include "cuboid.hpp"

Cuboid::Cuboid(float _x, float _y, float _z, float _l, float _w, float _h, glm::vec3 vel)
{

    center = glm::vec3(_x, _y, _z);
    l = _l;
    w = _w;
    h = _h;
    velocity = vel;
}

void Cuboid::init(std::vector<Vertex> &vertices)
{

    Vertex v1, v2, v3, v4, v5, v6, v7, v8;

    v1 = {center.x - l / 2, center.y + h / 2, center.z - w / 2, 0.8f, 0.8f, 0.2f, 1.0f};
    v2 = {center.x + l / 2, center.y + h / 2, center.z - w / 2, 0.8f, 0.8f, 0.2f, 1.0f};
    v3 = {center.x + l / 2, center.y + h / 2, center.z + w / 2, 0.8f, 0.8f, 0.2f, 1.0f};
    v4 = {center.x - l / 2, center.y + h / 2, center.z + w / 2, 0.8f, 0.8f, 0.2f, 1.0f};
    v5 = {center.x - l / 2, center.y - h / 2, center.z + w / 2, 0.8f, 0.8f, 0.2f, 1.0f};
    v6 = {center.x + l / 2, center.y - h / 2, center.z + w / 2, 0.8f, 0.8f, 0.2f, 1.0f};
    v7 = {center.x + l / 2, center.y - h / 2, center.z - w / 2, 0.8f, 0.8f, 0.2f, 1.0f};
    v8 = {center.x - l / 2, center.y - h / 2, center.z - w / 2, 0.8f, 0.8f, 0.2f, 1.0f};



    /*Faces are represented by
    F1 = (v1, v2, v3, v4),  F2 = (v4, v3, v6, v5)
    F3 = (v1, v2, v7, v8),  F4 = (v5, v6, v7, v8)
    F5 = (v1, v2, v5, v8),  F6 = (v2, v3, v6, v7)

    And each faces requires two triangles
    F1 = (T1, T2),  F2 = (T3, T4),  F3 = (T5, T6)
    F4 = (T7, T8),  F5 = (T9, T10), F6 = (T11, T12)


    Each triangle is represented by 3 vertices
    T1  = (v1, v2, v3), T2  = (v1, v4, v3)
    T3  = (v4, v3, v6), T4  = (v4, v5, v6)
    T5  = (v1, v2, v7), T6  = (v1, v8, v7)
    T7  = (v5, v6, v7), T8  = (v5, v8, v7)
    T9  = (v1, v4, v5), T10 = (v1, v8, v5)
    T11 = (v2, v3, v6), T12 = (v2, v7, v6)


    */

    vertices.insert(vertices.end(), {v1, v2, v3});
    vertices.insert(vertices.end(), {v1, v4, v3});
    vertices.insert(vertices.end(), {v4, v3, v6});
    vertices.insert(vertices.end(), {v4, v5, v6});
    vertices.insert(vertices.end(), {v1, v2, v7});
    vertices.insert(vertices.end(), {v1, v8, v7});
    vertices.insert(vertices.end(), {v5, v6, v7});
    vertices.insert(vertices.end(), {v5, v8, v7});
    vertices.insert(vertices.end(), {v1, v4, v5});
    vertices.insert(vertices.end(), {v1, v8, v5});
    vertices.insert(vertices.end(), {v2, v3, v6});
    vertices.insert(vertices.end(), {v2, v7, v6});



}



void Cuboid::applyPhysics(float dt) {

}

void Cuboid::updatePos() {

        modelMatrix[3][0] = translate.x;
        modelMatrix[3][1] = translate.y;
        modelMatrix[3][2] = translate.z;    

}