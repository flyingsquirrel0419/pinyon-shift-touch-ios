#pragma once
#include <cstdint>
#include <string>
#include <vector>
using X_STATUS = uint32_t;
inline constexpr uint32_t X_STATUS_SUCCESS=0, X_ERROR_SUCCESS=0, X_ERROR_EMPTY=1,
                          X_ERROR_DEVICE_NOT_CONNECTED=2;
namespace rex {
using ::X_STATUS;
using X_RESULT=uint32_t;
namespace ui {
struct Insets {int left=50, top=0, right=50, bottom=10;};
struct Window {
  Insets GetSafeAreaInsets() const {return {};}
  int GetActualPhysicalWidth() const {return 2000;}
  int GetActualPhysicalHeight() const {return 1000;}
};
struct TouchEvent {
  enum class Action {kDown,kMove,kUp,kCancel};
  const Window* w; Action a; uint32_t id; float px,py;
  const Window* target() const{return w;}
  Action action() const{return a;}
  uint32_t pointer_id() const{return id;}
  float x() const{return px;}
  float y() const{return py;}
};
struct WindowInputListener {virtual ~WindowInputListener()=default; virtual void OnTouchEvent(TouchEvent&)=0;};
}
namespace input {
using DeviceId=uint32_t;
struct DeviceInfo {DeviceId id; std::string name; bool synthetic;};
struct X_INPUT_GAMEPAD {uint16_t buttons; uint8_t left_trigger,right_trigger; int16_t thumb_lx,thumb_ly,thumb_rx,thumb_ry;};
struct X_INPUT_STATE {uint32_t packet_number; X_INPUT_GAMEPAD gamepad;};
struct X_INPUT_CAPABILITIES {uint8_t type,sub_type; X_INPUT_GAMEPAD gamepad;};
struct X_INPUT_VIBRATION {};
struct X_INPUT_KEYSTROKE {};
enum : uint16_t {
 X_INPUT_GAMEPAD_DPAD_UP=1,X_INPUT_GAMEPAD_DPAD_DOWN=2,X_INPUT_GAMEPAD_DPAD_LEFT=4,X_INPUT_GAMEPAD_DPAD_RIGHT=8,
 X_INPUT_GAMEPAD_START=16,X_INPUT_GAMEPAD_BACK=32,X_INPUT_GAMEPAD_LEFT_THUMB=64,X_INPUT_GAMEPAD_RIGHT_THUMB=128,
 X_INPUT_GAMEPAD_LEFT_SHOULDER=256,X_INPUT_GAMEPAD_RIGHT_SHOULDER=512,
 X_INPUT_GAMEPAD_A=4096,X_INPUT_GAMEPAD_B=8192,X_INPUT_GAMEPAD_X=16384,X_INPUT_GAMEPAD_Y=32768
};
struct InputDriver {
 InputDriver(void*,int){}
 virtual ~InputDriver()=default;
 virtual X_STATUS Setup()=0;
 virtual void EnumerateDevices(std::vector<DeviceInfo>&)=0;
 virtual X_RESULT GetDeviceState(DeviceId,X_INPUT_STATE*)=0;
 virtual X_RESULT GetDeviceCapabilities(DeviceId,uint32_t,X_INPUT_CAPABILITIES*)=0;
 virtual X_RESULT SetDeviceVibration(DeviceId,X_INPUT_VIBRATION*)=0;
 virtual X_RESULT GetDeviceKeystroke(DeviceId,uint32_t,X_INPUT_KEYSTROKE*)=0;
};
}
}
#define REXLOG_INFO(...) ((void)0)
