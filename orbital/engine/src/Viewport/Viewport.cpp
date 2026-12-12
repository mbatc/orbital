#include "Viewport.h"
#include "Input.h"
#include "Rendering/DeferredRenderer.h"
#include "Rendering/RenderScene.h"

using namespace bfc;

namespace engine {
  Viewport::Viewport(bfc::Ref<Renderer> const & pRenderer, bfc::StringView const & viewportName)
    : m_events(String::format("Viewport.%.*s", viewportName.length(), viewportName.begin()))
    , m_renderScene(pRenderer->getGraphicsDevice(), nullptr)
    , m_pRenderer(pRenderer)
    , m_pGraphics(pRenderer->getGraphicsDevice())
    , m_size({0, 0})
  {}

  Viewport::Viewport(bfc::graphics::CommandList * pCmdList, StringView const & viewportName)
    : Viewport(NewRef<DeferredRenderer>(pCmdList), viewportName) {}

  void Viewport::render(bfc::graphics::CommandList * pCmdList, bfc::graphics::RenderTargetRef renderTarget) {
    if (m_renderScene.getLevel() == nullptr || getSize().x == 0 || getSize().y == 0)
      return;

    m_renderScene.setViews(collectViews(renderTarget));
    m_renderScene.collect();

    pCmdList->bindRenderTarget(renderTarget);
    pCmdList->clear({0, 0, 0, 255});
    getRenderer()->render(pCmdList, m_renderScene.views());
  }

  void Viewport::setSize(bfc::graphics::CommandList * pCmdList, bfc::Vec2i const & size) {
    if (m_size == size) {
      return;
    }

    m_pRenderer->onResize(pCmdList, size);
    m_size = size;
  }

  void Viewport::setLevel(bfc::Ref<Level> const & pLevel) {
    m_renderScene = RenderScene(m_pGraphics, pLevel);
  }

  Level * Viewport::getLevel() const {
    return m_renderScene.getLevel();
  }

  bfc::Vec2i Viewport::getSize() const {
    return m_size;
  }

  bfc::Events const * Viewport::getEvents() const {
    return &m_events;
  }

  bfc::Events * Viewport::getEvents() {
    return &m_events;
  }

  Renderer * Viewport::getRenderer() const {
    return m_pRenderer.get();
  }

  GraphicsDevice * Viewport::getGraphics() const {
    return m_pGraphics;
  }

  uint32_t Viewport::getUserId() const {
    return m_assignedUserId;
  }

  void Viewport::setUserId(uint32_t id) {
    m_assignedUserId = id;
  }

  void Viewport::activate() {
    for (auto [name, pDevice] : getInputDevices()) {
      inputs::setInputDevice(name, pDevice, getUserId());
    }
  }

  void Viewport::deactivate() {
    for (auto [name, pDevice] : getInputDevices()) {
      inputs::setInputDevice(name, nullptr, getUserId());
    }
  }
} // namespace engine
