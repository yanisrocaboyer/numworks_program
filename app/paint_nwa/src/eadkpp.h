#ifndef PAINT_EADKPP_H
#define PAINT_EADKPP_H
extern "C" {
#include <eadk.h>
}
namespace EADK {
class Color {
public:
 constexpr Color(uint32_t rgb):m_value(((rgb&0xF80000)>>8)|((rgb&0x00FC00)>>5)|((rgb&0x0000F8)>>3)){}
 constexpr operator eadk_color_t() const{return (eadk_color_t)m_value;}
private:uint16_t m_value;
};
class Point {
public:
 constexpr Point(int x,int y):m_x(x),m_y(y){}
 constexpr operator eadk_point_t()const{return *reinterpret_cast<const eadk_point_t*>(this);}
private:uint16_t m_x,m_y;
};
class Rect {
public:
 constexpr Rect(int x,int y,int w,int h):m_x(x),m_y(y),m_w(w),m_h(h){}
 constexpr operator eadk_rect_t()const{return *reinterpret_cast<const eadk_rect_t*>(this);}
private:uint16_t m_x,m_y,m_w,m_h;
};
namespace Display {
static inline void pushRectUniform(Rect r,Color c){eadk_display_push_rect_uniform(r,c);}
static inline void drawString(const char*s,Point p,bool large,Color fg,Color bg){eadk_display_draw_string(s,p,large,fg,bg);}
}
namespace Keyboard {
enum class Key:uint8_t {Left=0,Up=1,Down=2,Right=3,OK=4,Back=5,Home=6,Shift=12,Toolbox=16,Backspace=17,Four=36,Six=38};
class State {public:constexpr State(uint64_t v=0):m(v){} bool keyDown(Key k)const{return eadk_keyboard_key_down(*this,(eadk_key_t)k);} constexpr operator eadk_keyboard_state_t()const{return *reinterpret_cast<const eadk_keyboard_state_t*>(this);}private:uint64_t m;};
static inline State scan(){return State(eadk_keyboard_scan());}
}
namespace Timing {static inline void msleep(uint32_t ms){eadk_timing_msleep(ms);}}
}
#endif
