#include "Levels/CoreComponents.h"
#include "CharacterControllers.h"
#include "Input.h"
#include "Input/Keyboard.h"
#include "Input/Mouse.h"
#include "platform/KeyCode.h"

using namespace components;

namespace engine {
  CharacterContollerLevelSystem::CharacterContollerLevelSystem() {
    inputs::channel("move.strafe").mapButton(InputDescriptor{"keyboard", KeyCode_A, -1});
    inputs::channel("move.strafe").mapButton(InputDescriptor{"keyboard", KeyCode_D, 1});
    inputs::channel("move.walk")  .mapButton(InputDescriptor{"keyboard", KeyCode_W, -1});
    inputs::channel("move.walk")  .mapButton(InputDescriptor{"keyboard", KeyCode_S, 1});
    inputs::channel("move.sprint").mapButton(InputDescriptor{"keyboard", KeyCode_Shift});
    inputs::channel("move.sneak") .mapButton(InputDescriptor{"keyboard", KeyCode_Control});

    inputs::channel("mouse.x")
      .setUnclamped()
      .mapAnalog(InputDescriptor{ "mouse", MouseAxis_X, -0.01f });

    inputs::channel("mouse.y")
      .setUnclamped()
      .mapAnalog(InputDescriptor{ "mouse", MouseAxis_Y, -0.01f });

    inputs::channel("look.x").mapChannel(InputChannelDescriptor{"mouse.x", ChannelValue_Delta});
    inputs::channel("look.y").mapChannel(InputChannelDescriptor{"mouse.y", ChannelValue_Delta});
  }

  void CharacterContollerLevelSystem::update(engine::Level * pLevel, bfc::Timestamp dt) {
    for (auto& [controller, transform] :
      pLevel->getView<ThirdPersonCharacterController, Transform>()) {
      
      Transform *pCameraTransform = pLevel->tryGet<Transform>(controller.camera);

      // Move character
      const bfc::Vec3d velocity = bfc::Vec3d(
        inputs::value("move.strafe"),
        0,
        inputs::value("move.walk"));

      const double speed = inputs::down("move.sprint") ? 2
                         : inputs::down("move.sneak")  ? 0.5
                         : 1;
      const bfc::Vec3d localVelocity = Transform::applyToDirection(transform.transform(), velocity);

      transform.translate(localVelocity * speed * dt.secs());

      Vec3 ypr = math::quatToYawPitch(transform.orientation());
      ypr.x += inputs::value("look.x");
      // ypr.y += 
      transform.setYpr(ypr);
      if (pCameraTransform != nullptr) {
        Vec3 cameraYpr = math::quatToYawPitch(pCameraTransform->orientation());
        cameraYpr.y += inputs::value("look.y");
        pCameraTransform->setYpr(cameraYpr);
      }

      // Move camera
      // auto &cameraTransform = pLevel->get<components::Transform>(controller.camera);
    }
  }

  void CharacterContollerLevelSystem::activate(Level *) {
  }
}
