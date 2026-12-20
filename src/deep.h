thread_local bool linked=true;
thread_local int foamStyle=0;
// A bubble approaching a moving ceiling follows its normal, flattens, releases an outward capillary wave.
struct Deep{
 double t,shift,roundness,meet,height;
 Deep(double T):t(T){
  shift=S(16.01,19.18,t);
  // The underside enters as the sun dives. Let it settle to a gentle
  // drift before the opening pair so the contact stays readable.
  if(tapped())shift=.57*S(15.87,17.07,t)+.43*S(16.66,19.18,t);
  meet=S(31.5,35.905,t);
  height=1390-1171*shift+33*sin(t*.72)+191*meet;
  roundness=.92-.48*meet;fronts();
 }
 double base(double x)const{
  double q=x-800;
  return height+roundness*(56*sin(.0053*q+.94*t)+30*cos(.0081*q-.87*t)+44*sin(.0027*q+.49*t))+.047*q*sin(.73*t);
 }
 double slope(double x)const{return (roof(x+1)-roof(x-1))*.5;}
 V loc(double x)const{return V{x,roof(x)};}
 double heroX()const{return 803+48*sin((t-35.91)*.88);}
 V centre()const{
  double q=heroX(); double dt=35.91-t;
  V p{817+77*sin(t*.81-1.11)+47*cos(.56*t),483+66*cos(.92*t)+36*sin(1.32*t)};
  double pulse=64*S(1.83,.32,dt)*S(.018,.32,dt);
  return mix(p,loc(q)+V{0,93*dt+13*cos(1.72*dt)*S(.06,1.6,dt)+pulse},S(29.85,33.29,t));
 }
#include "impact.h"
 void below(){
  if(t<15.92)return;
  // The moving interface clips every bubble and suspended grain, including the surface highlights
  save(); bank([&](double x){return roof(x);},false,560);clip();
  dust(t,.83*shift);
  for(int i=0;i<5;i++){
   double u=ff(rnd(i)+t*(.079+.032*rnd(i+141)));
   double x=u*3370.-952;
   auto f=[&](double v){
    double X=x+v*(367.+431*rnd(i+64));
    return V{X,836+104*cos(t*.87+i*5.31)+69*sin(3*v+t*.54+i)+v*77*sin(i+t*.71)};
   };
   double w=(11+38*sq(rnd(7*i)))*shift*S(35.21,31.6,t);
   lens(i==4?cyan:blue,f,-1.,1.,w,1.71);
   lens(ink,f,-.67,.09,w*.49,.92);
  }
  for(int i=0;i<airCount;i++){
    auto b=entry(i); air(b.x,b.hit,b.r,i);
  }
  air(803,35.91,118,100);
  pop();
 }
 void paintSurface()const{
   bank([&](double x){return roof(x)+.17;},true,560);fill(blue);
   save();bank([&](double x){return roof(x);},true,560);clip();
   for(int i=0;i<10;i++){
    double mid=ff(rnd(35+i)+(.083+.04*rnd(42+i))*t*(i%3?-1:1))*3530-1020;
    double w=(i%4==1?26.:9.)+8*sin(t*.82+i);
    auto pos=[&](double v){
     double x=mid+(233+543*rnd(i+33))*v;
     return V{x,base(x)+.21*(roof(x)-base(x))-(i%2?64.:28.)+18*cos(t*1.4+3.2*v+i)};
    };
    lens(i==4?bone:i%3==1?ink:cyan,pos,-1.,1.,w,.71+1.36*rnd(51+i),213);
   }
   pop();
   auto surf=[&](double x){return roof(x)-14-8*cos(.008*x+t*.48);};
   ribbon(cyan,surf,[&](double x){return 11.+9.8*cos(.007*x+t*.88);},700);
   for(int j=0;j<4;j++){
    double x=ff(rnd(j+2)+t*.118)*2790-610;
    lens(j==1?bone:cyan,[&](double q){return V{q,roof(q)-5};},x-181,x+181,3.4+1.8*sin(t*2+j),.74,48);
   }
 }
 void paint(){
  if(t>16.02){below();paintSurface();}
  Sea s(t);
  if(t<18.62){
   save();
   bank([&](double x){return roof(x)-111-1160*S(16.63,18.56,t);},true,560);clip();
   clear(ink);s.sea();pop();
   if(t>16.61 && t<18.48){
    double wet=S(16.61,17.42,t)*S(18.48,17.81,t);
    for(int j=0;j<4;j++){
     double x0=765+267*sin(4.34*t+j);
     auto curl=[&](double x){return V{x,roof(x)-111-1160*S(16.63,18.56,t)+wet*(21+j*27+16*sin(x*.008+t*1.71+j*1.7))};};
     lens(j==1?bone:j%2?ink:cyan,curl,x0-998+232*j,x0+383+291*j,(j==1?3.3:j==0?20:8)*wet,.81+.5*j,141);
    }
   }
  }
  V p=mix(s.pos(),centre(),S(16.5,19.5,t));
  double r=mix(s.rad,16.74+1.31*sin(1.29*t),S(16.55,19.28,t));
  s.contact(p,r);
 }
};
