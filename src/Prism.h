// Through the waterline into a sky of suspended sea. Each lens carries a
// displaced, curved section of the same travelling horizon.
#include "Shoals.h"
namespace Garden {void firstStem(double t,V at);}
namespace Prism {
using namespace Sync;
struct Sky {
 double t,d,h,breath,theta,big,close;
 V sun,p;
 double z;
 Sky(double T):t(T),d(T-115.2){
   static const Mark<double> level[]={{114.09,-1152},{114.55,-405},{115.20,444},{116.31,697},{117.76,765},{118.84,715},{120.36,823},{123.66,1325},{126.56,1540},{130.,1266}};
   static const Mark<V> touch[]={{115.16,{796,460}},{115.96,{766,235}},{117.19,{667,271}},{118.23,{566,424}},{118.85,{525,354}},
    {120.43,{709,297}},{122.38,{1024,517}},{123.65,{1148,384}},{124.97,{986,321}},{126.16,{601,477}},{127.34,{551,544}},{128.46,{658,341}},{129.65,{900,397}},{130.34,{857,500}},{131.04,{748,403}},{132.04,{836,464}},{133.26,{800,450}},{133.55,{800,450}}};
   static const Mark<double> size[]={{115.41,0},{116.45,55},{117.2,109},{118.25,177},{118.85,213},{120.49,235},{122.49,114},{123.64,288},{124.21,409},{125.46,509},{126.74,318},{127.67,177},{128.46,151},{129.67,104},{130.77,48},{132.04,99},{132.89,64},{133.26,30},{133.53,0}};
   static const Mark<double> tilt[]={{115.1,0},{117.1,-.17},{118.85,.17},{120.74,.38},{122.62,-.06},{123.68,-.49},{125.91,-.72},{127.14,-.17},{128.47,.31},{130.37,.11},{132.03,-.2},{133.55,0}};
   h=track(t,level);
   breath=0.;for(double a:{118.85,123.65,128.46,129.65,132.04,133.27})breath+=hit(t,a,.396,.087);
   big=G(t,125.21,1.48);
   theta=track(t,tilt);
   close=S(128.04,132.91,t);
   sun=mix(Shoals::route(t),track(t,touch),S(115.22,116.5,t));
   sun.y+=70.*S(132.45,133.45,t);
   z=max(0.,track(t,size))*(1+.084*breath);
   p=sun+V{.32*sin(.84*d),.45*cos(.94*d)}*z;
 }
 double horizon(double x)const{
   double u=x-810.;
   return h+theta*.7*u+(1.-.63*S(115.6,119.,t))*(59*sin(u*.0054-1.58*d)+29*sin(.0096*u+1.9*d)+15*cos(.013*u+2.6*d))
      -125*G(d,.13,.361)*G(u,-8,90)+53*G(d,.23,.53)*G(abs(u),156+204*d,76);
 }
 void surf()const{
   if(t<116.42){Shoals::Flow swim(t);swim.paint();}else clear(ink);
   auto sea=[&](double x){return horizon(x);};
   bank(sea,true,380);fill(bone);
   if(t>126.0)return;
   save();bank(sea,false,380);clip();
   for(int i=0;i<7;i++){
     auto f=[&](double x){return sea(x)+14.+i*(32+5*i)+(4+8*i)*sin(x*.0063+d*2.36+i*1.56);};
     ribbon(i%2==0?blue:cyan,f,[&](double x){return (i==0?35:16.+6*i)*(.67+.314*cos(.009*x-2.57*d+3.24*i));},292);
     for(int j=0;j<4;j++){
        double m=ff(rnd(71*j+i)+d*(j%2?1:-1)*.114)*3000-700,r=155+425*rnd(i+22*j);
        auto streak=[&](double x){return V{x,f(x)+13*sin(x*.005-d*1.84+j*1.06)};};
        lens(j==0?bone:j==2?ink:i%2?blue:cyan,streak,m-r,m+r,(3.+9*rnd(i*3+j))*(j==0?.55:1.),.8,67);
     }
   }
   pop();
   ribbon(blue,sea,[&](double x){return 5.3+3.6*sin(.0064*x+2.3*d);},306);
   for(int m=0;m<16;m++){
     double a=ff(.073*d+rnd(m+93));
     double x=a*2500-450,len=52+241*rnd(m+812);
     auto f=[&](double v){V p={v,sea(v)+4+6*sin(.015*v-1.83*d)};return p;};
     lens(m%2?ink:cyan,f,x-len,x+len,2.8+6.8*rnd(m+14),.84,60);
   }
 }
 // Cut out one lens. All internal swells are clipped to its meniscus.
 void lensSea(V at,double r,double angle,int key,double skew)const{
   if(r<.7||at.x<-1.4*r||at.x>1600+1.4*r||at.y<-1.4*r||at.y>900+1.4*r)return;
   double s=d*1.07+key*2.14,q=.029*sin(1.42*s);
   save();tr(at);turn(angle);
   scale(r*(1.-.08*skew),r*(1+.11*skew)); // radius in local units
   auto circle=[&](double a){return unit(a)*(1.+q*sin(3*a-s)+.024*skew*cos(5*a+.8*s))+V{0,.064*sin(2*a+.22*s)};};
   int n=r>170?212:r>62?102:63;
   auto path=[&](){orbitPath(circle,n);};
   path();fill(ink);
   save();path();clip();
   double U=cos(.71*d+key);
   int count=key<0?6:key%3==1?2:3;
   double stride=key<0?.26:key%3==1?.42:.34;
   for(int i=0;i<count;i++){
     double y=(key<0?.82:.56+.141*cos(key*2.74))-i*stride+.105*sin(.78*s+.4*i);
     auto F=[&](double x){
       return V{x,y-.36*x*x*(.89+.23*cos(.3*s))+.14*sin(x*(3.2+.31*i)-s*1.21+i*.74)+x*U*.263};
     };
     double l=1.38;
     auto width=[&](double x){return (.115+.088*sin(.7*s+2.27*i+x*2.42))*(1+.23*breath);};
     band((i+(key>0?key%2:0))%2?blue:cyan,[&](double u){double x=mix(-l,l,u);return F(x)+V{0,width(x)};},[&](double u){double x=mix(-l,l,u);return F(x)-V{0,width(x)};},n/2);
     if(key<0||r>62){
        double mid=sin(i*1.37-.72*s)*.77,L=.33+.51*rnd(7*i+key);
        auto sub=[&](double x){return F(x)-V{0,.04+.041*cos(x*3-.7*s+i)};};
        auto line=[&](double a,double b,double w,C c){
          band(c,[&](double u){return sub(mix(a,b,u))+V{0,w*taper(u)};},[&](double u){return sub(mix(a,b,u))-V{0,w*taper(u)};},n/3);
        };
        line(mid-L,mid+L,.039*(key<0?1:S(62.,90.,r)),ink);
        line(mid-.74*L,mid+.26*L,.014*(key<0?1:S(62.,90.,r)),(i+key)%4?i%2?cyan:blue:bone);
     }
   }
   if(key<0 && big>.002){
     // A current crosses the inside of the large lens, its little apertures
     // recalling the school just beneath the surface.
     for(int j=0;j<20;j++){
       double u=ff(.56*rnd(1+j)+.39*(d-9.18)+.105*j);
       double size=big*(.008+.13*pow(rnd(91+j),2.2));
       double x=2.6*u-1.3;
       double y=.44-.73*x*x-.3*sin(.77*d+x*2.89)+.32*(rnd(j*3)-.5);
       V tang=V{1.,-1.46*x-.867*cos(.77*d+x*2.89)}.unit();
       V n=tang.perp();
       V p={x,y};
       V a=p+tang*size,b=p-tang*(size*1.63);
       double ram=.027*sin(4.21*d+1.23*j);
       M(a);B(p+n*size*.4,p-tang*size*.71+n*size*.11,b+n*(size*.23+ram*big));
       B(p-tang*size*.47+n*size*.03,p-tang*size*.64-n*size*.11,b-n*(size*.26-ram*big));
       B(p-tang*size*.91-n*size*.14,p-n*size*.28,a);fill(j%4==0?cyan:bone);
       if(size>.05){ball(p+tang*(.38*size),.086*size,ink);ball(p+tang*(.12*size),.066*size,ink);}
     }
   }
   pop();pop();
   auto edge=[&](double a){V q=circle(a);return at+V{q.x*r*(1.-.08*skew),q.y*r*(1.+.11*skew)}.rot(angle);};
   for(int j=0;j<4;j++){
     double st=s*.41+j*1.735;
     lens(j==0?bone:j==1?cyan:j==2?blue:ink,edge,st,st+1.63,r*(j==0?.063:.041),.79,61);
   }
   if(r>46){
    auto ad=[&](double a){return at+(edge(a)-at)*.824;};
    lens(bone,ad,3.81-.23*angle,4.74-.23*angle,r*.036,.76,52);
    lens(ink,ad,1.4,2.64,r*.062,.78,51);
    for(int i=0;i<7;i++){
      double a=.12*i+s*.41+.77; V x=mix(at,edge(a),1.045+.117*rnd(184*i+key));
      pearl(x,edge(a+.05)-edge(a),(.64+.013*r)*rnd(175+i),1.31,i%4?blue:cyan);
    }
   }
 }
 void scatter(bool front)const{
   for(int i=0;i<64;i++){
     int k=76*i+174;
     double near=rnd(k+3);
     if(front!=(near>.844))continue;
     double level=ff(rnd(k)+(.025+.073*near)*d);
     // Keep this bubble on its own winding as the gap closes.
     double u=rnd(k+8)+.151*cos(.51*d+.265*i)+.123*near*sin(.831*d+3*i)-.119*big;
     double x=-405+2440*(i==47&&t>=129. ? u : ff(u));
     double y=1280-1710*level+71*cos(1.86*d+2*i);
     double h0=940.+(x-800.)*.36*theta;
     double rise=1.-S(116.,120.67,t);
     y=mix(y,h0-(h0-y)*S(115.15+rnd(k+4)*1.51,118.85+.81*rnd(k+7),t),rise);
     V loc={x,y};
     double tt=S(127.36+rnd(k+11)*2.3,131.61+rnd(k+1)*1.08,t);
     double show=S(115.17,116.42,t)*S(133.21,131.23+rnd(k+5),t);
     loc=mix(loc,sun+(loc-sun).rot(2.16*tt)*.14,tt);
     double r=(2.6+101.*pow(near,7.))*(1+.29*breath+.46*big)*show*S(0.,.146,level)*S(1.,.81,level);
     if(front)r*=1.11*(1.-.48*tt);
     r*=S(0.,max(8.,1.8*r+z*.74),(loc-sun).len()-z*.41-14);
     r*=S(.0,1.,(horizon(loc.x)-loc.y)/(21.+r));
     if(r<.49)continue;
     double a=d*.41+3.1*i;
     if(near>.84)lensSea(loc,r,theta+.46*sin(a),i+4,.94*sin(a));
     else pearl(loc,{-.19*cos(a),-1},r,1.+.4*sq(cos(a)),i%7==0?cyan:i%3==0?ink:blue);
     if(r>5.5){
       double v=S(8.,28.,r);
       lens(i%2?cyan:blue,[&](double u){return loc+V{-26*sin(a)*u,r+12+u*(27+211*near)};},.06,1.,v*1.27*S(131.6,128.7,t),.95,22);
     }
   }
 }
 void draw()const{
   surf();
   for(int i=0;i<70;i++){
     int k=37*i+163;
     double a=d-.095*rnd(k+14);
     if(a<=0.||a>2.8)continue;
     double u=a/(1.36+1.44*rnd(k+9));if(u>=1.)continue;
     double dx=(rnd(k)-.5)*1571.;
     V q=V{782+dx*(1.21*u-.236*u*u),427.-(1156-abs(dx)*.64)*u+1730*u*u-341*u*rnd(k+3)};
     V n={dx*(1.21-.47*u),-1156+abs(dx)*.64+3460*u-341*rnd(k+3)};
     double r=(1.91+9.41*sq(rnd(k+11)))*taper(u,.64);
     pearl(q,n,r,1.36+3*sq(1.-u),i%3?i%2?blue:cyan:ink);
   }
   scatter(false);
   for(int j=0;j<5;j++){
     double q=S(117.43,122.47,t)*S(131.01,127.73,t);
     if(q<=0.)continue;
     double angle=theta+.071*j+.126*sin(1.13*d+.7*j),b=(d*1.54+.32*j)*.84;
     double r=235+115*j+66*sin(.93*d+.74*j)+156*big;
     rippleArc(p,r*1.32,r*.76,angle,b,1.64+1.3*sq(cos(1.6*d+j)),(j%2?1.58:3.52)*q,j%3?blue:cyan,.78);
   }

   if(t>133.20)Garden::firstStem(t,sun);
   lensSea(p,z,theta+.21*sin(1.4*d)+3.31*S(123.61,127.23,t),-1,.51*sin(d*1.67)+.67*G(t,116.6,.84));
   scatter(true);
   for(double a:{118.85,123.65,128.46,129.65,132.04,133.27}){
     double v=t-a;
     if(v<0||v>1.71)continue;
     double u=v/1.71;V q=Sky(a).p;
     double dist=Sky(a).z;
     double R=dist+559*(1.-sq(1.-u));
     for(int i=0;i<4;i++){
       double z=(1.12*i+v*.96)+a;
       C c=i%2?blue:i==2?ink:cyan;
       double w=(i==1?8.:i==0?3.:1.1)*S(0.,.04,u)*pow(1.-u,2.6)*S(133.55,133.25,t);
       rippleArc(q,R,R*(.81+.17*cos(a)),a*.77,z,1.36,w,c);
     }
   }
   double size=20.+3.*breath+9*big-3*S(131.85,133.53,t);
   if(t<115.21){auto early=Shoals::Flow(t).core();double q=S(114.09,115.21,t);seed(mix(early.p,sun,q),mix(early.radius,size,q));}else seed(sun,mix(size,17.,S(133.25,133.55,t)));
 }
};
void draw(double t){Sky(t).draw();}
}
