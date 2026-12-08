#pragma once

#include "../math/MathTypes.h"
#include "InputDevice.h"

namespace bfc {
  class Events;
  class EventListener;

  enum MouseButton;

  enum MouseAxis {
    MouseAxis_X,
    MouseAxis_Y,
    MouseAxis_Scroll,
    MouseAxis_ScrollX,
    MouseAxis_Count,
  };

  enum CursorIcon {
    CursorIcon_None  = -1,
    CursorIcon_Arrow = 0,
    CursorIcon_TextInput,
    CursorIcon_ResizeAll,
    CursorIcon_ResizeNS,
    CursorIcon_ResizeEW,
    CursorIcon_ResizeNESW,
    CursorIcon_ResizeNWSE,
    CursorIcon_Hand,
    CursorIcon_NotAllowed,
    CursorIcon_Count,
  };

  class BFC_API Mouse : public InputDevice {
  public:
    Mouse();
    Mouse(Events * pEvents);

    void attachTo(Events * pEvents) override;

    Vec2 getPosition() const;
    Vec2 getLastPosition() const;
    Vec2 getPositionChange() const;

    float getScroll() const;
    float getLastScroll() const;
    float getScrollChange() const;

    float getScrollX() const;
    float getLastScrollX() const;
    float getScrollChangeX() const;

    bool isDown(MouseButton button) const;
    bool isReleased(MouseButton button) const;
    bool isPressed(MouseButton button) const;

    Timestamp getTimeDown(MouseButton button) const;
    Timestamp getTimeUp(MouseButton button) const;

  private:
    std::shared_ptr<EventListener> m_pListener;
  };

  /// Get the position of the cursor on the desktop.
  BFC_API bfc::Vec2i getCursorPosition();

  /// Set the position of the cursor on the deskop.
  BFC_API void setCursorPosition(bfc::Vec2i position);

  /// Set the active cursor icon.
  BFC_API void setCursorIcon(CursorIcon icon);

  /// Get the active cursor icon.
  BFC_API CursorIcon getCursorIcon();

  /// Set cursor visibility.
  BFC_API void setCursorVisible(bool visible);
} // namespace bfc
