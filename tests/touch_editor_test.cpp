#include "ui/touch_pad.h"
#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
using rex::ui::TouchEvent;
using Action = TouchEvent::Action;
using pinyon_shift::ui::TouchPad;
int main(int argc, char** argv) {
  assert(argc==2);
  rex::ui::Window window;
  TouchPad pad;
  pad.SetLayoutPath(argv[1]);
  auto ev=[&](Action a, unsigned id, float x, float y){TouchEvent e{&window,a,id,x,y};pad.OnTouchEvent(e);};
  auto shapeIn=[](const TouchPad& p,const std::string& label) {
    for (const auto& shape : p.Shapes(2000,1000)) if (shape.label==label) return shape;
    throw std::runtime_error("missing shape: "+label);
  };
  auto shape=[&](const std::string& l){return shapeIn(pad,l);};
  auto tap=[&](const std::string& l){auto q=shape(l);ev(Action::kDown,40,q.x,q.y);ev(Action::kUp,40,q.x,q.y);};
  const auto rt=shape("RT");
  ev(Action::kDown,1,490,715);ev(Action::kMove,1,530,715);
  ev(Action::kDown,2,1140,640);ev(Action::kMove,2,1140,568);
  ev(Action::kDown,3,rt.x,rt.y);
  ev(Action::kDown,4,1200,380);ev(Action::kMove,4,1270,380);
  auto state=pad.State();
  assert(state.thumb_lx>0 && state.thumb_ry>0 && state.thumb_rx==0 && state.right_trigger==255);
  ev(Action::kCancel,2,1140,568);assert(!pad.State().thumb_ry && pad.State().right_trigger==255);
  tap("EDIT");state=pad.State();assert(!state.right_trigger && !state.thumb_lx);
  auto a=shape("A");
  ev(Action::kDown,5,a.x,a.y);ev(Action::kMove,5,a.x-120,a.y-70);ev(Action::kUp,5,a.x-120,a.y-70);
  tap("+"); auto moved=shape("A");
  assert(std::abs(moved.x-(a.x-120))<1 && moved.radius>a.radius && moved.pressed);
  tap("-");assert(std::abs(shape("A").radius-a.radius)<.1f);
  tap("+");tap("SAVE");assert(!pad.State().buttons);
  TouchPad restarted;restarted.SetLayoutPath(argv[1]);
  TouchEvent frame{&window,Action::kCancel,0,0,0}; restarted.OnTouchEvent(frame);
  assert(std::abs(shapeIn(restarted,"A").x-moved.x)<1 && std::abs(shapeIn(restarted,"A").radius-moved.radius)<.1f);
  tap("EDIT");tap("RESET");tap("SAVE");
  restarted.SetLayoutPath(argv[1]);assert(std::abs(shapeIn(restarted,"A").x-a.x)<1);
  {std::ofstream out(argv[1]);out<<"PSTOUCH1\n1 nan 0 0\n";}
  restarted.SetLayoutPath(argv[1]);assert(std::abs(shapeIn(restarted,"A").radius-a.radius)<.1f);
  auto r3=shape("R3");ev(Action::kDown,7,r3.x,r3.y);
  assert(pad.State().buttons & rex::input::X_INPUT_GAMEPAD_RIGHT_THUMB);
  auto d=shape("^");ev(Action::kDown,8,d.x,d.y);
  assert(pad.State().buttons & rex::input::X_INPUT_GAMEPAD_DPAD_UP);
  pad.SetSuspended(true);assert(!pad.State().buttons);
  pad.SetSuspended(false);
  pad.SetLayoutPath(std::filesystem::path(argv[1]) / "cannot-write");
  tap("EDIT");tap("SAVE");assert(shape("RETRY").radius>0 && !pad.State().buttons);
  std::cout<<"PASS: two sticks + throttle; repeated touch, cancel, edit isolation, drag, resize, save/load/reset, malformed layout, R3 and D-pad\n";
}
