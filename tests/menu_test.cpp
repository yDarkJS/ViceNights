#include <windows.h>
#include <gdiplus.h>
#include <cstdio>
#include <cmath>
#include <cassert>
#include "payment.h"
using namespace Gdiplus;
Graphics* g;
Image* tex;
static int createTexture(const char*){return 1;}
static void drawImage(int,float x,float y,float w,float h,float){g->DrawImage(tex,RectF(x*1600,y*900,w*1600,h*900));}
static Color col(unsigned c){return Color((c>>8)|(c<<24));}
static void drawRect(float x,float y,float w,float h,unsigned c){SolidBrush b(col(c));g->FillRectangle(&b,x*1600,y*900,w*1600,h*900);}
static void drawText(const char* s,float x,float y,float h,unsigned c,int a){
 wchar_t t[200];MultiByteToWideChar(CP_UTF8,0,s,-1,t,200);
 Font font(L"Segoe UI",h*900,FontStyleRegular,UnitPixel);SolidBrush b(col(c));
 StringFormat fmt; fmt.SetAlignment((StringAlignment)a);
 g->DrawString(t,-1,&font,PointF(x*1600,y*900),&fmt,&b);
}
#define PREVIEW
#include "ui.h"
static int amount=0;
static vise_status_t VISE_CALL debit(void*,uint64_t,vise_native_ctx_v1* c){
 amount+=int(c->args[0]);c->returns[0]=c->args[0];c->return_count=1;return VISE_OK;
}
int main(){
 bool spawn=false;
 auto key=[&](unsigned k){auto b=menu.update(k,true,true,spawn);menu.update(0,true,true,spawn);return b;};
 if(!key(0x108)||!menu.open)return 1;
 key(2);key(8);if(menu.ms()!=45000)return 2;
 key(2);key(8);if(menu.cost()!=75)return 3;
 key(0x2000);if(menu.open)return 4;
 key(0x108);key(1);key(4096);if(!menu.config||menu.row!=0)return 23;
 key(0x2000);if(menu.config||!menu.open||menu.row!=6)return 24;
 key(8);key(2);if(menu.chance!=40)return 11;
 for(int i=0;i<8;++i)key(8);
 if(menu.chance!=100)return 12;
 for(int i=0;i<12;++i)key(4);
 if(menu.chance!=0)return 13;
 key(2);
 if(menu.row!=2||lang::index!=0)return 15;
 key(8);if(strcmp(lang::languageName(),"Português"))return 16;
 key(8);if(strcmp(lang::languageName(),"Español"))return 17;
 key(8);if(strcmp(lang::languageName(),"English"))return 18;
 key(4);if(lang::index!=2)return 19;
 key(0x2000);key(1);key(1);key(1);key(8);if(menu.influence)return 21;
 key(2);key(4);if(menu.smart)return 22;
 key(2);key(2);key(4096);key(1);key(0x1000);if(lang::index!=2||!menu.smart||!menu.influence)return 20;
 if(menu.chance!=40)return 14;
 if(menu.ms()!=30000||menu.cost()!=50)return 5;
 vise_host_api_v1 host{};host.invoke_native=debit;
 for(int price=0;price<4;++price){
    menu.price=price; Payment p;
    if(p.pressed(true,4096,true)||p.pressed(true,0,false)||!p.pressed(true,4096,true))return 6;
    if(p.pay(&host,menu.cost())!=Paid||p.pay(&host,menu.cost())!=Failed)return 7;
 }
 if(amount!=250)return 8;
 key(2);key(8);if(menu.model!=1)return 25;
 menu.update(4096,true,true,spawn);if(!spawn||menu.open)return 26;
 menu=VNMenu{};
 GdiplusStartupInput input;ULONG_PTR token;GdiplusStartup(&token,&input,nullptr);
 Bitmap img(1600,900);Graphics canvas(&img);g=&canvas;Image headerImage(L"art/banner.png");tex=&headerImage;
 LinearGradientBrush bg(Point(0,0),Point(1600,900),Color(255,24,12,31),Color(255,77,28,55));
 canvas.FillRectangle(&bg,0,0,1600,900);
 canvas.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
 menu.row=3;
 CLSID png;CLSIDFromString(L"{557CF406-1A04-11D3-9A73-0000F81EF32E}",&png);
 const wchar_t* paths[]={L"preview-en.png",L"preview-pt.png",L"preview-es.png"};
 for(unsigned i=0;i<3;i++){
    lang::index=i;canvas.FillRectangle(&bg,0,0,1600,900);
    nightlife::Rating car{2,true,false};
    menu.config=false;menu.row=3;settings(&car);prompt();if(img.Save(paths[i],&png)!=Ok)return 9;
    canvas.FillRectangle(&bg,0,0,1600,900);
    menu.config=true;menu.row=1;car={7,false,true};settings(&car);
    const wchar_t* sub[]={L"sub-en.png",L"sub-pt.png",L"sub-es.png"};
    if(img.Save(sub[i],&png)!=Ok)return 27;
 }
 puts("Menu, close, reset, four prices, single debit and preview OK");
}

