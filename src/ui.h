#pragma once
#include "language.h"
#include "menu.h"
#include "nightlife.h"
#ifndef PREVIEW
#include "pixels.h"
extern "C" __declspec(dllimport) int createTextureFromPixels(const uint32_t*,int,int);
#endif
static VNMenu menu;
static int banner=-2;
static void box(float x,float y,float w,float h,unsigned color){drawRect(x,y,w,h,color);}
static void label(const char* s,float x,float y,float size,unsigned color=0xffffffff,int align=0){
    drawText(s,x,y,size,color,align);
}
static void header(float x,float y,float w,float h){
    if(banner==-2){
#ifdef PREVIEW
        banner=1;
#else
        banner=createTextureFromPixels(pixels10,480,148);
#endif
    }
    if(banner>=0)drawImage(banner,x,y,w,h,1.f);
    else{
        box(x,y,w,h,0x300921fa);
        label("Vice",x+w*.48f,y+h*.26f,h*.43f,0xffffffff,2);
        label("Nights",x+w*.48f,y+h*.26f,h*.43f,0xff189aff);
    }
}
static const char* category(const nightlife::Rating& a){
    switch(a.cls){
    case 7:return lang::supercar();
    case 6:return lang::sports();
    case 2:return a.premium?lang::luxury():"SUV";
    case 1:return a.premium?lang::executive():lang::sedan();
    case 10:case 20:return lang::truck();
    default:return lang::carType();
    }
}
static void settings(const nightlife::Rating* car=nullptr,bool blocked=false){
    constexpr float x=.030f,y=.040f,w=.150f,h=.0822f,r=.0235f;
    const bool sub=menu.config;
    float top=y+h+.002f,end=top+menu.rows()*r;
    box(x-.0006f,y-.001f,w+.0012f,end-y+.093f,0xe41381de);
    box(x,y,w,end-y+.091f,0x100916f7);
    header(x,y,w,h);
    char time[20],cost[20],pct[12];sprintf_s(pct,"%u%%",menu.chance);sprintf_s(time,"%u s",menu.ms()/1000);sprintf_s(cost,"$%d",menu.cost());
    auto toggle=[](bool on){return on?lang::enabled():lang::disabled();};
    struct Row{const char *title,*value,*hint;};
    const Row rows[]={
        {"ViceNights",toggle(menu.enabled),lang::info()},
        {lang::duration(),time,lang::timeInfo()},
        {lang::price(),cost,lang::priceInfo()},
        {lang::influence(),toggle(menu.influence),lang::influenceInfo()},
        {lang::smart(),toggle(menu.smart),lang::smartInfo()},
        {lang::sway(),menu.sway==0?lang::normal():menu.sway==1?lang::soft():lang::off(),lang::swayInfo()},
        {lang::config(),">",lang::configInfo()},
        {lang::spawn(),menu.model==0?"34":menu.model==1?"36":"37",lang::spawnInfo()},
        {lang::chance(),pct,lang::chanceInfo()},
        {lang::language(),lang::languageName(),lang::languageInfo()},
        {lang::reset(),">",lang::resetInfo()}
    };
    const Row* page=rows+(sub?7:0);
    for(unsigned i=0;i<menu.rows();i++){
        float t=top+i*r;bool sel=i==menu.row;
        if(sel){box(x,t,w,r,0xc60966ff);box(x,t,.0016f,r,0xff84d0ff);}
        else box(x,t,w,.0008f,0x75345660);
        label(page[i].title,x+.005f,t+.004f,.0137f);
        label(page[i].value,x+w-.005f,t+.004f,.013f,sel?0xffffffff:0xff9bcfff,2);
    }
    box(x+.004f,end+.002f,w-.008f,.001f,0xfa298dff);
    label(page[menu.row].hint,x+.005f,end+.007f,.012f,0xf1e1eeff);
    if(car){
        char mod[48],base[40],total[32];
        bool active=menu.influence&&menu.chance>0&&menu.chance<100;
        if(!active)sprintf_s(mod,"%+d%%  |  %s",car->bonus(),menu.influence?lang::fixedRate():lang::inactiveRate());
        else if(car->damaged)sprintf_s(mod,"%+d%%  %s -25%%",car->bonus(),lang::damage());
        else sprintf_s(mod,"%+d%%",car->bonus());
        unsigned finalRate=car->finalChance(menu.chance,menu.influence);
        sprintf_s(base,"Base  %u%%",menu.chance);
        sprintf_s(total,"Final  %u%%",finalRate);
        label(category(*car),x+.005f,end+.027f,.0118f);
        label(mod,x+w-.005f,end+.027f,.0115f,0xff9bcfff,2);
        label(base,x+.005f,end+.046f,.012f);
        label(total,x+w-.005f,end+.046f,.0125f,finalRate>menu.chance?0x54f0bbff:finalRate<menu.chance?0xff809aff:0xffffffff,2);
    }else label(blocked?lang::vehicleBlocked():lang::noCar(),x+.005f,end+.035f,.012f,0xff9bcfff);
    label(sub?lang::config():lang::keys(),x+.005f,end+.069f,.0115f,0xff92cfff);
    label(lang::back(),x+w-.005f,end+.069f,.0115f,0xffcee6ff,2);
}
static void glyph(float x,float y,bool cross){
    unsigned col=cross?0x49bdffff:0xff344eff;
    for(int i=-7;i<=7;i++){
        float half=.001f*sqrtf(float(56-i*i));
        box(x-half,y+i*.00178f-.0009f,2*half,.00195f,cross?0x14314dff:0x521528ff);
    }
    if(cross){
        for(int i=-4;i<=4;i++)for(int sign=-1;sign<=1;sign+=2)
            box(x+sign*i*.00095f-.001f,y+i*.00169f-.00178f,.002f,.00356f,col);
    }else for(int i=0;i<20;i++){
        float a=i*.31415926f;
        box(x+.0046f*cosf(a)-.0009f,y+.00818f*sinf(a)-.0016f,.0018f,.0032f,col);
    }
}
static void prompt(const char* warning=nullptr){
    constexpr float x=.775f,y=.866f,w=.195f,h=.084f;
    box(x-.0007f,y-.001f,w+.0014f,h+.002f,0xf21386ff);
    box(x,y,w,h,0x0d0710f7);
    box(x+.006f,y+.042f,w-.012f,.001f,0x8e305788);
    char msg[64];sprintf_s(msg,lang::pay(),menu.cost());
    if(warning)label(warning,x+.008f,y+.011f,.014f,0xff9bcfff);
    else label(msg,x+.027f,y+.011f,.015f);
    label(lang::dismiss(),x+.027f,y+.052f,.015f);
    if(!warning)glyph(x+.014f,y+.021f,true);
    glyph(x+.014f,y+.063f,false);
}
