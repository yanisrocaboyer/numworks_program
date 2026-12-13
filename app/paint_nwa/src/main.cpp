#include "eadkpp.h"
#include <stdio.h>
#include <stdint.h>

using namespace EADK;
extern const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Paint";
extern const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

static const int SW=320,SH=240,BAR=18,CH=SH-BAR,MAX=500;
struct Dot { int16_t x,y,w,h; uint32_t color; };
static Dot dots[MAX];
static int count=0, size=20, cx=160, cy=100, mode=0, lx=-1,ly=-1;
static uint32_t background=0xFFFFFF, color=0x000000;
static const char *modes[]={"DRAW","ERASE","LINE","FILL","PICK"};
static const uint32_t modeColor[]={0x0096FF,0xDC5050,0x50C850,0xFFA500,0xB400FF};
static const uint32_t palettes[3][36]={
{0xFFFFFF,0x000000,0x808080,0xC0C0C0,0xFF0000,0x800000,0xFF8080,0x804040,0xFFFF00,0x808000,0xFFFF80,0x808040,0x00FF00,0x008000,0x80FF80,0x408040,0x00FFFF,0x008080,0x80FFFF,0x408080,0x0000FF,0x000080,0x8080FF,0x404080,0xFF00FF,0x800080,0xFF80FF,0x804080,0xFF8000,0x804000,0xFFC080,0x806040,0xFFD700,0xDAA520,0xF0E68C,0x8B4513},
{0xFFF0F5,0xE6E6FA,0xB0E0E6,0x87CEFA,0xADD8E6,0xB0C4DE,0x7FFFD4,0x98FB98,0x3CB371,0x5F9EA0,0xF4A460,0xDEB887,0xD2B48C,0xBC8F8F,0xFFE4E1,0xFAEBD7,0xFFEFD5,0xFFE4B5,0xFFDEAD,0xF5DEB3,0xFFFACD,0xFAFAD2,0xFFF5EE,0xDCDCDC,0xD3D3D3,0xA9A9A9,0x708090,0x778899,0x2F4F4F,0x696969,0x008B8B,0x006400,0x556B2F,0xBDB76B,0xFFFFFF,0x000000},
{0xFFC0CB,0xFF69B4,0xFF1493,0xC71585,0xDB7093,0xFFA07A,0xFA8072,0xE9967A,0xFF4500,0xFF8C00,0xFFD700,0xDA70D6,0xDDA0DD,0xEE82EE,0xD8BFD8,0xBA55D3,0x9370DB,0x7B68EE,0x6A5ACD,0x483D8B,0x4169E1,0x1E90FF,0x6495ED,0x4682B4,0xB0E0E6,0x00BFFF,0x87CEEB,0x00CED1,0x48D1CC,0x20B2AA,0x3CB371,0x2E8B57,0x98FB98,0x8FBC8F,0x66CDAA,0xFFFFFF}};
static Color rgb(uint32_t c){return Color(c);}
static void box(int x,int y,int w,int h,uint32_t c){if(w<=0||h<=0)return;if(x<0){w+=x;x=0;}if(y<0){h+=y;y=0;}if(x+w>SW)w=SW-x;if(y+h>SH)h=SH-y;if(w>0&&h>0)Display::pushRectUniform(Rect(x,y,w,h),rgb(c));}
static void text(const char*s,int x,int y,uint32_t fg=0xFFFFFF,uint32_t bg=0x282828){Display::drawString(s,Point(x,y),false,rgb(fg),rgb(bg));}
static void pause(){Timing::msleep(150);}
static int find(int x,int y){for(int i=count-1;i>=0;i--)if(dots[i].x==x&&dots[i].y==y&&dots[i].w==size&&dots[i].h==size)return i;return -1;}
static void add(int x,int y){if(count<MAX&&find(x,y)<0)dots[count++]={(int16_t)x,(int16_t)y,(int16_t)size,(int16_t)size,color};}
static void erase(){int i=find(cx,cy);if(i>=0){for(int j=i;j<count-1;j++)dots[j]=dots[j+1];count--;}}
static void canvas(){box(0,0,SW,CH,background);for(int i=0;i<count;i++)box(dots[i].x,dots[i].y,dots[i].w,dots[i].h,dots[i].color);}
static void draw(){
 canvas();box(cx,cy,size,1,modeColor[mode]);box(cx,cy,1,size,modeColor[mode]);box(cx,cy+size,size,1,modeColor[mode]);box(cx+size,cy,1,size,modeColor[mode]);
 if(lx>=0){box(lx,ly+size/2,size,1,0xFFDC00);box(lx+size/2,ly,1,size,0xFFDC00);}
 box(0,CH,SW,BAR,0x282828);box(3,CH+3,12,12,color);char b[20];snprintf(b,sizeof(b),"S:%d",size);text(b,19,CH+4,0xDDDDDD);text(modes[mode],88,CH+4,modeColor[mode]);snprintf(b,sizeof(b),"%d/%d",count,MAX);text(b,195,CH+4,count>449?0xFF5050:0xA0A0A0);
}
static bool confirm(const char*q){box(0,CH-22,SW,22,0x3C3C3C);text(q,5,CH-18);text("LEFT YES",175,CH-18,0x50DC50,0x3C3C3C);text("RIGHT NO",250,CH-18,0xDC5050,0x3C3C3C);for(;;){auto k=Keyboard::scan();if(k.keyDown(Keyboard::Key::Left)){pause();return true;}if(k.keyDown(Keyboard::Key::Right)){pause();return false;}Timing::msleep(25);}}
static void notice(const char*q){box(0,CH-22,SW,22,0x3C3C3C);text(q,5,CH-18);while(!Keyboard::scan().keyDown(Keyboard::Key::OK))Timing::msleep(25);pause();}
static int menu(const char*title,const char*const*items,int n,int selected=0){for(;;){box(0,0,SW,SH,0x202020);box(0,0,SW,28,0x323232);text(title,10,8,0xFFDC00,0x323232);for(int i=0;i<n;i++){int y=42+i*30;uint32_t c=i==selected?0x0078DC:0x323232;box(10,y-4,300,25,c);text(items[i],18,y,0xFFFFFF,c);}auto k=Keyboard::scan();if(k.keyDown(Keyboard::Key::Up)){selected=(selected+n-1)%n;pause();}if(k.keyDown(Keyboard::Key::Down)){selected=(selected+1)%n;pause();}if(k.keyDown(Keyboard::Key::OK)){pause();return selected;}if(k.keyDown(Keyboard::Key::Back)||k.keyDown(Keyboard::Key::Backspace)){pause();return -1;}Timing::msleep(25);}}
static void line(){if(lx<0){lx=cx;ly=cy;add(cx,cy);return;}int dx=(cx-lx)/size,dy=(cy-ly)/size,n=dx<0?-dx:dx;if((dy<0?-dy:dy)>n)n=dy<0?-dy:dy;if(n>0)for(int i=0;i<=n;i++){int x=lx+(dx*i/n)*size,y=ly+(dy*i/n)*size;if(x>=0&&x+size<=SW&&y>=0&&y+size<CH)add(x,y);}lx=ly=-1;}
static void fill(){
 static bool seen[4480];static int qx[4480],qy[4480];for(int i=0;i<4480;i++)seen[i]=false;
 int cols=(SW+size-1)/size,rows=(CH+size-1)/size,sx=cx/size,sy=cy/size;
 uint32_t target=background;int p=find(cx,cy);if(p>=0)target=dots[p].color;if(target==color)return;
 int head=0,tail=0;qx[tail]=sx;qy[tail++]=sy;seen[sy*cols+sx]=true;
 while(head<tail){int gx=qx[head],gy=qy[head++],x=gx*size,y=gy*size,p=find(x,y);uint32_t c=p<0?background:dots[p].color;if(c!=target)continue;if(p<0)add(x,y);else dots[p].color=color;
 int nx[4]={gx+1,gx-1,gx,gx},ny[4]={gy,gy,gy+1,gy-1};for(int d=0;d<4;d++)if(nx[d]>=0&&nx[d]<cols&&ny[d]>=0&&ny[d]<rows){int z=ny[d]*cols+nx[d];if(!seen[z]&&tail<4480){seen[z]=true;qx[tail]=nx[d];qy[tail++]=ny[d];}}}
}
static void sizeMenu(){int v=size;for(;;){box(0,0,SW,SH,0x202020);text("BRUSH SIZE",105,14,0xFFDC00,0x202020);char b[16];snprintf(b,sizeof(b),"%d px",v);text(b,135,90);box(60,80,40,35,0x444444);text("-",76,91);box(220,80,40,35,0x444444);text("+",235,91);box((SW-v)/2,140,v,v,color);text("LEFT/RIGHT  OK  BACK",58,205,0xAAAAAA,0x202020);auto k=Keyboard::scan();if(k.keyDown(Keyboard::Key::Left)){if(v>4)v--;pause();}if(k.keyDown(Keyboard::Key::Right)){if(v<40)v++;pause();}if(k.keyDown(Keyboard::Key::OK)){size=v;cx=cx/size*size;cy=cy/size*size;pause();return;}if(k.keyDown(Keyboard::Key::Back)){pause();return;}Timing::msleep(25);}}
static void colorMenu(bool isBg){int pal=0,idx=isBg?0:1;for(;;){box(0,0,SW,SH,0x323232);text(isBg?"BACKGROUND":"DRAW COLOR",85,8,0xFFDC00,0x323232);char b[20];snprintf(b,sizeof(b),"PALETTE %d/3",pal+1);text(b,112,30,0xCCCCCC,0x323232);for(int i=0;i<18;i++){int x=12+(i%9)*33,y=62+(i/9)*34;box(x,y,24,24,palettes[pal][i]);if(i==idx){box(x-2,y-2,28,2,0xFF5050);box(x-2,y+24,28,2,0xFF5050);}}box(112,145,96,55,palettes[pal][idx]);text("ARROWS  4/6 PALETTE",62,210,0xAAAAAA,0x323232);auto k=Keyboard::scan();if(k.keyDown(Keyboard::Key::Left)){idx=(idx+35)%36;pause();}if(k.keyDown(Keyboard::Key::Right)){idx=(idx+1)%36;pause();}if(k.keyDown(Keyboard::Key::Up)){pal=(pal+2)%3;pause();}if(k.keyDown(Keyboard::Key::Down)){pal=(pal+1)%3;pause();}if(k.keyDown(Keyboard::Key::OK)){if(isBg)background=palettes[pal][idx];else color=palettes[pal][idx];pause();return;}if(k.keyDown(Keyboard::Key::Back)){pause();return;}Timing::msleep(25);}}
static void settings(){const char*o[]={"Brush size","Draw color","Background","Mode","Clear canvas","Return"};int s=0;for(;;){int r=menu("PAINT OPTIONS",o,6,s);if(r<0)return;s=r;if(r==0)sizeMenu();if(r==1)colorMenu(false);if(r==2)colorMenu(true);if(r==3){const char*m[]={"Draw","Erase","Line","Fill","Pipette"};int a=menu("SELECT MODE",m,5,mode);if(a>=0)mode=a;lx=ly=-1;}if(r==4&&confirm("CLEAR CANVAS?"))count=0;if(r==5)return;}}
int main(int argc,char**argv){
 draw();bool running=true;while(running){auto k=Keyboard::scan();
 if(k.keyDown(Keyboard::Key::OK)){if(mode==0){if(count>=MAX)notice("POINT LIMIT");else add(cx,cy);}else if(mode==1)erase();else if(mode==2)line();else if(mode==3)fill();else{int p=find(cx,cy);color=p<0?background:dots[p].color;}draw();pause();}
 if(k.keyDown(Keyboard::Key::Backspace)){if(mode==2&&lx>=0)lx=ly=-1;else erase();draw();pause();}
 if(k.keyDown(Keyboard::Key::Left)){cx-=size;if(cx<0)cx=0;draw();pause();}if(k.keyDown(Keyboard::Key::Right)){cx+=size;if(cx>SW-size)cx=SW-size;draw();pause();}
 if(k.keyDown(Keyboard::Key::Up)){cy-=size;if(cy<0)cy=0;draw();pause();}if(k.keyDown(Keyboard::Key::Down)){cy+=size;if(cy>CH-size)cy=CH-size;draw();pause();}
 if(k.keyDown(Keyboard::Key::Shift)){mode=mode==0?1:0;lx=ly=-1;draw();pause();}
 if(k.keyDown(Keyboard::Key::Four)){mode=(mode+4)%5;lx=ly=-1;draw();pause();}if(k.keyDown(Keyboard::Key::Six)){mode=(mode+1)%5;lx=ly=-1;draw();pause();}
 if(k.keyDown(Keyboard::Key::Toolbox)){pause();settings();draw();pause();}
 if(k.keyDown(Keyboard::Key::Home)){pause();if(confirm("QUIT PAINT?"))running=false;draw();pause();}
 Timing::msleep(20);}
 box(0,0,SW,SH,0x202020);text("PAINT CLOSED",110,112,0xFFDC00,0x202020);return 0;
}
