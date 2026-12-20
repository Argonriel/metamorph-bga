// 01. Impact, orbit, rupture
void drop(double t){
 if(t>=1.89)return;
 double a=S(.72,.80,t),popper=G(t,.805,.07),b=S(.83,1.72,t),e=S(1.29,1.69,t);
 double squash=1+.055*sin(tau*t*2.3)-.17*G(t,.702,.072)+.44*popper-.18*G(t,.988,.095)+.087*G(t,1.15,.11);
 double r=(139+14*sin(t*4.6)+27*b+82*a)*(1-.2*e);
 save();tr({783-80*b,483-49*b-29*cos(4*t)+41*popper});turn(-.06*sin(7*t)-.65*b);scale(r*squash,r/sqrt(squash));
 double neck=(.56+.23*cos(11*t)-.34*G(t,.50,.075))*(1-S(.63,.88,t));
 auto P=[&](double u,double d){
   double p=1+.049*sin(3*u-7*t)+.025*sin(5*u+6*t)+.025*sin(2*u-5*t)+b*.051*cos(4*u-7*t);
   double q=cos(u);
   return V{sin(u)*(p-d)*(1-.07*q)-neck*pow(max(0.,q),21)*.084,(d-p)*q-neck*pow(max(0.,q),38)};
 };
 auto shell=[&](C c,double st,double en,double z,double thick,double bias){
  auto rim=[&](double v,double s){double u=mix(st,en,v)+.05*sin(t*8+v*pi);double h=pow(max(0.,sin(pi*pow(v,bias))),.8);return P(u,z+h*thick*s*(1-e));};
  band(c,[&](double u){return rim(u,-.17);},[&](double u){return rim(u,.83);},135);
 };
 double spin=.19*sin(5*t)+b*b*2.7+1.28*e;
 shell(cyan,.08+spin*1.22,2.41+spin*.77,.0,.13+.09*b,.57);
 shell(blue,1.67+spin*.85,4.2+spin,.032,.35+.16*b,1.8);
 shell(cyan,2.67+spin,6.27+spin*.82,.01,.215+.13*b,.51);
 shell(bone,4.41+spin,5.92+spin,.235,.087,.69);
 shell(bone,1.84+spin*1.2,2.84+spin,.15,.083,1.65);
 shell(blue,.9+spin,1.57+spin,.18,.12,.62);
 pop();
 if(t<.84){
   V top=P(0,0).rot(-.06*sin(7*t));
   for(int i=0;i<4;i++){
    double u=t*1.32+.16*i;
    double p=S(.65-i*.14,.36-i*.14,t);
    V q=V{783.,483-29*cos(4*t)}+V{top.x*r*squash,top.y*r/sqrt(squash)}+V{(17+22*i)*sin(u*4)*p,-10-(61+38*i)*p};
    pearl(q,{.12,-1},(17-i*3)*S(.78-.14*i,.61-.14*i,t),1.05+(1-p)*3, i==2?blue:cyan);
   }
 }
 spray({775,475},t-.773,24,2,-.35,tau,440,12,.86);
 if(t>.72&&t<1.45){
   double h=(t-.72)/.73;
   for(int i=0;i<4;i++){
     double a=i*pi*.5+.18-h*.83;
     swipe(i%2?blue:cyan,[=](double u){return V{772,470}+unit(a+u*(.59+.97*h))*(180+260*h+sin(u*pi)*23);},(i%2?5:10)*sin(pi*h)*(1-h),1.);
   }
 }
}
struct Orbit{
 double t,k,expanded,beat,wave,roll,tilt,radius,sx,sy,drift,cam;
 V cen;
 Orbit(double T):t(T){
   k=S(1.18,1.76,t);beat=impact(t,.145,.048);expanded=.036*S(4.43,5.3,t);
   drift=0;
   for(double h:hits)drift+=.74*S(h-.054,h+.28,t)+.16*S(h+.42,h+.69,t);
   wave=3.4*(t-1.3)+drift-2.32*(t-2.)*S(2.,2.85,t)-.55*S(2.85,3.2,t);
   tilt=.32+.19*sin(1.86*t-.63)+.105*cos(4.5*t);
   roll=-.46+.23*sin(2.44*t-.78)+.12*sin(t*4+.2)-.24*G(t,5.55,.49)+expanded*.22;
   radius=(195+52*S(1.,3.8,t)+20*G(t,4.78,.48)+39*S(4.88,6.12,t)-10*G(t,6.09,.214)+20*cos(t*4.24)+15*small(t))*(1.+(.14-.097*G(t,2.89,.4))*beat);
   radius*=1+.232*S(1.85,2.93,t)+.058*G(t,3.49,.09);
   sx=(1+.095*sin(t*5.2)-.085*cos(t*3.13)+.087*beat+.49*expanded);
   sy=1/sqrt(sx);
   cam=1.;
   cen={734+92*sin(t*1.85-2.5)*k+42*cos(t*3.41)*k-112*expanded,455+35*cos(3.22*t)-19*sin(t*5.17)};
 }
 V place(V p){return cen+V{p.x*sx,p.y*sy}.rot(roll)*radius;}
 V kernel(){return place({.33*sin(wave*.87)+.08*cos(t*3.6),.34*cos(.84*wave)+.15*sin(4.6*t)});}
 V strand(int i,double theta,double height,double swell,double o=0.){
   double c=cos(theta),s=sin(theta);
   double lat=height+(.029+.033*expanded)*sin(2*theta-t*4.15+i)+.059*sin(theta+wave*.8+2*i)+.019*cos(3*theta+wave*.83)+swell*(.04+.96*S(.0,.62,abs(c)));
   double rr=(.972+.047*cos(t*3.-theta*2+i)+.028*sin(3*theta+.41*wave+i)+.05*cos(t*5.5+4*i)+o);
   double y=sin(lat),x=cos(lat)*s,z=cos(lat)*c;
   double r=rr*(1+(.036+.085*expanded)*sin(2*theta+wave*.67+i)+(.019+.21*expanded)*pow(abs(s),5));
   return place({x*r+.114*y*y+expanded*(.33*sin(t*7+2*lat)+.21*y),r*(y*cos(tilt)+z*sin(tilt))-.10*sin(4*x+3*t)*expanded});
 }
 void currents(bool front){
  if(k<=0)return;
  double reveal=k*(1.-.77*S(2.35,4.04,t))*S(5.58,4.90,t);if(reveal<.001)return;
  for(int i=0;i<4;i++){
   double life=S(1.6,2.37,t);
   double lat=(-.879+i*.57)+.1*sin(4.47*t+i*3.9);
   double orb=(i==3?-1.:1.)*(wave*(.78+.058*i)+i*.93+.32*sin(3.1*t+i*2.54))+.87*i;
   double A=1.56+.32*cos(3.84*t+2.9*i)+.16*sin(6*t+i);
   for(int part=0;part<2;part++){
    double m=orb+part*(pi+.19*cos(t*4.3+i));
    double len=(part?(pi-A)*.56:A)*(.54+.46*reveal);
    double thick=(.239+.032*cos(t*6.43+i*3.57)+.04*beat)*(part?.46:1.)*reveal;
    thick*=(1.+.30*life);if(i==0||i==3)thick*=.78;
    auto s0=[&](double u){return m+len*(2*u-1);};
    auto at=[&](double u,double side){
      double q=(i%2?u:1.-u);
      double f=pow(max(.0,sin(pi*pow(q,.62+.16*cos(t*3.12+i)))),.65);
      double lobe=(.98+.23*cos(8*u+1.32*wave+3*i)+.119*sin(16*u+t*6.+i)-.41*G(q,.61+.13*sin(6*t+i),.068));
      double a=s0(u);
      double stretch=(.062+.035*sin(10.5*t+i)+.079*beat+.32*expanded)*pow(q,5.);
      return strand(i,a,lat,side*thick*f*lobe,stretch);
    };
    // Break the spiral into front and back arcs before painting. Pigment follows the water.
    vector<double> breaks{0.,1.};
    for(int j=-30;j<30;j++){double v=(pi*.5+pi*j-m)/len*.5+.5;if(v>0&&v<1)breaks.push_back(v);}
    sort(breaks.begin(),breaks.end());
    for(int j=1;j<(int)breaks.size();j++){
     double st=breaks[j-1],en=breaks[j];
     if((cos(s0((st+en)*.5))>0)!=front)continue;
     auto patch=[&](C col,double a,double b,double off,double w){
       double lo=max(a,st),hi=min(b,en);if(hi-lo<.002)return;
       auto p=[&](double u,double dir){double q=mix(lo,hi,u),h=(q-a)/(b-a);return at(q,off+w*dir*pow(max(0.,sin(pi*h)),.77));};
       band(col,[&](double u){return p(u,-1);},[&](double u){return p(u,1);},12+114*(hi-lo));
     };
     double u=st,v=en;
     band(front?cyan:blue,[&](double a){return at(mix(u,v,a),1);},[&](double a){return at(mix(u,v,a),-1);},16+140*(v-u));
     if(part==0){
       double mid=.53+.13*sin(t*5.5+i);
       if(!front){patch(ink,mid-.15,mid+.13,.19,.33);patch(ink,.21,.336,-.1,.41*life);patch(ink,.718,.851,-.12,.39*life);}
       else {
         auto germ=[&](double center,double len,double height,double bias,double phase){
          if(height<.004)return;
          divideCell([&](double x,double y){
             double r=clamp(center+len*x,st,en);
             return at(r,-.03+.087*x+height*y);
          },2*S(phase-.33,phase+.31,t),bias,0.,51);
         };
         double c=.5+.025*cos(t*4.31+i*7.);
         germ(c,.145+.099*life,.33+.31*life,.118*sin(i*7.4),2.36+.286*i);
         germ(c-.335,.059,.40*life*life,-.06,3.46+i*.11);
         germ(c+.337,.067,.48*life,.04,3.12+i*.26);
       }
       if(front&&i!=0&&i!=3)patch(bone,.11+.047*cos(t*5.74+i),.413+.09*sin(t*4.3+i),-.39-.438*life,.24-.142*life);
       if(front)patch(blue,.57,.98,-.89,.107);
     }
    }
    for(int b=0;b<(part?1:3);b++){
     double a=m+(len+.12+.114*b)*(i%2?1:-1);
     if((cos(a)>0)!=front)continue;
     double protrude=.067+(.1+.55*expanded+.19*beat)*(.5+.5*sin(wave*1.91+i*7+.44*b))+.087*b;
     V p=strand(i,a,lat,.07*sin(t*4+b),protrude);
     V dir=p-strand(i,a-.09,lat,.07*sin(t*4+b),protrude);
     pearl(p,dir*(i%2?1:-1),reveal*radius*pow(abs(cos(a)),.35)*(part?.018:.044)*(.84+.28*sin(7*t+i+b))/(1+.6*b),1.4+1.9*(.5+.5*sin(wave*1.91+i*7+.44*b)),front?cyan:blue);
    }
   }
  }
 }
};
