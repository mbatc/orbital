#include "Editor/LevelEditor.h"
#include "Levels/CoreComponents.h"

namespace engine {
  class EntityIDEditor : public LevelEditor::PropertyEditor<engine::EntityID> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID,
                      engine::EntityID * pID) override;
  };

  class NameEditor : public LevelEditor::PropertyEditor<components::Name> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::Name * pComponent) override;
  };

  class TransformEditor : public LevelEditor::PropertyEditor<components::Transform> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::Transform * pTransform) override;
  };

  class CameraEditor : public LevelEditor::PropertyEditor<components::Camera> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::Camera * pCamera) override;
  };

  class LightEditor : public LevelEditor::PropertyEditor<components::Light> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::Light * pCamera) override;
  };

  class SkyboxEditor : public LevelEditor::PropertyEditor<components::Skybox> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::Skybox * pCamera) override;
  };

  class StaticMeshEditor : public LevelEditor::PropertyEditor<components::StaticMesh> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::StaticMesh * pCamera) override;
  };

  class PostProcessVolumeEditor : public LevelEditor::PropertyEditor<components::PostProcessVolume> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::PostProcessVolume * pCamera) override;
  };

  class PostProcess_TonemapEditor : public LevelEditor::PropertyEditor<components::PostProcess_Tonemap> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::PostProcess_Tonemap * pCamera) override;
  };

  class PostProcess_BloomEditor : public LevelEditor::PropertyEditor<components::PostProcess_Bloom> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::PostProcess_Bloom * pCamera) override;
  };

  class PostProcess_SSAOEditor : public LevelEditor::PropertyEditor<components::PostProcess_SSAO> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::PostProcess_SSAO * pCamera) override;
  };

  class PostProcess_SSREditor : public LevelEditor::PropertyEditor<components::PostProcess_SSR> {
  public:
    virtual void draw(LevelEditor * pEditor, bfc::Ref<Level> const & pLevel, EntityID entityID, components::PostProcess_SSR * pCamera) override;
  };
}
