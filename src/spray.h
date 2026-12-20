void slipstream(double t){
 for(int i=0;i<4;i++){
   double a=(t-(13.743+i*.62+.091*sin(i*8.1)))/.92;if(a<0||a>=1.)continue;
   double side=i%2?1:-1;
   V center={2070-a*2610,450+side*(419+77*sin(a*5+i))};
   auto at=[&](double v){
    return center+V{(v-.5)*1320,side*(121*sin(v*5+3.9*a-1.)+(v-.5)*183*cos(a*pi))};
   };
   double weight=(i%3==0?48.:23.)*sin(pi*a);
   swipe(i%3==0?cyan:blue,at,weight,1.65);
   if(i%3==0)swipe(ink,[&](double v){return at(.52+.43*v)+V{0,weight*.27};},weight*.35,.76);
   for(int k=0;k<3;k++)pearl(at(1.03+.07*k),{1.,side*.22},weight*(.38-.09*k),2.4,k==2?blue:cyan);
 }
}
void depart(double t){
 // Residual drops lag behind the departure, continuing through the last electronic cut.
 if(t>18.517){
   double u=t-18.517;
   for(int i=0;i<25;i++){
     double a=(u-rnd(i+917)*.157)/.315;
     if(a<0||a>1)continue;
     double x=529+913*rnd(i+978)+900*a-280*a*a;
     double y=620-.167*x+(rnd(i+168)-.5)*(277+135*a);
     double r=(3+9*rnd(i+781))*sin(pi*a);
     pearl({x,y},{1,-.19},r,6.5-4.*a,i%4==0?blue:cyan);
   }
 }
}
// Shed small beads from exact past positions on the silhouette. Their
// velocity includes a fraction of that of the tail at the time of release.
double heldTime(double t){
 // The three percussive attacks at 18.50, .65 and .80 each push the
 // leader further. Its wake and the surrounding shoal run on real time.
 if(t<18.07)return t;
 double ready=18.07+.149*(1.-exp(-(t-18.07)/.149));
 return ready+.142*S(18.493,18.60,t)+.158*S(18.643,18.75,t)
       +.217*S(18.793,18.966,t);
}
struct Bead{
 double birth,life,r,curve,wind;
 V p,v;C c;int key;
};
struct Jets{
 vector<Bead> beads;
 Jets(){
   auto group=[&](double start,int k,int count,bool fast){
    for(int i=0;i<count;i++){
      int s=k*371+i*7;
      double a=start+rnd(s)*(.11+.17*!fast);
      double side=rnd(s+11)<.5?1:-1;
      double u=fast?.945+.055*rnd(s+65):(i%4==1?.028+.48*rnd(s+7):.77+.226*rnd(s+7));
      Swimmer f(heldTime(a));
      Swimmer prev(heldTime(a-.012));
      V p=f.at(u,side);
      V impulse=(p-prev.at(u,side))*(1./.012);
      V forward=f.pick(f.normal,u).perp();
      V dir=(forward+f.pick(f.normal,u)*(side*(.27+.74*rnd(s+8)))).unit();
      V v=dir*((fast?158.:65.)+264*rnd(s+9))+impulse.unit()*min(301.,.21*impulse.len());
      double radius=(fast?1.31:1.)*(3.2+10.81*sq(rnd(s+3)))*f.scale;
      C c=i%9==0?bone:i%3==2?blue:cyan;
      beads.push_back({a,.382+.588*rnd(s+4),radius,(rnd(s+5)-.5)*1.92,131.+311*rnd(s+2),p,v,c,s});
    }
   };
   for(int i=0;i<19;i++)group(13.353+.289*i,i+271,6,false);
   int k=75;
   for(double b:{13.373,13.674,14.044,14.79,15.51,16.114,16.676,17.231,17.924,18.488,18.653,18.80})group(b,k++,14,true);
 }
 void paint(double t)const{
   for(const Bead &b:beads){
     double u=(t-b.birth)/b.life;
     if(u<=0||u>=1)continue;
     auto position=[&](double x){
        V p=b.p+b.v.rot(x*b.curve*.461)*(x*(1.15-.351*x)*b.life);
        return p+V{-b.wind*x*x,61.*x*x};
     };
     V p=position(u),d=(p-position(u-.017)).unit();
     double size=b.r*taper(pow(u,.71),.69)*S(19.,18.68,t);
     pearl(p,d,size,1.24+3.16*sq(1.-u),b.c);
     if(b.key%4==1)pearl(p-d*(5.59*size),d,size*.422,1.29,b.c);
   }
 }
};
void streaks(const Swimmer &f){
   // Faint tapered water arcs follow the trunk on the outside of a turn.
   double t=f.t;
   double v=S(13.458,13.885,t)*S(18.547,18.23,t);
   for(int i=0;i<5;i++){
      double s=i%2?1:-1;
      double st=.12+.094*i+.088*sin(f.phase*.47+i*1.64);
      double en=min(1.,st+.42+.181*cos(f.phase*.394+3*i));
      double w=v*pow(.5+.5*sin(.6*f.phase+1.77*i),1.49)*f.scale;
      if(w<.004)continue;
      auto at=[&](double x){
         double u=mix(st,en,x);
         return f.at(u,s)+f.pick(f.normal,u)*(s*(6.+taper(x)*w*(75.+26*sin(i*4+f.phase*.414))+12*x));
      };
      swipe(i==4?blue:i%2?blue:cyan,at,w*(i<2?13.:6.),.75,95);
      for(int j=0;j<3;j++){
          double a=.28+.29*j+.129*sin(f.phase*.42+j);
          pearl(at(a)+f.pick(f.normal,a)*(s*31*w),at(a+.012)-at(a),w*(6.-j),2.68,j==1?bone:cyan);
      }
   }
}
