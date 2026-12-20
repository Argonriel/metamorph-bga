// Metamorph | 77.000–96.000 seconds | a liquid cut-paper film
// Everything is drawn from time-varying curves. Studio coordinates 1600 x 900.
#include <cmath>
#include <algorithm>
#include <array>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <string>
using namespace std;
extern "C"{
typedef void Context;
typedef void Surface;
Surface *cairo_image_surface_create_for_data(unsigned char*,int,int,int,int);
Context *cairo_create(Surface*);
void cairo_destroy(Context*); void cairo_surface_destroy(Surface*);
void cairo_surface_flush(Surface*);int cairo_surface_write_to_png(Surface*,const char*);
void cairo_save(Context*);void cairo_restore(Context*);void cairo_scale(Context*,double,double);
void cairo_translate(Context*,double,double);void cairo_rotate(Context*,double);
void cairo_move_to(Context*,double,double);void cairo_line_to(Context*,double,double);
void cairo_curve_to(Context*,double,double,double,double,double,double);
void cairo_new_path(Context*);void cairo_close_path(Context*);
void cairo_set_tolerance(Context*,double);void cairo_set_antialias(Context*,int);
void cairo_arc(Context*,double,double,double,double,double);
void cairo_set_source_rgb(Context*,double,double,double);
void cairo_fill(Context*);void cairo_paint(Context*);void cairo_clip(Context*);
}
using C=uint32_t;
const C ink=0x030e1e, cyan=0x10e1d6, blue=0x0b40b1, bone=0xfff1d5, red=0xec2823;
const double pi=M_PI,tau=2*pi;
const double hits[]={.795,1.695,2.895,4.095,5.295,6.495,7.695,8.895,10.095,11.43,12.93,13.695,13.835,14.895,16.095,17.295,18.2,18.35,18.5,18.65,18.8};
thread_local Context* g;
struct V{
 double x=0,y=0;
 V operator+(V b)const{return {x+b.x,y+b.y};}
 V operator-(V b)const{return {x-b.x,y-b.y};}
 V operator*(double a)const{return {x*a,y*a};}
 V operator/(double a)const{return {x/a,y/a};}
 V perp()const{return {-y,x};}
 double sq()const{return x*x+y*y;}
 double len()const{return sqrt(sq());}
 V unit()const{return *this/max(1.e-8,len());}
 V rot(double a)const{double c=cos(a),s=sin(a);return {x*c-y*s,x*s+y*c};}
};
using VV=vector<V>;
double dot(V a,V b){return a.x*b.x+a.y*b.y;}
V unit(double a){return {cos(a),sin(a)};}
double sat(double a){return clamp(a,0.,1.);}
double sm(double x){x=sat(x);return x*x*(3.-2*x);}
double S(double a,double b,double t){return sm((t-a)/(b-a));}
double bump(double a,double b,double c,double t){return S(a,b,t)*S(c,b,t);}
double sq(double a){return a*a;}
double G(double t,double a,double s){return exp(-sq((t-a)/s));}
template<class A>A mix(A a,A b,double f){return a+(b-a)*f;}
double rnd(int i){uint32_t a=i*0x6e624eb7u+0x926fa67du;a^=a>>16;a*=0x7feb352d;a^=a>>15;a*=0x846ca68b;a^=a>>16;return (a+.5)/4294967296.;}
double impact(double t,double tail=.115,double before=.038){double p=0;for(double h:hits)p=max(p,G(t,h,t<h?before:tail));return p;}
double small(double t){return pow(.5+.5*cos(tau*(t-.045)/.30),4.);}
void save(){cairo_save(g);}void pop(){cairo_restore(g);}
void tr(V p){cairo_translate(g,p.x,p.y);}
void scale(double a,double b){cairo_scale(g,a,b);}void sc(double a){scale(a,a);}
void turn(double a){cairo_rotate(g,a);}
void color(C c){cairo_set_source_rgb(g,((c>>16)&255)/255.,((c>>8)&255)/255.,(c&255)/255.);}
void clear(C c){color(c);cairo_paint(g);}
void M(V p){cairo_move_to(g,p.x,p.y);}void L(V p){cairo_line_to(g,p.x,p.y);}
void B(V a,V b,V c){cairo_curve_to(g,a.x,a.y,b.x,b.y,c.x,c.y);}
void closep(){cairo_close_path(g);}
void fill(C c){closep();color(c);cairo_fill(g);}
void clip(){closep();cairo_clip(g);}
void path(const VV &a){if(a.empty())return;M(a[0]);for(size_t i=1;i<a.size();i++)L(a[i]);}
void poly(const VV &a,C c){if(a.size()<3)return;path(a);fill(c);}
void ball(V p,double r,C c){if(r<.12)return;cairo_new_path(g);cairo_arc(g,p.x,p.y,r,0,tau);fill(c);}
void seed(V p,double r){ball(p,r,red);}
// asymmetrical droplet with center of mass at p, traveling along v
void pearl(V p,V v,double r,double elong,C c){
 if(r<.18)return;
 V u=v.unit(),n=u.perp()*r;V tip=p+u*r,tail=p-u*(elong*r);
 cairo_new_path(g);
 M(tail);B(tail+u*r*(.3*elong)+n*(elong>2?.12:.88),p-u*r*.63+n,p+n);
 B(p+n+u*r*.65,tip+n*.52,tip);
 B(tip-n*.52,p-n+u*r*.65,p-n);
 B(p-u*r*.68-n,tail+u*r*(.3*elong)-n*(elong>2?.10:.88),tail);fill(c);
}
template<class A,class F>void band(C col,A a,F b,int n=74){
 M(a(0.));for(int i=1;i<=n;i++)L(a(i*1./n));for(int i=n;i>=0;i--)L(b(i*1./n));fill(col);
}
template<class P,class W>void stroke(C col,P pos,W width,int n=58){
 VV ring(2*(n+1));V last=pos(0),now=last,next;
 for(int j=0;j<=n;j++){double u=double(j)/n;next=pos(min(1.,u+1./n));V a=(next-last).unit().perp()*width(u);ring[j]=now+a;ring[2*n+1-j]=now-a;last=now;now=next;}poly(ring,col);
}
template<class P>void swipe(C col,P pos,double w,double bias=.7,int n=48){
 stroke(col,pos,[&](double a){return w*pow(max(0.,sin(pi*pow(a,bias))),.78);},n);
}
// impulsive wisps and teardrops expelled when a strand is plucked
void spray(V p,double age,int count,int key,double angle,double fan,double radius,double size,double life=1.,double wind=0.){
 if(age<0||age>life*1.32)return;
 for(int i=0;i<count;i++){
  int k=key*391+i*41;
  double u=(age/life-rnd(k+4)*.073)/(.54+.69*rnd(k+1));if(u<0||u>=1)continue;
  double a=angle+fan*(rnd(k)-.5),rot=(rnd(k+5)-.5)*.68;
  double r=radius*(.43+.76*rnd(k+3)),w=size*(.16+.9*pow(rnd(k+2),2.1))*S(0,.12,u)*S(1,.37,u);
  V v=unit(a+rot*u);
  V x=p+v*(r*(1.55*u-.55*u*u))+V{wind*u,44*u*u};
  pearl(x,v+V{wind/r,rot*u*.4},w,1.1+5*pow(1-u,2),i%9==4?bone:i%4==2?blue:cyan);
 }
}
#include "paint.h"
#include "cell.h"
#include "water.h"
void draw(double t);
#include "expose.h"
