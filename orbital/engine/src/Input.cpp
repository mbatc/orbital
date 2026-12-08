#include "Input.h"
#include "Input/Keyboard.h"
#include "Input/Mouse.h"
#include "platform/KeyCode.h"
#include "Application.h"

using namespace engine;
using namespace engine::inputs;

namespace {
  struct User {
    Map<String, Channel> channels;
    Map<String, InputDevice *> devices;
  };

  Map<uint32_t, User> g_users;
}

namespace engine {
  namespace inputs {
    void update(Timestamp const & dt) {
      for (auto & [userId, user] : g_users) {
        for (auto & [name, pDevice] : user.devices) {
          pDevice->update(dt);
        }

        for (auto & [name, channel] : user.channels) {
          channel.update();
        }
      }
    }

    Channel::Channel(uint32_t userId)
      : m_userId(userId)
    {}

    void Channel::update() {
      float newValue = 0.0f;
      for (InputDescriptor const & desc : m_mappedAnalogs) {
        InputDevice * pDevice = getInputDevice(desc.inputDevice, m_userId);
        if (pDevice == nullptr)
          continue;

        if (desc.inputIndex < pDevice->getAxisCount()) {
          const float val = pDevice->getAxis(desc.inputIndex);
          newValue += val * desc.multiplier;
        }
      }

      for (InputDescriptor const & desc : m_mappedButtons) {
        InputDevice * pDevice = getInputDevice(desc.inputDevice, m_userId);
        if (pDevice == nullptr)
          continue;

        if (desc.inputIndex < pDevice->getButtonCount()) {
          bool state = pDevice->getButton(desc.inputIndex);
          newValue += (state ? 1 : 0) * desc.multiplier;
        }
      }

      for (auto & [name, value, multiplier] : m_mappedChannels) {
        Channel &ch = channel(name, m_userId);

        float val = 0;
        switch (value) {
        case ChannelValue_Value: val = ch.value(); break;
        case ChannelValue_Delta: val = ch.change(); break;
        case ChannelValue_Previous: val = ch.previous(); break;
        case ChannelValue_Pressed: val = ch.pressed() ? 1.0f : 0.0f; break;
        case ChannelValue_Released: val = ch.released() ? 1.0f : 0.0f; break;
        case ChannelValue_Down: val = ch.down() ? 1.0f : 0.0f; break;
        case ChannelValue_Up: val = !ch.down() ? 1.0f : 0.0f; break;
        }
        newValue += val * multiplier;
      }

      m_previous = m_value;
      m_value    = math::clamp(newValue, m_range.x, m_range.y);
    }

    float Channel::value() const {
      return m_value;
    }

    float Channel::previous() const {
      return m_previous;
    }

    float Channel::change() const {
      return m_value - m_previous;
    }

    bool Channel::down(float threshold) const {
      return math::abs(value()) >= threshold;
    }

    bool Channel::pressed(float threshold) const {
      return math::abs(value()) > math::abs(previous()) && math::abs(change()) >= threshold;
    }

    bool Channel::released(float threshold) const {
      return math::abs(value()) < math::abs(previous()) && math::abs(change()) >= threshold;
    }

    Channel & Channel::mapButton(InputDescriptor const & desc) {
      m_mappedButtons.pushBack(desc);
      return *this;
    }

    Channel & Channel::mapAnalog(InputDescriptor const & desc) {
      m_mappedAnalogs.pushBack(desc);
      return *this;
    }

    Channel & Channel::mapChannel(InputChannelDescriptor const & desc) {
      m_mappedChannels.pushBack(desc);
      return *this;
    }

    Channel & Channel::setRange(Vec2 const & range) {
      m_range = range;
      return *this;
    }

    Channel & Channel::setUnclamped() {
      return setRange(unboundRange);
    }

    Vec2 Channel::range() const {
      return m_range;
    }

    Vector<String> getInputDevices(uint32_t userId) {
      return g_users[userId].devices.getKeys();
    }

    bool setInputDevice(StringView const & name, InputDevice * pDevice, uint32_t userId) {
      if (pDevice != nullptr)
        g_users[userId].devices.addOrSet(name, pDevice);
      else
        g_users[userId].devices.erase(name);
      return true;
    }

    InputDevice * getInputDevice(StringView const & name, uint32_t userId) {
      return g_users[userId].devices.getOr(name, nullptr);
    }

    Channel & channel(StringView const & name, uint32_t userId) {
      auto & user = g_users[userId];
      if (!user.channels.contains(name))
        user.channels.add(name, Channel(userId));
      return user.channels[name];
    }

    bool mapAnalogInput(StringView const & name, InputDescriptor const & desc, uint32_t userId) {
      channel(name, userId).mapAnalog(desc);
      return true;
    }

    bool mapButtonInput(StringView const & name, InputDescriptor const & desc, uint32_t userId) {
      channel(name, userId).mapButton(desc);
      return true;
    }

    float value(StringView const & name, uint32_t userId) {
      return hasChannel(name, userId) ? channel(name, userId).value() : 0.0f;
    }

    float previous(StringView const & name, uint32_t userId) {
      return hasChannel(name, userId) ? channel(name, userId).previous() : 0.0f;
    }

    float change(StringView const & name, uint32_t userId) {
      return hasChannel(name, userId) ? channel(name, userId).change() : 0.0f;
    }

    bool down(StringView const & name, float threshold, uint32_t userId) {
      return hasChannel(name, userId) ? channel(name, userId).down(threshold) : 0.0f;
    }

    bool pressed(StringView const & name, float threshold, uint32_t userId) {
      return hasChannel(name, userId) ? channel(name, userId).pressed(threshold) : 0.0f;
    }

    bool released(StringView const & name, float threshold, uint32_t userId) {
      return hasChannel(name, userId) ? channel(name, userId).released(threshold) : 0.0f;
    }

    bool hasChannel(StringView const& name, uint32_t userId) {
      return g_users.contains(userId) && g_users[userId].channels.contains(name);
    }
  } // namespace inputs
} // namespace engine
