// A water sphere is seen increasingly close up. Its front film stays connected.
struct View {
 double t,hit,burst,angle,sx,sy,z;
 V home,origin,eye;
 View(double T,Orbit &o,const Foam &f):t(T) {
   double h=f.on;
   hit=h;
   burst=S(4.91,6.07,t);
   // The camera travels at an even pace. The outer edge unfolds before the core.
   const Mark<double> radius[]={{4.56,.342},{4.86,.36},{5.0,.404},{5.32,.585},{5.92,.751},{6.48,.819},{7.1,.78},{7.68,.832},{8.27,.868},{8.89,.82},{9.46,.883},{10.095,.998},{11.46,1.165}};
   double big=track(t,radius);
   double w=.9+.1*S(2.48,3.65,t);
   double ball=o.radius/1000.*w*(.94+.085*sin(3.31*t)+.079*G(t,4.12,.53));
   z=mix(ball,big,S(4.54,4.93,t));
   double close=S(4.73,6.09,t);
   double reach=S(9.15,10.625,t);
   double tilt=-.108+.078*sin(2.41*t-.43)+.05*cos(t*4.64)-.97*S(9.45,11.55,t);
   angle=mix(o.roll+f.spin+.44*S(2.45,4.14,t),tilt,close);
   sx=z*mix(sqrt(o.sx),1.+.056*sin(3.41*t)+.046*G(t,7.65,.31),close);
   sy=z*mix(o.sy,1.-.044*sin(3.41*t)-.053*G(t,7.65,.31),close);
   V motion={835+104*sin(1.68*t-.02)+26*cos(t*2.78),444+54*sin(2.19*t)+21*cos(t*3.1)};
   motion=mix(motion,whirlCentre(t),reach);
   V q=f.focus();
   // Carry some of the seed's drift inside the opening, to avoid a locked pan.
   V anchored=mix(f.flowBase(f.b[0].p),q,.24+.76*reach);
   V follow=motion-V{anchored.x*sx,anchored.y*sy}.rot(angle);
   origin=mix(o.cen,follow,close);
   home=mix(o.kernel(),map(q),S(2.22,4.01,t));
   eye=home;
 }
 V map(V p)const{return origin+V{p.x*sx,p.y*sy}.rot(angle);}
 void apply()const{tr(origin);turn(angle);scale(sx,sy);}
};
V shellPt(double t,double a,double d=0.){
   double lag=.224*sin(3*a-1.41)+.144*cos(5*a-2.47)+.057*sin(8.*a);
   double b=S(4.65,5.245,t)*S(6.24,5.29,t);
   double r=1035+1200*S(4.856+.68*lag,5.98+.77*lag,t)+45*sin(3*a+3.09*t)+36*sin(5*a-3.64*t)+21*cos(7*a+4.15*t);
   r+=b*(163*pow(.5+.5*sin(9*a+.77*cos(a*4+3*t)),5)+108*sin(4*a+1.35*t));
   return unit(a)*(r+d);
}
void frontSkin(double t,Foam &f,const View& v){
 if(t<=1.98||v.z<.003||t>=11.78)return;
 save();v.apply();
 layer();
 if(t<4.96){
   // Four unequal seams follow the orbital ribbons before growing together.
   for(int j=0;j<4;j++){
     double start=1.98+.257*abs(j-1)+.017*j;
     double h=S(start,4.285+.06*cos(4.*j),t);
     if(h<.00001)continue;
     auto edge=[&](double u,double side){
      double x=2440*u-1220.;
      double y=(j-1.5)*514.+137*cos(2.41*t-x*.0034+j*.61)+61*sin(4.*t+x*.0041+1.3*j);
      y+=side*h*(j%2?604:515)*(1.+.275*S(4.1,4.94,t))*(.978+.122*cos(4.*u+2.71*t+1.6*j)+.163*sin(t*3.+x*.005+j*2.3));
      return V{x,y}.rot(-f.spin-.44*S(2.45,4.14,t)+.098*sin(t*2.2));
     };
     M(edge(0,-1));for(int i=1;i<=122;i++)L(edge(i/122.,-1));
     for(int i=122;i>=0;i--)L(edge(i/122.,1));closep();
   }
   clip();
 }
 orbitPath([&](double a){return shellPt(t,a);},516);clip();
 clear(cyan);
 f.shear(0);
 f.pierce();
 f.shear(1);
 composite();
 pop();
}
void ripple(Foam &f,const View &v){
  // Local release at a rupture. Two small jets slide out along the opening.
  double t=f.t;
  if(t<6.495||t>9.445)return;
  for(double when:{6.495,7.695,8.895}){
    double age=t-when;
    if(age<0||age>.53)continue;
    V p=v.map(f.uv(0,{0,0},1.));
    V d=v.map(f.uv(0,V{.53,0}.rot(f.tilt(0)),1.))-p;
    for(int sign:{-1,1}){
      for(int i=0;i<4;i++){
         double u=(age-.021*i)/(.36+.052*cos(i*1.3));
         if(u<=0||u>=1)continue;
         double a=sign*(.23+.49*(i-1.6))+.19*sin(t*5.8+i);
         V dir=d.unit().rot(a)*sign;
         double k=when==7.695?0.:.215;
         V q=p+dir*(d.len()*(k+(.68+.23*cos(4.13*i))*(1.-sq(1.-u))));
         pearl(q,dir,(i==0?10.:6.)*v.z*taper(pow(u,.67)),3.3-2.*u,i==0?(sign>0?blue:bone):cyan);
      }
    }
  }
}
void rim(double t,const View &v){
 if(t<2.37||t>6.18||v.z<.003)return;
 save();v.apply();
 double r=S(2.37,3.87,t)*S(6.18,4.93,t);
 for(int j=0;j<9;j++){
   double a=j*2.399+1.02*t+.24*cos(2.81*t+j);
   double s=(.42+.18*sin(3.41*t+1.92*j))*(j<3?1.55:1.);
   double h=1+.24*cos(4.1*t-j*3.);
   auto rib=[&](double u,double v){return shellPt(t,a+s*(2*u-1),r*(v+28*sin(6*u+t*4.+j))*taper(pow(u,(j%2)?1.27:.72))*h);};
   band(j<4?blue:cyan,[&](double u){return rib(u,j<4?46:26);},[&](double u){return rib(u,j<4?-118:-25);},76);
   if(j==1||j==2||j==6)band(bone,[&](double u){return rib(.24+.76*u,9+22*taper(u));},[&](double u){return rib(.24+.76*u,9-14*taper(u));},62);
   if(j%2==1)swipe(j%3?cyan:blue,[&](double u){return shellPt(t,a-s*1.34+u*s*1.92,r*(116+41*sin(u*4+3*t+j)));},r*16,1.21);
   for(int l=0;l<3;l++){
     double e=a+s*(.9+.11*l)+.11*cos(4.17*t+2*j);
     V p=shellPt(t,e,r*(115+38*l+112*cos(t*4.87+j+.29*l)));
     pearl(p,p.perp(),r*(25-l*8)*(.69+.39*cos(t*4.31+2*j)),1.4+.9*l,j%2?cyan:blue);
   }
 }
 pop();
}
void spindrift(double t){
 for(int j=1;j<5;j++){
   double age=t-hits[j];if(age<0||age>1.35)continue;
   Orbit h(hits[j]);double a=h.roll+pi*(j%2)+.19*sin(j*4);
   spray(h.cen+unit(a)*h.radius*.8,age,9+j,j*7,a,1.64,355+j*28,13+j*.4,.86+.067*j);
   spray(h.cen-unit(a)*h.radius*.79,age,7,44*j,a+pi,1.4,380,11,.57);
 }
 // An outward travelling wave as the stretched surface passes the lens.
 if(t<4.88||t>6.87)return;
 V p=Orbit(5.045).cen;
 for(int i=0;i<19;i++){
    double a=i*2.3999+1.21*rnd(i+75);
    double f=(t-4.91-.269*rnd(431+i))/(.826+.51*rnd(141+i));
    if(f>0&&f<1&&i%3!=1){
      double r=350+1475*f*f;
      auto tear=[&](double u,double s){return p+unit(a+.246*sin(3*f+2.1*u+.902*i)-.22*u+s*S(0,.28,f)*taper(u)*(.009+.033*rnd(i+23)))*(r*(1.-.414*(1.-u)*S(0.,.41,f)));};
      band(i%3==1?blue:cyan,[&](double u){return tear(u,1);},[&](double u){return tear(u,-1);},60);
      if(i%4==0)swipe(bone,[&](double u){return tear(.22+.69*u,-.32);},r*.009*S(0.,.31,f),.6);
    }
    spray(p+unit(a)*332,t-4.981-.25*rnd(i+328),6,165+i,a,.46,674+505*rnd(i+1),11+14*rnd(i+2),.594+.41*rnd(i+3));
 }
}
