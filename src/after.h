thread_local V wakeAnchor;
void after(double t){
 clear(ink);
 if(t>=JOIN){approved(t-JOIN);return;}
 double dt=max(0.,t-57.59);
 double thrust=pow(1-exp(-6.1*dt),.62);
 double breathe=1.+.115*sin(dt*1.94);
 double collect=S(61.7,72.8,t);
 double zoom=S(66.46,69.34,t)-S(70.89,74.31,t);
 double jerk=S(74.89,76.236,t);
 double rush=pow(jerk,1.71);
 double sink=1-S(75.64,76.235,t);
 double song=0;
 for(double m:{61.2,62.43,66.56,67.18,70.87,74.34})
  song+=G(t,m,t<m?.119:.59);
 Sounding b(t);
 V p=b.light;
 dust(t,sink*(.38+.52*collect));
 double spin=dt*.35+.0058*dt*dt+1.88*rush;
 double axisAngle=.39*cos(.52*dt)-.27+.47*zoom;
 for(int j=0;t<61.01&&j<26;j++){
   int k=j*37;
   int grp=j%4;
   double front=j<10;
   double sense=grp<3?1:-1;
   double freq=.44+1.15*rnd(k+1);
   double r=(263+642*rnd(k+5)+332*front)*(1-collect*(.53-.22*front));
   r*=((1.-thrust)*.3+thrust)*(1+(.28+.64*rnd(k+15))*zoom)*(1.+.1*sin(2.51*dt+j));
   r*=1+.17*song*(2*rnd(k+7)-1.)+.1*cos(2*dt+grp);
   double fall=S(75.06+.53*rnd(k+2),76.223,t);
   r*=1.-fall;
   double head=rnd(k+8)*tau+spin*(.39+.6*rnd(k+3))*sense+1.5*fall;
   double span=(.065+.70*pow(rnd(k+4),1.95))*(.19+1.02*thrust+.34*zoom)*(.88+.43*cos(1.8*dt+k));
   span*=1.+song*(grp==1?.74:.18)+.42*collect;
   double size=(2.7+55*pow(rnd(k+6),2.))*thrust*(1.-fall)*(.73+.28*sin(.75*dt+8*k)+.29*song);
   size*=S(60.77,58.35,t)*(1.-.67*G(t,59.48,.67));
   auto F=[&](double u){
     double reel=S(58.26,59.48,t);
     double theta=head+u*span*(1.-.78*reel);
     double R=r*(.95+.12*sin(3*theta-1.46*dt+grp*2.)+.048*cos(5*theta+.74*dt+j));
     double h=R*sin(theta)*(.71+.26*cos(.52*dt+grp)+.08*collect);
     double w=R*cos(theta)*(1.07+.13*cos(.9*dt+grp));
     V pool=V{w+.25*h,h-41*sin(2.34*theta-1.2*dt)*(1-fall)}.rot(axisAngle);
     double lon=.5+.52*sin(tau*(rnd(k+7)+dt*.046*freq))+.37*u*span;
     double X=2660*(lon-.5-.225*reel*u*span);
     V cloud={X+41*sin(j+dt),X*.23*cos(dt*.68)+133*sin(.0037*X+dt*1.12)+271*(2*rnd(k+9)-1)};
     double morph=.87*(1-collect)*S(0.,1.34,dt);
     double gather=S(58.59+.16*rnd(k+2),60.30+.29*rnd(k+11),t);
     double sample=.17+.68*rnd(k+5)-.168*u;
     V current=b.P(sample,.04+.937*rnd(k+21))+V{0,132*(rnd(k+3)-.5)*(1.-gather)};
     return mix(p+mix(pool,cloud,morph),current,gather);
   };
   C col=j%11==0?bone:(j%4==1||j%7==0)?cyan:blue;
   if(col==bone)size*=.49;
   lens(col,F,-1.0,1.,size,.52+.96*rnd(k+2));
   if(size>4)lens(j%5==1?bone:ink,F,-.76,.41,.31*size,1.38);
   if(size>7)lens(j%3?cyan:bone,[&](double u){V dir=F(u+.012)-F(u-.012);return F(u)+dir.unit().perp()*(size*taper((u+1)*.5)*1.22);},-.2,1.,size*.067,1.21);
   double fx=ff(rnd(k+7)+dt*.046*freq);
   double ok=(.9-.81*(1-collect))+.88*(1.-collect)*S(.0,.17,min(fx,1.-fx));
   for(int h=1;h<=3;h++){
    double a=1+.16*h;
    V d=F(a)-F(a-.02);
    pearl(F(a),d,size*(.26/h)*ok,1.1+2.*rnd(k+h),h==2?cyan:col);
   }
 }
 b.tide(false);
 b.body();
 b.trim();
 b.geometry();
 b.tide(true);
 int cnt=0;
 for(double at:{57.59,58.34,58.57,59.98,61.21,62.41,66.58,70.86,74.4}){
  if(t>=at&&t-at<2.2){
   double e=t-at;
   V q=cnt>=4&&cnt<=7 ? Sounding(at).light :sunPath(at);
   spray(q,e,cnt==0?51:(cnt>3?6:13),54+cnt,cnt==6?-2.03:(cnt%2?-1.17:1.94),cnt?1.06:tau,cnt?(cnt>3?128:236):1069,cnt?8:16,cnt?1.12:1.39,48.);
   if(!cnt)for(int i=0;i<4;i++){
    double rad=1283*(1.-exp(-2.8*e));
    arclet(q,rad*(1.3-.069*i),rad*(.83-.099*i),-.47,i*1.56,1.49,(i?24:53)*S(1.3,.12,e),i==2?bone:i==0?cyan:blue);
   }
  }
  cnt++;
 }
 if(t>73.33)Sounding::Tension(t,p).settle(b);
 wakeAnchor=p;seed(p,mix(16.7+2.1*song+5.6*G(t,64.72,3.21)-2.9*G(t,76.19,.25),13.8,S(76.24,JOIN,t)));
}
