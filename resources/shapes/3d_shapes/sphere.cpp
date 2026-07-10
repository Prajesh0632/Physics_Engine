#include "sphere.hpp"
#include "../../../utils/shape_spawn.hpp"


    Sphere::Sphere(float centre_x, float centre_y, float centre_z, float radius, glm::vec3 vel)
    {

        centre = glm::vec4(centre_x, centre_y, centre_z, 0.0f);
        r = radius;
        velocity = vel;

    }

    void Sphere::init(std::vector<Vertex> &vertices)
    {

        float x1, y1, z1, x2, y2, z2, theta, phi1, phi2;

        Vertex v1, v2;
        for (int i = 0; i < lat_segments; i++)
        {

            phi1 = (M_PI * i) / lat_segments;
            phi2 = (M_PI * (i + 1)) / lat_segments;

            for (int j = 0; j < lon_segments; j++)
            {

                theta = (2 * M_PI * j) / lon_segments;

                x1 = centre.x + r * sin(phi1) * cos(theta);
                y1 = centre.y + r * cos(phi1);
                z1 = centre.z + r * sin(phi1) * sin(theta);

                x2 = centre.x + r * sin(phi2) * cos(theta);
                y2 = centre.y + r * cos(phi2);
                z2 = centre.z + r * sin(phi2) * sin(theta);

                v1 = {x1, y1, z1, 1.0f, 0.5f, 0.5f, 1.0f};
                v2 = {x2, y2, z2, 1.0f, 0.5f, 0.5f, 1.0f};

                vertices.push_back(v1);
                vertices.push_back(v2);
            }
        }



    }

    void Sphere::applyPhysics(float dt)
    {

    }

    void Sphere::updatePos()
    {

        modelMatrix[3][0] = translate.x;
        modelMatrix[3][1] = translate.y;
        modelMatrix[3][2] = translate.z;
    }
