#pragma once
#include <glm/glm.hpp>

const float nearView   = 0.1f;
const float farView    = 100.0f;

const float topView    = 0.1f;
const float bottomView = -topView;



void inline get_projection(glm::mat4 &projection, float aspectRatio) {


  //aspectRatio = windowWidth / windowHeight
  float rightView  = topView * aspectRatio;
  float leftView   = -rightView;


  //x-clip = Ax + Bz
  float A = (2 * nearView) / (rightView - leftView);
  float B = (rightView + leftView) / (rightView - leftView);
  
  //y-clip = Cy + Dz
  float C = (2 * nearView) / (topView - bottomView);
  float D = (topView + bottomView) / (topView - bottomView);

  //z-clip = Ez + F
  float E = -(farView + nearView) / (farView - nearView);
  float F = -(2 * farView * nearView) / (farView - nearView);
  

  projection[0][0] = A;
  projection[2][0] = B;

  projection[1][1] = C;
  projection[2][1] = D;

  projection[2][2] = E;
  projection[3][2] = F;

  projection[2][3] = -1.0f;


  // projection[0][0] = 1.0f / aspectRatio;
  // projection[1][1] = 1.0f;
  // projection[2][2] = 1.0f;
  // projection[2][3] = -1.0f;



  
}
