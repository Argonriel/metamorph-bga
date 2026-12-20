#pragma once
#include "Flight.h"
namespace Coda {
using namespace Sync;
constexpr double end=11405357./48000.;
constexpr double fall=211.20;
struct Key{double at,x,z,f;};
// The piano traces a path by skipping from one trough to another. Z measures
// distance down from the local skyline, not an absolute screen ordinate.
constexpr Key keys[]={
 {12691./60.,561,66,0.83}, // Bb4 at 211.520 s
 {12745./60.,395,102,0.78}, // Bb4 at 212.418 s
 {12799./60.,266,125,0.82}, // Bb4 at 213.317 s
 {12853./60.,575,43,0.57}, // Bb4 at 214.216 s
 {12907./60.,876,86,0.66}, // Bb4 at 215.115 s
 {12961./60.,1066,107,0.91}, // D5 at 216.015 s
 {13015./60.,1354,163,1.00}, // D5 at 216.916 s
 {13069./60.,1221,54,0.76}, // D5 at 217.815 s
 {13123./60.,981,112,0.78}, // D5 at 218.716 s
 {13177./60.,713,137,0.84}, // D5 at 219.615 s
 {13231./60.,341,100,1.00}, // D5 at 220.517 s
 {13285./60.,485,66,0.78}, // Bb4 at 221.414 s
 {13339./60.,865,100,0.71}, // Bb4 at 222.320 s
 {13393./60.,1116,164,0.86}, // Bb4 at 223.216 s
 {13447./60.,1330,93,0.79}, // Bb4 at 224.115 s
 {13501./60.,1109,59,0.67}, // Bb4 at 225.014 s
 {13555./60.,939,114,1.00}, // Bb4 at 225.918 s
 {13609./60.,626,123,0.90}, // Bb4 at 226.815 s
 {13663./60.,395,64,0.71}, // Bb4 at 227.714 s
 {13726./60.,614,105,0.69}, // G4 at 228.767 s
 {13780./60.,871,91,0.56}, // G4 at 229.666 s
 {13834./60.,789,82,1.05}, // G4 at 230.569 s
};
struct Evening {
 double t,d,air,settle,pulse;
 Sea s;
 Evening(double now):t(now),d(t-fall),s(t-end){
   settle=S(225.33,235.78,t);
   air=S(211.38,219.45,t);
   pulse=0.;
   for(auto k:keys)pulse+=k.f*hit(t,k.at,.37,.04);
   const Mark<double> sky[]={{209.27,1180},{210.19,925},{211.2,585},{211.39,602},{212.62,537},{216.03,494},{220.38,594},{224.28,541},{227.13,518},{231.82,563},{236.,525}};
   s.xs+=air*(1.-settle)*(85.+28.*sin(d*.54));
   s.h0+= (Flight::Sky::horizon(t,track(t,sky))-s.line(s.xs))*(1.-settle);
   s.rad=mix(26.+6.17*G(t,211.33,.28)+9.*S(211.52,216.93,t)+4.6*sin((d-1.9)*.46)+1.46*pulse,s.rad,settle);
 }
 // An ellipse wrapped around the same moving waterline, split by wave crests.
 void echo(double a,double life,double x,double z,double v,double r,int j,bool contact=false)const{
    if(a<-1e-7||a>=life||(!contact&&a<=0.))return;
    a=max(0.,a);
    double u=a/life;
    double R=(contact?10.:3.)+v*a/(1.+.94*u);
    double w=r*(contact?.51+.49*S(0.,.017,a):S(0.,.086,a))*S(1.,.13,u);
    auto at=[&](double b){
      double dx=R*cos(b);
      double y=z+R*(.168+.032*sin(j+2.2*a))*sin(b);
      return V{x+dx,s.line(x+dx)+y+u*12.*sin(3*b+t+j)+.043*dx*sin(3.1*t-j)};
    };
    lens(blue,[&](double b){return at(b)+V{0,w*.94};},.024,3.098,w*1.31,.63,90);
    lens(cyan,at,.01,3.096,w,.64,112);
    double turn=1.67+.83*sin(2.55*a+j);
    lens(bone,at,turn-.691,turn+.63,.84*w,1.3,62);
    lens(j%2?cyan:blue,at,3.27,6.071,.63*w,.69,90);
    lens(bone,at,3.38,4.36,.315*w,1.,37);
 }
 struct View {
    double z,theta;V center;
    V screen(V p)const{return center+((p-MID)*z).rot(theta);}
    V world(V p)const{return MID+((p-center)/z).rot(-theta);}
 };
 View view()const{
   double glide=S(210.51,213.62,t);
   return {1.+glide*(1.-settle)*(.061+.185*G(t,218.73,3.55)+.042*G(t,224.28,2.4)),
      glide*(1.-settle)*(.041*sin(d*.628)-.024),
      MID+V{settle+(1.-settle)*glide*85.*sin(.59*d),glide*(1.-settle)*31.*cos(d*.84)}};
 }
 struct Landing { double x,y; };
 // Pick the lake coordinate under each point of light at the note, in the
 // moving camera. The descent is screen-vertical, the wake moves with the lake.
 static Landing landing(int i){
    static const auto table=[](){
      array<Landing,size(keys)> tab;
      for(int j=0;j<int(size(keys));++j){
        auto [time,x,z,f]=keys[j];
        Evening now(time); auto v=now.view();
        auto star=Lights::atlas[j].p;
        V dest{};
        for(int n=0;n<10;n++){
          dest=v.screen({x,now.s.line(x)+z});
          x+=(star.x-dest.x)/v.z;
        }
        tab[j]={x,dest.y};
      }
      return tab;
    }();
    return table[i];
 }
 void shower()const{
   static_assert(size(Lights::atlas)==size(keys));
   double appear=1.;
   if(appear<.001||t>231.)return;
   View v=view();
   for(int i=0;i<int(size(keys));i++){
     const auto &star=Lights::atlas[i];
     double delta=t-keys[i].at;
     if(delta>=-1e-7)continue;
     auto land=landing(i);
     // Pin each landing to the high attack, then solve backward for liftoff.
     double h=max(0.,land.y-star.p.y);
     double duration=i==21?1.12:clamp(sqrt(2.*h/1370.),.53,.991);
     double u=sat(1.+delta/duration),fade=1.;
     double y=mix(star.p.y,land.y,u*u);
     V p=v.world({star.p.x,y});
     double r=Lights::dotSize(star)*appear*fade/v.z;
     C color=tint(Lights::dye(star),star.color,S(.05,.85,u));
     // Only the falling points cast a short, straight trace.
     double len=min(y-star.p.y,39.*sq(u)*fade*S(1.003,.956,u));
     if(len>1.0){
       lens(color,[&](double q){return v.world({star.p.x,y-len*(1.-q)});},0.,1.,.66*r,.77,19);
     }
     ball(p,r*(1.+.73*u*u),color);
     if(delta<0.&&u>.72){
       double a=4.2*r*S(.72,.97,u);
       V mirror={p.x,s.line(p.x)+keys[i].z+max(0.,land.y-y)*.13};
       lens(color,[&](double q){return mirror+V{q*a,.1*a*sin(3*q)};},-1.,1.,a*.064,.72,19);
     }
   }
 }
 void rain()const{
   save();bank([&](double x){return s.line(x);},false,319);clip();
   for(int i=0;i<5;i++)echo(d-.195*i,3.92-.27*i,760.,15.+i*4,845-i*46,i==0?14.5:8.2-.78*i,i);
   for(int i=0;i<int(size(keys));i++){
     auto [at,x,z,f]=keys[i];x=landing(i).x;
     double a=t-at,life=i==21?5.41:2.21+.61*f;
     if(a<-1e-7||a>life+.3)continue; a=max(0.,a);
     double l=(i==21?650:171+f*225);
     double w=(i==21?8.9:6.97*f);
     echo(a,life,x,z,l,w,i,true);
     echo(a-.202,.72*life,x,z,l*.75,w*.48,i+3);
   }
   pop();
   for(int i=0;i<int(size(keys));i++){
     auto [at,x,z,f]=keys[i];x=landing(i).x;
     double a=t-at; if(a<-1e-7||a>1.)continue; a=max(0.,a);
     V p={x,s.line(x)+z};
     double amp=f*(i==21?1.33:1.);
     if(a>=0.){
       for(int j=0;j<6;j++){
         int k=i*57+j*81;
         double u=a/(.37+.33*rnd(k));
         if(u>=1)continue;
         double high=(19.+rnd(k+7)*66)*amp;
         V vel={(j%2?1:-1)*(34+83*rnd(k+9))*amp, -4*high*(1.-2*u)};
         V q=p+V{vel.x*u,-high*4*u*(1.-u)};
         pearl(q,vel,(1.3+3.6*rnd(k+8))*amp*taper(u,.69),1.+1.28*(1.-u),j%2?cyan:bone);
       }
     }
     // One impact. The point hands its light to the ripple on this frame.
     double snap=hit(t,at,.186,.016);
     tick(p,{1,0},amp*42*snap,bone,.42);
     if(a<.108)ball(p,(2.4+2.1*amp)*S(.108,0.,a),bone);
   }
 }
 void sun()const{
   double height=s.line(s.xs);
   const Mark<double> rise[]={{210.73,-276},{211.14,-34},{211.2,0},{211.31,17},{211.43,6},{211.84,-32},{212.73,-62},{214.6,-131},{216.93,-225},{219.63,-318},{222.18,-344},{225.18,-323},{230.28,-291}};
   V loc={s.xs,height+track(t,rise)-1.58*pulse};
   V sun=mix(loc,s.pos(),settle);
   if(t<211.2)sun=mix(Flight::Sky(t).p,sun,S(210.75,211.2,t));
   double radius = t<210.43 ? mix(Flight::Sky(t).radius(),s.rad,S(209.3,210.43,t)) : s.rad;
   seed(sun,radius);
   if(d<-.018||d>1.8)return;
   double flash=S(-.018,.123,d)*S(.71,.197,d);
   auto lip=[&](double u){double x=s.xs+u*(86.+197*d);return V{x,s.line(x)+6-9*flash*cos(5*u)};};
   lens(blue,lip,-1.,1.,flash*13.,.84,72);
   lens(cyan,lip,-.87,.71,flash*7.5,1.19,65);
   lens(bone,lip,-.45,.81,flash*2.,.92,43);
   for(int j=0;j<55;j++){
     double u=(d-.038*rnd(j))/(.54+1.19*rnd(j+53));if(u<=0||u>=1)continue;
     double H=22+193*sq(rnd(j+37)),vx=(j%2?1.:-1.)*(62.+354*rnd(j+54));
     V q={s.xs+u*vx,height-4*H*u*(1.-u)+27*u};
     pearl(q,{vx,-4*H*(1.-2*u)+27},(2.3+6.47*rnd(j+3))*taper(u,.58),1.+1.3*sq(1-u),j%9==3?bone:j%3?cyan:blue);
   }
 }
 // The last few skimmers cross the reflected sky at their original marks.
 void skimmers()const{
    if(t<214.57||t>229.98)return;
    // Keep the original IDs so every small bird and reflection keeps
    // its own phase and path. Omit the two foreground birds (0 and 9).
    for(int j=11;j>=1;j--){
      if(j==9)continue;
      double a=(t-214.57-.176*j-2.9*rnd(10*j))/(8.15+2.21*rnd(j+42));
      if(a<=0||a>=1)continue;
      double x=-301.+2178*a+51.*sin(6.64*a+1.09*j);
      double z=taper(a)*(74.+241.*sq(rnd(j+18))+57*sin(11*a+j*2.13));
      double beat=6.36*d-.41*j+2.*cos(11.*a+j);
      V p={x,s.line(x)-z+18.*cos(beat)};
      double size=(24.+78*sq(rnd(31*j)))*(1.-.56*a)*taper(a,.75);
      double roll=.658+.46*sin(11*a+j*2.13);
      {
         for(int sign:{-1,1}){
           double lag=beat+.193*sign,c=.5+.5*sin(lag-.41);
           auto edge=[&](double u,double v){
             double a=lag-.81*u;
             double h=sin(pi*u),r=u*(.235+.81*c);
             double y=u*(-.55+.36*c-.167*cos(a)) + h*(-.123+.18*cos(a-2.8*u+.29*sign));
             double w=h*(.064+.127*c);
             return p+V{sign*(r+.14*w*v), y+w*(v+.17*cos(a+3.1*u+v))}.rot(roll+.13*sin(lag))*size*.58;
           };
           auto lobe=[&](double v0,double v1,C hue){
             band(hue,[&](double u){return edge(u,v0);},[&](double u){return edge(u,v1);},25);
           };
           lobe(-.93,1.,blue);
           lobe(-.97,.41,sign==1||j%4==1?cyan:bone);
           lens(j%3?bone:cyan,[&](double v){return edge(v,-.95);},.075,.965,size*.016,.88,24);
         }
      }
      // The reflection shortens as the point moves towards the horizon.
      auto f=[&](double u){
        double xx=x+size*(u-.7+.2*sin(t+j));
        return V{xx,s.line(xx)+7+z*.26+size*.028*sin(4*u+j+t)};
      };
      lens(j%4?cyan:bone,f,-.98,1.,size*.025,.65,40);
    }
 }
 void draw(){
   clear(ink);
   if(t<fall)Flight::Sky(t).draw();
   save();
   auto [z,theta,center]=view();tr(center);
   turn(theta);sc(z);tr(MID*(-1.));
   if(t<fall){save();bank([&](double x){return s.line(x)-.74;},false,317);clip();}
   s.sea();
   if(t<fall)pop();
   skimmers();
   shower();
   rain();
   sun();
   pop();
 }
};
void draw(double t){Evening(t).draw();}
}
