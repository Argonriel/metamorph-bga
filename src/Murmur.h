static bool newBird(){
 static const bool use=[](){const char *e=getenv("BIRD");return !e||(*e!='1'&&*e!='2');}();
 return use;
}
bool freeflight()const{return newBird()&&t>99.64&&t<113.81;}
#include "relief.h"
Shot dawn()const{ Relief z(*this);return {z.dotplace(),15.2+3.*beat.kick+1.66*beat.fast+4.*ex+4.3*z.live}; }
void airfield()const{
 Relief sky(*this);
 clear(ink);dust(t,1.04-.57*sky.live);
 double water=1.-S(100.25,102.11,t)*S(113.75,112.04,t);
 save();tr(MID);sc(scale);turn(spin);tr(at*(-1.));
 ribbons(water);river(water);
 if(t>111.88)opposite(S(111.88,112.86,t));
 for(int j=0;j<15;j++){
   double h=96.60+j*1.2,a=t-h;if(a<0.||a>1.14||water<=0.)continue;
   double u=a/1.14,rad=26+391*(1-pow(1-u,2.31));
   V p=route(h);double angle=.41*sin(j*1.67)-.43;
   for(int k=0;k<3;k++)rippleArc(p,rad*(1.-.127*k),rad*(.49-.03*k),angle,.62*j+2.21*k+1.4*u,1.8,14*(1-u)*S(0.,.039,u)*water,k==1?bone:k?blue:cyan);
   spray(p,a,23,445+j,j*2.41,tau,249,8.53*water,.935,21);
 }
 for(int j=0;j<14;j++){
    double x=d-80.-28*j;
    V v;V p=guide().get(x,v);
    pearl(p+v.perp()*(11.*sin(t*4.11+j*1.83)),v,water*(3.+4*sq(cos(t*3.67+j)))*(1.-j*.06),2.61,j%3?cyan:bone);
 }
 pop();
 sky.paint();
}
