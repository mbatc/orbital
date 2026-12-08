#pragma once

#include "core/String.h"
#include "core/Map.h"
#include "math/MathTypes.h"
#include "input/InputDevice.h"
#include "Subsystem.h"

namespace engine {
  using namespace bfc;

  enum ChannelValue {
    ChannelValue_Value,
    ChannelValue_Delta,
    ChannelValue_Previous,
    ChannelValue_Pressed,
    ChannelValue_Released,
    ChannelValue_Down,
    ChannelValue_Up
  };

  struct InputDescriptor {
    String  inputDevice;
    int64_t inputIndex = 0;
    float   multiplier = 1.0f;
  };

  struct InputChannelDescriptor {
    String       name;
    ChannelValue value      = ChannelValue_Value;
    float        multiplier = 1.0f;
  };

  constexpr Vec2 unboundRange = {-std::numeric_limits<float>::max(), std::numeric_limits<float>::max()};

  namespace inputs {
    class Channel {
    public:
      Channel(uint32_t userId);

      void update();

      float value() const;
      float previous() const;
      float change() const;

      bool down(float threshold = 1.0f) const;
      bool pressed(float threshold = 1.0f) const;
      bool released(float threshold = 1.0f) const;

      Channel & mapButton(InputDescriptor const & desc);
      Channel & mapAnalog(InputDescriptor const & desc);
      Channel & mapChannel(InputChannelDescriptor const & desc);
      Channel & setRange(Vec2 const & range = {-1, 1});
      Channel & setUnclamped();
      Vec2 range() const;

    private:
      Vector<InputDescriptor> m_mappedButtons;
      Vector<InputDescriptor> m_mappedAnalogs;
      Vector<InputChannelDescriptor> m_mappedChannels;

      uint32_t m_userId   = 0;
      float    m_value    = 0;
      float    m_previous = 0;
      Vec2     m_range    = {-1, 1};
    };

    void update(Timestamp const & dt);

    /// Get the names of all available input devices.
    Vector<String> getInputDevices(uint32_t userId);

    /// Map an input device instance to an input name.
    bool setInputDevice(StringView const & name, InputDevice * pDevice, uint32_t userId);

    /// Get the input device instance by name.
    InputDevice * getInputDevice(StringView const & name, uint32_t userId = 0);

    Channel & channel(StringView const & name, uint32_t userId = 0);

    bool mapAnalogInput(StringView const & name, InputDescriptor const & desc, uint32_t userId = 0);
    bool mapButtonInput(StringView const & name, InputDescriptor const & desc, uint32_t userId = 0);

    float value(StringView const & name, uint32_t userId = 0);
    float previous(StringView const & name, uint32_t userId = 0);
    float change(StringView const & name, uint32_t userId = 0);

    bool down(StringView const & name, float threshold = 1.0f, uint32_t userId = 0);
    bool pressed(StringView const & name, float threshold = 1.0f, uint32_t userId = 0);
    bool released(StringView const & name, float threshold = 1.0f, uint32_t userId = 0);

    bool hasChannel(StringView const & name, uint32_t userId = 0);
  }
}
