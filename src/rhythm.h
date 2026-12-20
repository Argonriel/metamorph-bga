#pragma once
namespace Sync {
#include "meter.h"
double env(double t,int band=3){
 double u=clamp((t-95)*40.,0.,size(bands)-1.001);
 int i=int(u);
 return mix(double(bands[i][band]),double(bands[i+1][band]),u-i)/255.;
}
double hit(double t,double when,double after=.18,double up=.042){
 return G(t,when,t<when?up:after);
}
struct Accent{
 double kick=0,snap=0,fast=0,bass=0,roll=0,travel=0;
 double kAge=99,sAge=99;
 int kicks=0,snares=0;
 Accent(double t,double start){
  double local=t-start;
  for(int b=0;b<(start==96.?2:4);b++){
    auto bassDrum=[&](double v){
      double a=9.6*b+v;
      if(start==96.&&a>18.22)return;
      double d=local-a;
      kick=max(kick,hit(d,0.,.239,.062));
      travel+=S(-.07,.29,d);
      if(d>=-.00001){kAge=d;++kicks;}
    };
    for(double v:{0.,1.5,2.4,4.05,4.8,5.7,6.45,7.2,8.7})bassDrum(v);
    if(start==96.&&b==0)bassDrum(.3);
    for(int j=0;j<8;j++){
      double at=9.6*b+.6+1.2*j;
      if(start==96.&&at>18.22)continue;
      double d=local-at;
      snap=max(snap,hit(d,0.,.149,.037));
      if(d>=-.00001){sAge=d;++snares;}
    }
  }
  fast=env(t);bass=env(t,0);roll=env(t,2);
 }
};
struct Shot{
 V p; double radius;
 void paint()const{seed(p,radius);}
};
V bez(V a,V b,V c,V d,double u){
 double v=1.-u;
 return (a*v+b*3.*u)*(v*v)+(c*3.*v+d*u)*(u*u);
}
void tick(V p,V axis,double r,C c,double k=1.){
 if(r<.36)return;
 V x=axis.unit()*r,y=x.perp()*k;
 M(p+x); B(p+x*.13,p+y*.18,p+y);B(p+y*.19,p-x*.11,p-x);
 B(p-x*.17,p-y*.1,p-y);B(p-y*.17,p+x*.18,p+x);fill(c);
}
void rippleArc(V p,double w,double h,double angle,double z,double len,double r,C c,double bias=.8){
 if(r<.15||w<.1||h<.1)return;
 auto f=[&](double v){return p+V{w*cos(v),h*sin(v)}.rot(angle);};
 lens(c,f,z,z+len,r,bias,45+int(abs(len)*15));
}
}
