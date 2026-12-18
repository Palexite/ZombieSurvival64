#include "script/userScript.h"
#include "scene/sceneManager.h"
#include "math.h"
#include <cmath>

namespace Math_Extended {
  fm_quat_t LookAt(fm_vec3_t pos1, fm_vec3_t pos2) {
      float pitch = atan2f(pos2.x - pos1.x, pos2.z - pos1.z);
      fm_quat_t out;
      fm_quat_from_euler_zyx(&out,0, pitch - 3.15, 0);
      return out;
   }

   fm_vec3_t DirectionBetweenVectors(fm_vec3_t pos1, fm_vec3_t pos2) {
      fm_vec3_t toTarget;
      fm_vec3_sub(&toTarget, &pos1, &pos2);

      fm_vec3_t norm;
      fm_vec3_norm(&norm, &toTarget);

      return norm;
   }

   float computeYawStepTowardDirection(fm_vec3_t desiredNormal, fm_vec3_t currentNormal, float step, float deltaTime) {

      const float targetYaw = std::atan2(desiredNormal.x, desiredNormal.z);
      const float currentYaw = std::atan2(currentNormal.x, currentNormal.z);

      const float diff = std::remainder(targetYaw - currentYaw, 2.0f * M_PI);

      const float maxStep = step * deltaTime;
      float yawStep = diff;
      if(yawStep > maxStep) {
         yawStep = maxStep;
      } else if (yawStep < -maxStep) {
         yawStep = -maxStep;
      }
      
      return yawStep;
   }
}