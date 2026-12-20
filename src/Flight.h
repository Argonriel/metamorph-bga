#pragma once
#include "Signal.h"

// The last aperture in the rotating reef releases a hollow drop.  Its
// surface turns into a fan of sea spray. Each of the 22 longest-lived
// beads owns one position in the opening sky and one piano note.
namespace Flight {
using namespace Sync;
struct Foam {
  // Positive and negative compact kernels are summed separately.  Pinching
  // a pore changes topology while the spot colour and the lip travel with it.
  static constexpr int step=4, W=417,H=247;
  struct Value {float a,b;};
  vector<Value> f;
  vector<int> link;
  Foam():f(W*H){}
  void mark(V p,V dir,double rx,double ry,bool neg=false){
    if(rx<1||ry<1||dir.sq()<1e-16)return;
    V d=dir.unit(),n=d.perp();
    V pos=p/double(step)+V{8,8};
    double width=1.68*sqrt(sq(d.x*rx)+sq(n.x*ry))/step;
    double height=1.68*sqrt(sq(d.y*rx)+sq(n.y*ry))/step;
    int left=max(1,int(pos.x-width)),right=min(W-2,int(pos.x+width)+1);
    int top=max(1,int(pos.y-height)),bottom=min(H-2,int(pos.y+height)+1);
    V dx=d*(step/(rx*1.66)),dy=n*(step/(ry*1.66));
    for(int j=top;j<=bottom;j++){
      double q=(j-pos.y)*dx.y, z=(j-pos.y)*dy.y;
      for(int i=left;i<=right;i++){
        double m=1-sq((i-pos.x)*dx.x+q)-sq((i-pos.x)*dy.x+z);
        if(m>0){
          Value &u=f[j*W+i];
          (neg?u.b:u.a)+=float(3.861*m*m*m);
        }
      }
    }
  }
  void seal(){
    for(auto &u:f){
      double a=min(2.45f,u.a)-1., b=1.-u.b;
      u.a=float(min(a,b)-.11*sq(max(0.,1.-abs(a-b)/.44)));
    }
  }
  void pathAt(double level){
    link.assign(2*W*H,-1);
    for(int j=0;j<H-1;j++)for(int i=0;i<W-1;i++){
      int k=j*W+i;
      bool a=f[k].a>level,b=f[k+1].a>level,c=f[k+W+1].a>level,d=f[k+W].a>level;
      if(a==b&&a==c&&a==d)continue;
      int l=2*k+1,r=l+2,u=2*k,v=u+2*W;
      if(a&&!b)link[u]=!d?l:!c?v:r;
      if(b&&!c)link[r]=!a?u:!d?l:v;
      if(c&&!d)link[v]=!b?r:!a?u:l;
      if(d&&!a)link[l]=!c?v:!b?r:u;
    }
    auto cross=[&](int e){
      int k=e/2;
      double a=f[k].a,b=f[k+(e%2?W:1)].a;
      double z=(level-a)/(b-a);
      return V{(k%W-8+(e%2?0.:z))*step,(k/W-8+(e%2?z:0.))*step};
    };
    for(int k=0;k<2*W*H;k++)if(link[k]>=0){
      // Join the midpoints with quadratic arcs to keep the appearance
      // of a continuous ink line even at large output sizes.
      V a=cross(k), b=cross(link[k]);
      int e=link[k];
      M((a+b)*.5);
      do{
        int j=link[e];link[e]=-1;
        V c=cross(j);
        B((a+b*5.)/6.,(b*5.+c)/6.,(b+c)*.5);
        a=b;b=c;e=j;
      }while(e!=k);
      V c=cross(link[k]);
      B((a+b*5.)/6.,(b*5.+c)/6.,(b+c)*.5);
      link[k]=-1;
      closep();    }
  }
};
struct Sky {
 double t,d;
 Accent m;
 V p;
 double swell,tilt,turns,fan,wide,air,fracture,heat;
 V center;
 Sky(double now):t(now),d(now-192.),m(t,192.){
   static constexpr Mark<V> trace[]={
    {0,MID},{.13,MID},{.61,{827,444}},{1.51,{1006,354}},{2.41,{912,243}},{3.34,{524,403}},
    {4.05,{593,635}},{4.80,{946,548}},{5.75,{1113,363}},{6.55,{830,276}},
    {7.21,{578,436}},{8.35,{774,538}},{8.71,{898,470}},{9.60,{1090,339}},
    {10.2,{961,397}},{11.10,{726,642}},{11.56,{758,504}},{12.04,{890,303}},
    {12.61,{1061,214}},{13.28,{1147,303}},{13.82,{1006,501}},{14.44,{784,471}},
    {15.07,{598,318}},{16.03,{547,420}},{16.83,{804,539}},{17.36,{933,440}},
    {18.16,{813,260}},{18.75,{761,342}},{19.22,{758,595}}};
   static constexpr Mark<double> rise[]={
    {0,5},{.25,127},{.6,239},{1.1,212},{1.5,283},{1.99,252},{2.42,351},{3.23,281},{4.05,433},
    {4.8,372},{5.67,547},{6.46,402},{7.2,703},{7.93,472},{8.71,428},{9.60,617},
    {10.22,456},{11.11,308},{11.47,383},{12.01,497},{12.64,512},{13.67,619},
    {14.41,724},{15.33,627},{16.16,768},{17.31,972},{18.30,1208}};
   static constexpr Mark<double> bank[]={
    {0,0},{1.09,.3},{2.76,-.53},{4.32,-.17},{5.71,.46},{6.71,.21},{7.84,-.34},
    {9.61,-.48},{10.31,-.17},{11.15,.067},{12.91,-.27},{14.48,.244},{16.5,.03},{19.,0}};
   static constexpr Mark<V> body[]={
    {0,MID},{.71,{808,448}},{1.64,{906,444}},{2.44,{948,377}},{3.60,{719,385}},
    {4.34,{727,590}},{5.72,{981,547}},{6.47,{913,421}},{7.22,{719,340}},{8.58,{694,529}},
    {9.6,{1017,445}},{10.6,{898,559}},{11.14,{740,720}},{12.06,{791,688}},
    {13.71,{933,656}},{14.53,{833,744}},{15.8,{688,677}},{16.83,{804,883}},{18.62,{801,1153}}};
   p=track(d,trace);
   if(t>202.60&&t<209.29){
      constexpr Mark<V> lift[]={
         {202.6,{841,512}},{203.10,{726,671}},{203.22,{723,659}},{203.4,{729,555}},
         {204.00,{761,274}},{204.6,{777,211}},{205.4,{872,294}},
         {206.12,{855,433}},{206.77,{712,502}},{207.60,{630,458}},
         {208.26,{699,501}},{208.85,{809,538}},{209.36,{933,440}}};
      p=mix(p,track(t,lift),S(202.60,203.10,t)*S(209.29,208.44,t));
   }
   center=track(d,body);
   fan=S(8.71,11.12,d); air=.51*S(11.01,11.43,d)+.31*S(11.35,12.04,d)+.18*S(12.11,12.52,d); fracture=S(12.25,17.27,d);
   heat=.092*m.kick+.039*m.snap+.023*m.bass;
   swell=track(d,rise)*(1.+heat);
   tilt=track(d,bank);
   turns=.78*d+.24*m.travel+.34*sin(1.42*d)+.52*S(5.72,6.63,d);
   wide=S(1.12,4.07,d);
 }
 double radius()const{
   return 17.+(1.-S(16.95,18.47,d))*(3.*m.kick+(3.-S(.28,.0,d))*m.fast+(2.1+1.9*S(.28,.0,d))*m.snap)+8.*S(16.21,18.36,d);
 }
 // A small, asymmetric lens with two sharp crescents and a paper-white glint.
 static void lensDrop(V q,V v,double r,double stretch,C c,double u){
   if(r<.4)return;
   if(r<6.2){pearl(q,v,r,stretch,c);return;}
   V n=v.unit();v=n.perp();
   auto rim=[&](double a){
     double x=cos(a),y=sin(a);
     double k=r*(1.+.055*sin(3*a+u));
     return q+(n*(x*stretch)+v*(y*(1.+.23*x)))*k;
   };
   loop(c,rim,53);
   lens(ink,rim,.49,3.76,r*.35,.87,46);
   auto inset=[&](double a){return mix(q,rim(a),.76);};
   lens(c==blue?cyan:blue,inset,1.48,4.32,r*.205,.73,49);
   lens(bone,inset,4.16,5.47,r*.063,.8,31);
 }
 void birth(bool near)const{
   if(d<.02||d>=16.89)return;
   Foam a;
   double tag=near?.42:2.78;
   double spring=S(.26,2.47,d);
   double R=swell*(near?1.:.862)*(1.-.094*G(d,7.19,1.66)-.134*G(d,13.0,1.37));
   double s=S(1.79,4.87,d),uncoil=S(3.2,6.72,d);
   double portrait=.97+.14*sin(.9*d-1.2)-.27*G(d,4.47,1.12)-.33*G(d,8.446,1.23);
   auto world=[&](V v){return center+v.rot(tilt)*R;};
   auto joint=[&](double x,double depth){
      double drift=turns*(near?.47:-.28);
      double origin=x;
      x+=drift;
      double lobe=.14*s*sin(x*1.68-1.616*d+tag)+.046*cos(4.1*x-2.1*d+tag);
      double swell=.076*sin(4.*x+1.8*d+tag)+.059*cos(5.7*x-2.59*d);
      double crest=spring*(.5+.5*cos(5.*x-1.63*d+tag));
      double side=depth*(.29+.41*crest+.19*wide+heat);
      double r=(.766+lobe+.091*s*cos(2.*x+2.3*d)+.13*G(d,6.95,.54))* (1.+swell*spring);
      double q=x+tag*.31+turns*.57;
      double adv=.106*wide*sin(q*2.-d*.68);
      double fling=depth*spring*(.405+.128*sin(4*x-tag+d))*(near?1.:-1.);
      double ang=x+adv+fling;
      double stretch=1.+wide*(.34+.32*sin(1.48*d+tag));
      V cell=V{cos(ang)*stretch*(r+side),sin(ang)*portrait*(r+side)};
      cell.x+=uncoil*.26*sin(2.*cell.y+1.27*d);
      cell.y+=uncoil*.135*sin(2.88*cell.x+.84*d);
      // The ring flattens into the lake edge and the nearest facets lean
      // towards the camera. The droplets accelerate from the stretched tips.
      x=origin;
      double h=sin(x),f=cos(x),stage=near?1.:.87;
      double lift=air*(near?.921:1.11);
      double y=.22*h+.148*sin(4.34*f-1.74*d+tag)-.21*sq(f)+(.18-stage*.18)-.45*lift*sq(f)-.23*lift;
      double tooth=.43+.37*(1.+sin(7*f+1.44*d+tag))+.13*cos(13*f-.68*d+tag);
      double foot=(.24+.20*(1.-h)+.343*lift)*depth;
      V crown{f*1.47*(1.+.34*depth+.27*lift)+.18*depth*sin(5*f+tag+d),y};
      crown.y-=foot*(.69+.57*tooth)*(.18+lift)+lift*(.11+.15*tooth)*sq(f);
      crown.y+=.38*depth*depth*.5*(1.-air);
      crown.y+=fracture*(.87+.32*sin(2.17*x+tag))*(1.-depth);
      crown.x+=.15*sin(crown.y*2.22+tag-.781*d);
      return world(mix(cell,crown,fan));
   };
   double melt=(1.-S(14.36,16.89,d))*(1.-.19*fracture);
   for(int j=0;j<42;j++){
     double u=j*tau/42.+fracture*.113*sin(2.56*d+j*3.33);
     V q=joint(u,0.);
     V v=joint(u+.012,0.)-joint(u-.012,0.);
     double h=.55+.24*sin(5*u-2.14*d+tag)+.22*cos(7*u+1.48*d+tag);
     double length=(.172+.081*h-.034*air)*melt;
     double k=(.197+.19*h-.108*spring)*(1.-.46*fracture-.29*air)*melt;
     double loosen=S(13.81,16.77,d);
     double scatter=1.-S(14.11+.95*rnd(71*j),15.48+1.13*rnd(137*j),d);
     q=q+V{(rnd(31*j)-.5)*219,-42.-211*rnd(43*j)}*loosen;
     length=length*(1.-.57*loosen);
     k=mix(k,length*.56,loosen);
     a.mark(q,v,length*R*scatter,k*R*scatter);
   }
   for(int j=0;j<14;j++){
     double x=tau*j/14.+.088*sin(j*5.3+2.58*d+tag);
     double h=.50+.50*sin(5*x+tag-1.91*d);
     double stretch=spring*(.073+.791*h+.336*sin(9*x+tag+.66*d)+.14*m.snap+.25*air);
     if(stretch<=0.)continue;
     double formed=S(.0,.21,stretch);
     for(int b=1;b<=4;b++){
        double h1=b*.25;
        double y=stretch*h1;
        V q=joint(x,y),v=q-joint(x,y-.02);
        double k=(.152-.089*h1+.043*sin(7*x+tag-2.1*d))*spring*(1.-.21*air);
        double cut=S(12.56+1.33*rnd(32*j),16.55+.23*rnd(39*j),d);
        double r=R*k*melt*(1.-cut*.85)*formed;
        a.mark(q,v,r*(1.81+air*.27),r);
     }
     V q=joint(x,stretch);
     V v=q-joint(x,stretch-.03);
     double z=stretch+.24+.111*cos(d*2.77+x)+.27*air;
     double h2=(.031+.054*h)*spring*formed*(1.+.26*m.kick);
     V b=joint(x,z);
     a.mark(b,v,R*h2*melt*1.19,R*h2*melt);
     for(int k=0;k<4;k++){
       double u=ff(.743*d+.25*k+x);
       double g=.049+u*.435;
       V pt=joint(x,z+g);
       double rr=(2.4+9.7*sq(rnd(j*41+k)))*melt*spring*formed*taper(u);
       pearl(pt,pt-joint(x,z+g-.01),rr,1.2+u,k%3==2?cyan:j%2?blue:bone);
     }
     if(h>.19)pearl(joint(x,z+.14),v,R*.019*spring*melt*formed*S(.19,.56,h),1.77,j%2?cyan:bone);
   }
   for(int j=0;j<30;j++){
     double x=tau*(j+.2*sin(3*j-2.2*d))/30.-.29*d+tag;
     double depth=.275*cos(4*x+2.096*d+tag)+.03*sin(7*x+1.878*d);
     V q=joint(x,depth),v=joint(x+.006,depth)-joint(x-.006,depth);
     double k=(.57+.41*sin(7*x+2.34*d+tag))*(.88+.18*cos(d*4.+j));
     double r=R*(.015+.106*k+.033*air)*S(.15,1.182,d)*melt;
     a.mark(q,v,r*1.49,r,true);
     if(j%3==0)a.mark(joint(x+.06,depth+.24),v,r*.64,r*.35,true);
   }
   a.seal();
   save();cairo_set_fill_rule(g,1);
   a.pathAt(0.);clip();clear(blue);
   // Flat ink cutouts follow the water, with inlaid highlights on the
   // windward edge only. Each layer is a separate moving piece of water.
   double offset=min(1.,R/351.)*(1.-.49*fracture);
   save();tr(V{13.*sin(2.28*d),-23.7}*offset);a.pathAt(.06);fill(near?cyan:ink);pop();
   save();tr(V{9.*sin(2.28*d)+9.,-38.}*offset);a.pathAt(.41);fill(near?cyan:blue);pop();
   if(near){
      double r=R*.749;
      for(int j=0;j<6;j++){
        double u=j*tau/6.+.53*d;
        auto f=[&](double a){return joint(u+a,-.26+.049*cos(d+15*a));};
        lens(bone,f,-.24,.178,.017*r*melt,.75,47);
      }
   }
   for(int j=0;j<25;j++){
      double x=tau*j/25.+.32*d+tag;
      double u=.086+.093*cos(3*x+2*d+tag);
      auto glitter=[&](double q){return joint(q,.074+.27*sin(5*q-1.37*d+tag));};
      double r=melt*spring*R*(.007+.016*sq(cos(5*x-.95*d)));
      lens(j%5==0?bone:near?blue:cyan,glitter,x-u,x+u,r,.67,30);
      if(j%3==0)lens(ink,glitter,x-.48*u,x+.75*u,.32*r,.87,26);
   }
   pop();
   if(near){
     // As the first bubble turns over the high-key rim splits on the snare.
     double light=S(.03,.366,d)*S(2.91,1.14,d);
     if(light>.002){
       for(int j=0;j<5;j++){
         double u=turns*.54+j*1.2566;
         auto lip=[&](double x){return joint(x,.77-.045*sin(2*x+d));};
         lens(j%2?cyan:bone,lip,u,u+.47+.16*sin(j+3.*d),R*.032*light,.75,38);
         V q=lip(u-.081);
         pearl(q,lip(u-.072)-q,light*R*(.027+.007*m.snap),1.4,j%3?blue:bone);
       }
     }
   }
 }
 #include "Starfall.h"
 void draw()const{
   clear(ink);
   if(t<192.22)Signal::draw(t);
   if(t>=209.3)return;
   dust(t,S(.024,.46,d)*S(13.96,10.68,d));
   if(d<1.43)spray(MID,d,94,137,.45,tau,867,8.,1.17,84.);
   if(t>=202.36)lake();
   if(t>=203.04){
     Sea s=lapping();
     save();bank([&](double x){return s.line(x);},false,317);clip();
     rings(false);pop();
   }
   if(t<203.74){
     // Hold the geometry of the cell as it comes through the meniscus.
     // Its rolling axis flattens into the new ripple, without a cut.
     double a=S(202.55,203.74,t);
     double tm=t-0.5*sq(max(0.,t-202.65))/.92;
     if(t>=203.57)tm=203.11;
     Sky water(tm);
     save();
     tr(mix(water.center,V{726,746},a));
     scale(1.-.15*a,1.-.9998*a);
     tr(water.center*(-1.));
     water.birth(false);
     water.birth(true);
     pop();
   }
   for(int i=0;i<9;i++){
     double x=t-192.6-i*1.2;
     if(x<0.||x>1.23)continue;
     double side=i%2?1.:-1.;
     V start=center+unit(d*1.32+side)*swell*.64;
     spray(start,x,39,89*i+23,tilt+(i%2?0:pi),2.81,437,8.*S(203.41,202.66,t),1.024,-44.);
   }
   if(t>=203.04)burst();
 }
};
void draw(double t){Sky view(t);view.draw();seed(view.p,view.radius());}
}
